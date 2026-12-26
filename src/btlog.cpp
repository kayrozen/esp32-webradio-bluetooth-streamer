#include "btlog.h"

#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <stdarg.h>

namespace {
constexpr size_t LINES = 200;
constexpr size_t LEN   = 112;

struct Line {
    uint32_t ms;
    uint16_t count;      // identical messages in a row are folded
    char     text[LEN];
};

Line*             ring  = nullptr;
size_t            head  = 0, used = 0;
SemaphoreHandle_t mutex = nullptr;
}  // namespace

void btLogBegin() {
    mutex = xSemaphoreCreateMutex();
    ring  = static_cast<Line*>(heap_caps_calloc(LINES, sizeof(Line), MALLOC_CAP_SPIRAM));
}

void btLog(const char* fmt, ...) {
    char    text[LEN];
    va_list args;
    va_start(args, fmt);
    vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    text[strcspn(text, "\r\n")] = 0;
    Serial.printf("[BT] %s\n", text);

    if (!ring || !mutex) return;
    xSemaphoreTake(mutex, portMAX_DELAY);
    Line* last = used ? &ring[(head + LINES - 1) % LINES] : nullptr;
    if (last && strcmp(last->text, text) == 0) {
        last->ms = millis();
        if (last->count < UINT16_MAX) last->count++;
    } else {
        Line& l = ring[head];
        l.ms    = millis();
        l.count = 1;
        strlcpy(l.text, text, sizeof(l.text));
        head = (head + 1) % LINES;
        if (used < LINES) used++;
    }
    xSemaphoreGive(mutex);
}

String btLogText() {
    String out;
    if (!ring || !mutex) return out;
    out.reserve(8192);
    xSemaphoreTake(mutex, portMAX_DELAY);
    for (size_t i = 0; i < used; ++i) {
        const Line& l = ring[(head + LINES - used + i) % LINES];
        char prefix[16];
        snprintf(prefix, sizeof(prefix), "%lu:%02lu  ",
                 static_cast<unsigned long>(l.ms / 60000),
                 static_cast<unsigned long>(l.ms / 1000 % 60));
        out += prefix;
        out += l.text;
        if (l.count > 1) {
            out += "  (x";
            out += l.count;
            out += ')';
        }
        out += '\n';
    }
    xSemaphoreGive(mutex);
    return out;
}
