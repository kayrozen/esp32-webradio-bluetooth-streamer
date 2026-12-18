// HLS playlist parsing, URL resolution and ID3 skipping. No Arduino
// dependencies, so it can be checked on a PC.
#pragma once

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <string>

namespace hls {

// Highest variant not above this is preferred, otherwise the lowest one.
constexpr long   PREFERRED_MAX_BANDWIDTH = 64000;
constexpr size_t START_SEGMENTS = 3;    // join this far behind the live edge
constexpr size_t MAX_PENDING    = 8;    // segments taken from one reload
constexpr size_t MAX_LINE       = 1024;

inline std::string resolveUrl(const std::string& base, const std::string& ref) {
    if (ref.find("://") != std::string::npos) return ref;
    const size_t scheme = base.find("://");
    if (scheme == std::string::npos) return ref;
    if (ref.compare(0, 2, "//") == 0) return base.substr(0, scheme + 1) + ref;

    const std::string path = base.substr(0, base.find_first_of("?#"));
    size_t hostEnd = path.find('/', scheme + 3);
    if (hostEnd == std::string::npos) hostEnd = path.size();
    if (!ref.empty() && ref[0] == '/') return path.substr(0, hostEnd) + ref;
    const size_t slash = path.rfind('/');
    if (slash < hostEnd) return path + "/" + ref;
    return path.substr(0, slash + 1) + ref;
}

struct Segment {
    uint64_t    seq;
    std::string uri;    // as written in the playlist
};

// Fed byte by byte, so a long playlist is never held in memory.
class Playlist {
public:
    // wanted: first sequence number not yet played, or -1 to join live.
    explicit Playlist(int64_t wanted = -1) : wanted(wanted) {}

    bool        valid = false;          // saw #EXTM3U
    bool        ended = false;          // #EXT-X-ENDLIST
    const char* unsupported = nullptr;  // reason, if it can't be played
    std::string variant;                // set for a master playlist
    long        bandwidth = 0;          // of that variant
    unsigned    targetSeconds = 6;
    uint64_t    firstSeq = 0;
    uint64_t    count = 0;              // segments listed
    std::deque<Segment> segments;       // the ones to play

    void feed(const char* data, size_t len) {
        for (size_t i = 0; i < len; ++i) {
            if (data[i] == '\n') {
                finish();
            } else if (line.size() < MAX_LINE) {
                line += data[i];
            } else {
                tooLong = true;
            }
        }
    }

    // Also handles a last line without a newline.
    void finish() {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (tooLong) unsupported = "playlist line too long";
        else if (!line.empty()) parseLine();
        line.clear();
        tooLong = false;
    }

private:
    int64_t     wanted;
    std::string line;
    bool        tooLong = false;
    long        pendingBandwidth = -1;  // after #EXT-X-STREAM-INF
    bool        pendingSegment = false; // after #EXTINF

    bool tag(const char* name) const { return line.compare(0, strlen(name), name) == 0; }
    const char* value() const {
        const size_t colon = line.find(':');
        return colon == std::string::npos ? "" : line.c_str() + colon + 1;
    }

    void parseLine() {
        if (line[0] == '#') {
            if (tag("#EXTM3U")) {
                valid = true;
            } else if (tag("#EXT-X-STREAM-INF:")) {
                // "BANDWIDTH=" also occurs inside "AVERAGE-BANDWIDTH=".
                size_t at = line.find(":BANDWIDTH=");
                if (at == std::string::npos) at = line.find(",BANDWIDTH=");
                pendingBandwidth = at == std::string::npos ? 0 : atol(line.c_str() + at + 11);
            } else if (tag("#EXT-X-TARGETDURATION:")) {
                const long s = atol(value());
                if (s > 0 && s <= 60) targetSeconds = unsigned(s);
            } else if (tag("#EXT-X-MEDIA-SEQUENCE:")) {
                firstSeq = strtoull(value(), nullptr, 10);
            } else if (tag("#EXTINF:")) {
                pendingSegment = true;
            } else if (tag("#EXT-X-ENDLIST")) {
                ended = true;
            } else if (tag("#EXT-X-KEY:") && line.find("METHOD=NONE") == std::string::npos) {
                unsupported = "encrypted stream";
            } else if (tag("#EXT-X-MAP:")) {
                unsupported = "fMP4 segments";
            } else if (tag("#EXT-X-BYTERANGE:")) {
                unsupported = "byte-range segments";
            }
            return;
        }
        if (pendingBandwidth >= 0) {
            if (variant.empty() || better(pendingBandwidth, bandwidth)) {
                variant = line;
                bandwidth = pendingBandwidth;
            }
            pendingBandwidth = -1;
        } else if (pendingSegment) {
            pendingSegment = false;
            addSegment(firstSeq + count++);
        }
    }

    static bool better(long a, long b) {
        const bool aFits = a <= PREFERRED_MAX_BANDWIDTH;
        const bool bFits = b <= PREFERRED_MAX_BANDWIDTH;
        if (aFits != bFits) return aFits;
        return aFits ? a > b : a < b;
    }

    void addSegment(uint64_t seq) {
        if (wanted < 0) {
            segments.push_back({seq, line});
            if (segments.size() > START_SEGMENTS) segments.pop_front();
        } else if (seq >= uint64_t(wanted) && segments.size() < MAX_PENDING) {
            segments.push_back({seq, line});
        }
    }
};

// Drops the ID3 tags that packed-audio segments start with.
class Id3Skipper {
public:
    void reset() { have = 0; skip = 0; passing = false; }

    // out(const uint8_t*, size_t) -> bool; returns false if out did.
    template <typename Out>
    bool feed(const uint8_t* data, size_t len, Out out) {
        while (len > 0) {
            if (passing) return out(data, len);
            if (skip > 0) {
                const size_t n = len < skip ? len : skip;
                skip -= n;
                data += n;
                len -= n;
                continue;
            }
            header[have++] = *data++;
            --len;
            if (have <= 3 && memcmp(header, "ID3", have) != 0) {
                passing = true;
                if (!out(header, have)) return false;
                have = 0;
            } else if (have == sizeof(header)) {
                skip = (size_t(header[6] & 0x7F) << 21) | (size_t(header[7] & 0x7F) << 14) |
                       (size_t(header[8] & 0x7F) << 7) | size_t(header[9] & 0x7F);
                if (header[5] & 0x10) skip += 10;     // footer
                have = 0;
            }
        }
        return true;
    }

private:
    uint8_t header[10];
    size_t  have = 0;
    size_t  skip = 0;
    bool    passing = false;
};

}  // namespace hls
