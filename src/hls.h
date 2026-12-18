// HTTP Live Streaming: a background task follows the playlist and downloads
// packed-audio (ADTS AAC / MP3) segments into a PSRAM buffer, which is read
// like any other stream. MPEG-TS, fMP4 and encryption are not supported.
#pragma once

#include <Arduino.h>
#include <memory>

struct HlsSession;

class HlsStream : public Stream {
public:
    static bool isHlsUrl(const String& url);

    // Blocks until the first audio is buffered; false if the stream can't be played.
    bool begin(const String& url);
    // Returns at once; the download task stops by itself.
    void end();

    bool isAac() const;     // valid after begin()

    int    available() override;
    int    read() override;
    int    peek() override;
    size_t readBytes(char* data, size_t len) override;
    size_t readBytes(uint8_t* data, size_t len) override {
        return readBytes(reinterpret_cast<char*>(data), len);
    }
    size_t write(uint8_t) override { return 0; }

private:
    std::shared_ptr<HlsSession> session;
};
