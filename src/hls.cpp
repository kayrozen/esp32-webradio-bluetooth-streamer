#include "hls.h"

#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include <atomic>
#include <esp_heap_caps.h>
#include <freertos/idf_additions.h>

#include "hls_parse.h"

namespace {
constexpr uint32_t BUFFER_BYTES     = 1u << 18;   // 256 KB, ~40 s at 48 kbit/s
constexpr uint32_t OPEN_TIMEOUT_MS  = 12000;
constexpr uint32_t IDLE_TIMEOUT_MS  = 6000;       // server stopped sending
constexpr int      MAX_FAILURES     = 5;          // playlist requests in a row
constexpr int      MAX_REDIRECTS    = 5;
constexpr uint32_t TASK_STACK_BYTES = 10240;      // TLS needs most of it
}

// Shared by the reader and the download task; whoever lets go last frees it.
struct HlsSession {
    String url;
    uint8_t* buffer = nullptr;
    std::atomic<uint32_t> head{0};      // bytes written (task)
    std::atomic<uint32_t> tail{0};      // bytes read (loop)
    std::atomic<bool> stop{false};
    std::atomic<bool> failed{false};
    std::atomic<bool> aac{true};

    ~HlsSession() { free(buffer); }

    uint32_t used() const {
        return head.load(std::memory_order_acquire) - tail.load(std::memory_order_acquire);
    }

    // Waits for room; false once the session is being stopped.
    bool push(const uint8_t* data, size_t len) {
        while (len > 0) {
            if (stop) return false;
            const uint32_t h = head.load(std::memory_order_relaxed);
            const uint32_t at = h & (BUFFER_BYTES - 1);
            size_t n = BUFFER_BYTES - used();
            n = std::min<size_t>(std::min<size_t>(n, len), BUFFER_BYTES - at);
            if (n == 0) {
                delay(20);
                continue;
            }
            memcpy(buffer + at, data, n);
            head.store(h + n, std::memory_order_release);
            data += n;
            len -= n;
        }
        return true;
    }
};

namespace {

// Receives a response body from HTTPClient::writeToStream(), which also
// undoes chunked transfer encoding. A write error aborts the download.
class Sink : public Stream {
public:
    explicit Sink(HlsSession& s) : session(s), lastDataMs(millis()) {}

    size_t write(const uint8_t* data, size_t len) override {
        if (len == 0 || len > 0x10000) {        // nothing read, or a read error
            if (len > 0 || session.stop || millis() - lastDataMs > IDLE_TIMEOUT_MS) setWriteError();
            delay(2);
            return 0;
        }
        if (session.stop || !consume(data, len)) {
            setWriteError();
            return 0;
        }
        lastDataMs = millis();                  // after any wait for buffer room
        return len;
    }
    size_t write(uint8_t b) override { return write(&b, 1); }
    int available() override { return 0; }
    int read() override { return -1; }
    int peek() override { return -1; }

protected:
    virtual bool consume(const uint8_t* data, size_t len) = 0;
    HlsSession& session;

private:
    uint32_t lastDataMs;
};

class PlaylistSink : public Sink {
public:
    PlaylistSink(HlsSession& s, hls::Playlist& p) : Sink(s), playlist(p) {}

protected:
    bool consume(const uint8_t* data, size_t len) override {
        playlist.feed(reinterpret_cast<const char*>(data), len);
        return true;
    }

private:
    hls::Playlist& playlist;
};

class SegmentSink : public Sink {
public:
    explicit SegmentSink(HlsSession& s) : Sink(s) {}

