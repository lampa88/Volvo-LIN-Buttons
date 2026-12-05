#pragma once
#include <stdint.h>
#include <stddef.h>

inline uint8_t linPid(uint8_t id) {
  id &= 0x3f;
  uint8_t p0 = ((id >> 0) ^ (id >> 1) ^ (id >> 2) ^ (id >> 4)) & 1;
  uint8_t p1 = (~((id >> 1) ^ (id >> 3) ^ (id >> 4) ^ (id >> 5))) & 1;
  return id | (p0 << 6) | (p1 << 7);
}

inline uint8_t linChecksum(const uint8_t *data, size_t len, uint8_t pid, bool enhanced) {
  uint16_t sum = enhanced ? pid : 0;
  for (size_t i = 0; i < len; ++i) {
    sum += data[i];
    if (sum >= 256) sum -= 255;
  }
  return (uint8_t)~sum;
}

struct LinPulsePair {
  uint16_t duration0, duration1;
  bool level0, level1;
};

constexpr size_t LIN_HEADER_SYMBOLS = 11;
constexpr uint32_t LIN_WAVEFORM_HZ = 1000000;

inline uint32_t linEdgeTick(unsigned bit, unsigned baud) {
  return (bit * LIN_WAVEFORM_HZ + baud / 2) / baud;
}

inline void linHeader(LinPulsePair (&symbols)[LIN_HEADER_SYMBOLS], unsigned baud, uint8_t pid) {
  const uint32_t breakEnd = linEdgeTick(14, baud);
  const uint32_t syncStart = linEdgeTick(16, baud);
  symbols[0] = {(uint16_t)breakEnd, (uint16_t)(syncStart - breakEnd), false, true};
  // Both 8N1 bytes are sent LSB first, with low start and high stop bits.
  const uint32_t syncFrame = 0x200 | (0x55 << 1);
  const uint32_t pidFrame = 0x200 | (uint32_t(pid) << 1);
  const uint32_t bits = syncFrame | (pidFrame << 10);
  for (unsigned i = 0; i < 20; i += 2) {
    const uint32_t a = linEdgeTick(16 + i, baud);
    const uint32_t b = linEdgeTick(17 + i, baud);
    const uint32_t c = linEdgeTick(18 + i, baud);
    symbols[1 + i / 2] = {(uint16_t)(b - a), (uint16_t)(c - b),
                         bool(bits & (1UL << i)), bool(bits & (1UL << (i + 1)))};
  }
}

inline size_t linEchoLength(const uint8_t *data, size_t length, uint8_t pid) {
  // The UART can report one zero byte from the break before the header echo.
  const size_t sync = length && data[0] == 0 ? 1 : 0;
  if (length >= sync + 2 && data[sync] == 0x55 && data[sync + 1] == pid) {
    return sync + 2;
  }
  return 0;
}
