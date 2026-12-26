# Changes from the original project

Original: [c5e3/esp32-webradio-bluetooth-streamer](https://github.com/c5e3/esp32-webradio-bluetooth-streamer),
commit `5b18701` ("fallback timeout fix"). Everything below was added on top of it.

## New features

### HLS streams (`.m3u8`)
- Plays packed-audio HLS: raw AAC (ADTS) or MP3 segments, over HTTP or HTTPS.
  A URL without `.m3u8` is recognised by its `mpegurl` content type.
- A FreeRTOS task downloads segments into a 256 KB buffer in PSRAM
  (`src/hls.cpp`, playlist parsing in `src/hls_parse.h`).
- From a master playlist: the highest variant up to 64 kbit/s, else the lowest.
- Not supported: MPEG-TS, fMP4, byte ranges, encryption, variant switching,
  ICY titles. HLS over HTTPS does **not** validate the server certificate.
- HE-AAC v1 plays in full. HE-AAC v2 (parametric stereo) plays in mono, a limit
  of the Helix decoder.

### Station search in the web panel
- Search [radio-browser.info](https://www.radio-browser.info/) by name and
  country, with station logos, and add a result to the list.
- Only MP3 and AAC streams are offered. The browser queries the service
  directly, so it needs internet access; the radio is not involved.

### Web panel look and language
- The panel follows the Préset design: dark theme with a terracotta accent, mono
  labels, hairlines; a warm "paper" variant when the phone is in light mode.
  No external font or file, so it still works in the setup access point.
- Renamed Préset in the page. The network name (`webradio.local`), the setup
  access point and the default Bluetooth name are unchanged.
- French and English, with an FR / EN switch. The language follows the phone and
  is remembered.
- Own confirmation dialogs instead of `confirm()` / `alert()`.
- A Bluetooth log (`GET /api/btlog`) of the last 200 events.

## Playback fixes

| Problem | Cause | Change |
|---|---|---|
| Build failed with the current arduino-audio-tools | `AudioDecoder::mime()` is now pure virtual | `StreamDecoder` implements it |
| HLS over HTTPS failed in the TLS handshake | not enough internal RAM for mbedTLS | TLS allocates from PSRAM |
| Dropouts on distant stations (seen with George FM) | the prebuilt TCP receive window (5760 bytes) limited throughput below the bitrate | window raised to 23040 bytes |
| Constant dropouts on HE-AAC at 128 kbit/s (seen with Rinse FM) | decoding used about 94 % of real time with the decoder's work buffer in PSRAM | the 29 KB AAC work buffer is in internal RAM (about 85 %) |
| On iPhone, “Save & restart” did nothing and showed no confirmation | most likely: the window iOS opens when joining the setup access point suppresses `confirm()` and `alert()` | the page draws its own confirmation dialog |
| Pairing from a car stereo failed with no way to see why | no record of Bluetooth events outside the serial port | a Bluetooth log (links, PIN/confirmation, pairing result, disconnect reasons) in the panel, `GET /api/btlog` |

## Build changes
- `platformio.ini` uses `custom_sdkconfig` (TCP window, PSRAM and flash at
  80 MHz, PSRAM task stacks). PlatformIO therefore **rebuilds the Arduino
  libraries**: the first build is slow, and it rewrites the shared
  `framework-arduinoespressif32-libs` package in `~/.platformio`.
- `espressif/esp-modbus` is removed from that rebuild (unused, does not compile).
- `huge_app.csv` is now part of the project (the rebuild needs it).
- `-Wl,--wrap=helix_malloc` / `helix_free` place the AAC work buffer.
- `.gitignore` covers the files the rebuild generates.

## Trade-offs and known limits
- Less internal RAM is free: the AAC work buffer stays reserved. To make room,
  the HLS download task has its stack in PSRAM, so that task must never write
  to flash.
- HE-AAC at 128 kbit/s leaves little CPU margin (about 15 %).
- Bluetooth disconnections were seen now and then during testing; the speaker
  reconnected by itself. The cause is unknown.
- Tests on the board lasted a few minutes per station, not hours. Pairing a new
  speaker was not retested after the memory changes.