    size_t delivered = 0;                  // audio bytes passed on
    const char* unsupported = nullptr;

protected:
    bool consume(const uint8_t* data, size_t len) override {
        return id3.feed(data, len, [this](const uint8_t* p, size_t n) {
            if (delivered == 0) {
                // MPEG audio and ADTS frames start with 0xFF.
                if (p[0] == 0x47) unsupported = "MPEG-TS segments";
                else if (p[0] != 0xFF) unsupported = "unknown segment format";
                if (unsupported) return false;
                // ADTS has layer bits 00, MP3 does not.
                if (n >= 2) session.aac = (p[1] & 0xF6) == 0xF0;
            }
            delivered += n;
            return session.push(p, n);
        });
    }

private:
    hls::Id3Skipper id3;
};

// One keep-alive connection for playlists and segments.
class Fetcher {
public:
    Fetcher() {
        tls.setInsecure();              // stations are not authenticated
        http.setReuse(true);
        http.setConnectTimeout(5000);
        http.setTimeout(5000);
    }
    ~Fetcher() { drop(); }

    // finalUrl: where the body came from, for resolving relative references.
    // Redirects are followed here: HTTPClient never clears its Location, so
    // with a reused client it can't tell where a response came from.
    bool get(std::string url, Sink& sink, std::string* finalUrl = nullptr) {
        for (int hop = 0; hop <= MAX_REDIRECTS; ++hop) {
            const bool secure = url.compare(0, 8, "https://") == 0;
            const std::string host = url.substr(0, url.find('/', secure ? 8 : 7));
            if (host != lastHost) {
                drop();
                lastHost = host;
            }
            NetworkClient& client = secure ? static_cast<NetworkClient&>(tls) : plain;
            if (!http.begin(client, url.c_str())) return false;
            const int status = http.GET();
            if (status == 301 || status == 302 || status == 303 || status == 307 || status == 308) {
                const String location = http.getLocation();
                http.end();
                drop();                     // the redirect's body is unread
                if (location.isEmpty()) return false;
                url = hls::resolveUrl(url, location.c_str());
                continue;
            }
            bool ok = status == HTTP_CODE_OK;
            if (ok) {
                if (finalUrl) *finalUrl = url;
                ok = http.writeToStream(&sink) >= 0;
            } else {
                Serial.printf("[HLS] HTTP %d\n", status);
            }
            if (!ok) drop();
            http.end();
            return ok;
        }
        return false;
    }

    void drop() {
        plain.stop();
        tls.stop();
    }

private:
    NetworkClient       plain;
    NetworkClientSecure tls;
    HTTPClient          http;       // destroyed before the clients it uses
    std::string         lastHost;
};

void sleepUnlessStopped(HlsSession& s, uint32_t ms) {
    for (const uint32_t start = millis(); !s.stop && millis() - start < ms;) {
        delay(50);
    }
}

// Follows the playlist until stopped, or returns why it can't go on.
const char* run(HlsSession& s) {
    Fetcher fetcher;
    std::string mediaUrl = s.url.c_str();
    int64_t wanted = -1;
    int failures = 0;

    while (!s.stop) {
        const uint32_t loadedAt = millis();
        hls::Playlist playlist(wanted);
        PlaylistSink sink(s, playlist);
        std::string base;
        if (!fetcher.get(mediaUrl, sink, &base)) {
            if (++failures >= MAX_FAILURES) return "playlist unreachable";
            sleepUnlessStopped(s, 1000);
            continue;
        }
        playlist.finish();
        if (!playlist.valid) return "not an HLS playlist";
        if (playlist.unsupported) return playlist.unsupported;

        if (!playlist.variant.empty()) {            // master playlist
            const std::string next = hls::resolveUrl(base, playlist.variant);
            if (next == mediaUrl || ++failures >= MAX_FAILURES) return "playlist loop";
            Serial.printf("[HLS] Variant %ld bit/s\n", playlist.bandwidth);
            mediaUrl = next;
            continue;
        }
        failures = 0;

        // Fell out of the window, or the server restarted its numbering.
        if (wanted >= 0 && (uint64_t(wanted) < playlist.firstSeq ||
                            uint64_t(wanted) > playlist.firstSeq + playlist.count)) {
            Serial.println("[HLS] Lost position — rejoining live.");
            wanted = -1;
            continue;
        }

        for (const hls::Segment& segment : playlist.segments) {
            const std::string url = hls::resolveUrl(base, segment.uri);
            // Retry only while nothing was passed on, or audio would repeat.
            for (int attempt = 0; attempt < 2 && !s.stop; ++attempt) {
                SegmentSink audio(s);
                const bool ok = fetcher.get(url, audio);
                if (audio.unsupported) return audio.unsupported;
                if (ok || audio.delivered > 0) break;
                sleepUnlessStopped(s, 500);
            }
            if (s.stop) break;
            wanted = int64_t(segment.seq) + 1;
        }

        if (playlist.ended &&
            (playlist.count == 0 || uint64_t(wanted) >= playlist.firstSeq + playlist.count)) {
            return "stream ended";
        }
        // Don't reload a live playlist more often than every half segment.
        const uint32_t interval = playlist.targetSeconds * 500;
        const uint32_t spent = millis() - loadedAt;
        if (spent < interval) sleepUnlessStopped(s, interval - spent);
    }
    return nullptr;
}

void downloadTask(void* arg) {
    auto* handle = static_cast<std::shared_ptr<HlsSession>*>(arg);
    const char* error = run(**handle);
    if (error) {
        Serial.printf("[HLS] Stopped: %s\n", error);
        (*handle)->failed = true;
    }
    delete handle;
    vTaskDeleteWithCaps(nullptr);
}

}  // namespace

