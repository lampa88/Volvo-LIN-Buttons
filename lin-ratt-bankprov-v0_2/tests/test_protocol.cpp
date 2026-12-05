#include <cassert>
#include <cstdio>
#include "../lin_protocol.h"

static void checkHeader() {
  const uint8_t pid = 0x92;
  LinPulsePair wave[LIN_HEADER_SYMBOLS];
  linHeader(wave, 19200, pid);
  assert(wave[0].duration0 == 729 && !wave[0].level0);
  assert(wave[0].duration1 == 104 && wave[0].level1);
  const char expected[] = "01010101010010010011"; // 8N1 frames for 0x55 and 0x92.
  unsigned total = wave[0].duration0 + wave[0].duration1;
  for (size_t i = 1; i < LIN_HEADER_SYMBOLS; ++i) {
    assert(wave[i].duration0 >= 52 && wave[i].duration0 <= 53);
    assert(wave[i].duration1 >= 52 && wave[i].duration1 <= 53);
    assert(wave[i].level0 == (expected[2 * (i - 1)] == '1'));
    assert(wave[i].level1 == (expected[2 * (i - 1) + 1] == '1'));
    total += wave[i].duration0 + wave[i].duration1;
  }
  assert(total == 1875);
}

static void checkEcho() {
  const uint8_t echoOnly[] = {0x55, 0x92};
  const uint8_t withBreak[] = {0x00, 0x55, 0x92, 0x00, 0xA1};
  const uint8_t uncertain[] = {0x7F, 0x55, 0x92};
  assert(linEchoLength(echoOnly, 0, 0x92) == 0);
  assert(linEchoLength(echoOnly, 1, 0x92) == 0);
  assert(linEchoLength(echoOnly, 2, 0x93) == 0);
  assert(linEchoLength(echoOnly, 2, 0x92) == 2);
  assert(linEchoLength(uncertain, 3, 0x92) == 0);
  const size_t echo = linEchoLength(withBreak, sizeof(withBreak), 0x92);
  assert(echo == 3 && withBreak[echo] == 0);
}
int main() {
  assert(linPid(0x00) == 0x80);
  assert(linPid(0x12) == 0x92);
  assert(linPid(0x3c) == 0x3c);
  const uint8_t data[] = {0x10, 0x20, 0xff};
  assert(linChecksum(data, 3, 0, false) == 0xcf);
  assert(linChecksum(data, 3, 0x92, true) == 0x3d);
  checkHeader();
  checkEcho();
  puts("SIMULATED host checks: PID, checksum, header and echo passed.");
}
