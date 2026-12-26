// Bluetooth event log kept in RAM, so a failed pairing can be read in the web
// panel (GET /api/btlog) without a computer on the serial port.
#pragma once

#include <Arduino.h>

void   btLogBegin();
// printf-style: one line, printed on Serial with "[BT] " and kept in the log.
// Safe from any task (not from an ISR).
void   btLog(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
String btLogText();      // oldest first, one "m:ss  message" per line