bool HlsStream::isHlsUrl(const String& url) {
    String path = url.substring(0, url.indexOf('?') < 0 ? url.length() : url.indexOf('?'));
    path.toLowerCase();
    return path.endsWith(".m3u8");
}

bool HlsStream::begin(const String& url) {
    end();
    auto s = std::make_shared<HlsSession>();
    s->url = url;
    s->buffer = static_cast<uint8_t*>(heap_caps_malloc(BUFFER_BYTES, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    if (!s->buffer) {
        Serial.println("[HLS] No memory for the buffer.");
        return false;
    }
    auto* handle = new std::shared_ptr<HlsSession>(s);
    // Stack in PSRAM: internal RAM is scarce (the AAC work buffer holds 29 KB).
    // The task must therefore never write to flash.
    if (xTaskCreatePinnedToCoreWithCaps(downloadTask, "hls", TASK_STACK_BYTES, handle, 1, nullptr,
                                        ARDUINO_RUNNING_CORE,
                                        MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) != pdPASS) {
        Serial.println("[HLS] Could not start the download task.");
        delete handle;
        return false;
    }
    session = s;
    for (const uint32_t start = millis(); millis() - start < OPEN_TIMEOUT_MS;) {
        if (s->used() >= 4096) return true;
        if (s->failed) break;
        delay(20);
    }
    if (s->used() > 0) return true;
    end();
    return false;
}

void HlsStream::end() {
    if (session) {
        session->stop = true;
        session.reset();
    }
}

bool HlsStream::isAac() const { return !session || session->aac; }

int HlsStream::available() { return session ? int(session->used()) : 0; }

size_t HlsStream::readBytes(char* data, size_t len) {
    if (!session) return 0;
    const uint32_t t = session->tail.load(std::memory_order_relaxed);
    const uint32_t at = t & (BUFFER_BYTES - 1);
    const size_t n = std::min<size_t>(len, session->used());
    const size_t first = std::min<size_t>(n, BUFFER_BYTES - at);
    memcpy(data, session->buffer + at, first);
    memcpy(data + first, session->buffer, n - first);
    session->tail.store(t + n, std::memory_order_release);
    return n;
}

int HlsStream::peek() {
    if (!session || session->used() == 0) return -1;
    return session->buffer[session->tail.load(std::memory_order_relaxed) & (BUFFER_BYTES - 1)];
}

int HlsStream::read() {
    char c;
    return readBytes(&c, 1) == 1 ? uint8_t(c) : -1;
}
