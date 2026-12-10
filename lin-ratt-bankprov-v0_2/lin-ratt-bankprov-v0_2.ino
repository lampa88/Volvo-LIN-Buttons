#include <Arduino.h>
#include "driver/rmt_tx.h"
#include "driver/uart.h"
#include "lin_protocol.h"

// The default is the verified v0.2 wiring. The opt-in profile is for bench testing.
#ifdef LAMPAS_SHARED_S3_LIN
constexpr int LIN_TX = 4;
constexpr int LIN_RX = 5;
constexpr uart_port_t LIN_UART = UART_NUM_2;
#else
constexpr int LIN_TX = 17;
constexpr int LIN_RX = 18;
constexpr uart_port_t LIN_UART = UART_NUM_1;
#endif
constexpr int LIN_EN = 16;
constexpr int LIN_BAUD = 19200;
constexpr unsigned RESPONSE_WINDOW_MS = 25;
static rmt_channel_handle_t headerTx;
static rmt_encoder_handle_t headerEncoder;
static rmt_symbol_word_t headerSymbols[LIN_HEADER_SYMBOLS];
static rmt_symbol_word_t idleSymbol;
static bool linReady;

static esp_err_t sendWaveform(const rmt_symbol_word_t *symbols, size_t count) {
  rmt_transmit_config_t config = {};
  config.flags.eot_level = 1;
  esp_err_t result = rmt_transmit(headerTx, headerEncoder, symbols,
                                  count * sizeof(*symbols), &config);
  if (result != ESP_OK) return result;
  return rmt_tx_wait_all_done(headerTx, 10);
}

static esp_err_t initLin() {
  uart_config_t rx = {};
  rx.baud_rate = LIN_BAUD;
  rx.data_bits = UART_DATA_8_BITS;
  rx.parity = UART_PARITY_DISABLE;
  rx.stop_bits = UART_STOP_BITS_1;
  rx.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
  rx.source_clk = UART_SCLK_DEFAULT;
  esp_err_t result = uart_param_config(LIN_UART, &rx);
  if (result != ESP_OK) return result;
  // RMT owns TXD. The UART is connected only to RXD.
  result = uart_set_pin(LIN_UART, UART_PIN_NO_CHANGE, LIN_RX,
                        UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
  if (result != ESP_OK) return result;
  result = uart_driver_install(LIN_UART, 256, 0, 0, nullptr, 0);
  if (result != ESP_OK) return result;
  result = uart_set_rx_timeout(LIN_UART, 2);
  if (result != ESP_OK) return result;

  rmt_tx_channel_config_t tx = {};
  tx.gpio_num = static_cast<gpio_num_t>(LIN_TX);
  tx.clk_src = RMT_CLK_SRC_DEFAULT;
  tx.resolution_hz = LIN_WAVEFORM_HZ;
  tx.mem_block_symbols = 48;
  tx.trans_queue_depth = 1;
  result = rmt_new_tx_channel(&tx, &headerTx);
  if (result != ESP_OK) return result;
  rmt_copy_encoder_config_t encoder = {};
  result = rmt_new_copy_encoder(&encoder, &headerEncoder);
  if (result != ESP_OK) return result;
  result = rmt_enable(headerTx);
  if (result != ESP_OK) return result;

  // Establish the high idle level before enabling the transceiver.
  idleSymbol.level0 = idleSymbol.level1 = 1;
  idleSymbol.duration0 = idleSymbol.duration1 = 50;
  return sendWaveform(&idleSymbol, 1);
}

static void printBytes(const uint8_t *bytes, size_t count) {
  if (!count) Serial.print("-");
  for (size_t i = 0; i < count; ++i) {
    if (i) Serial.print(',');
    Serial.printf("%02X", bytes[i]);
  }
}

static bool readFrame(unsigned id, unsigned expectedLength) {
  const uint8_t pid = linPid(id);
  LinPulsePair pulses[LIN_HEADER_SYMBOLS];
  linHeader(pulses, LIN_BAUD, pid);
  for (size_t i = 0; i < LIN_HEADER_SYMBOLS; ++i) {
    headerSymbols[i].duration0 = pulses[i].duration0;
    headerSymbols[i].duration1 = pulses[i].duration1;
    headerSymbols[i].level0 = pulses[i].level0;
    headerSymbols[i].level1 = pulses[i].level1;
  }
  const unsigned long start = millis();
  esp_err_t result = uart_flush_input(LIN_UART);
  if (result == ESP_OK) result = sendWaveform(headerSymbols, LIN_HEADER_SYMBOLS);
  if (result != ESP_OK) {
    digitalWrite(LIN_EN, LOW);
    linReady = false;
    Serial.printf("t_ms=%lu baud=%d ID=0x%02X PID=0x%02X status=IO_ERROR error=%s\n",
                  start, LIN_BAUD, id, pid, esp_err_to_name(result));
    return false;
  }
  uint8_t buf[32];
  size_t count = 0;
  bool overflow = false;
  const unsigned long responseStart = millis();
  while (millis() - responseStart < RESPONSE_WINDOW_MS) {
    uint8_t chunk[16];
    int received = uart_read_bytes(LIN_UART, chunk, sizeof(chunk), 0);
    for (int i = 0; i < received; ++i) {
      if (count < sizeof(buf)) buf[count++] = chunk[i];
      else overflow = true;
    }
    delay(1);
  }
  Serial.printf("t_ms=%lu baud=%d ID=0x%02X PID=0x%02X ", start, LIN_BAUD, id, pid);
  const size_t echo = linEchoLength(buf, count, pid);
  if (overflow || !echo) {
    Serial.printf("status=%s raw=", overflow ? "OVERFLOW" : "ECHO_UNCERTAIN");
    printBytes(buf, count);
    Serial.println(" checksum=unknown");
    return true;
  }
  const size_t n = count - echo;
  Serial.printf("status=%s break_artifact=%s echo=", n ? "RESPONSE_CANDIDATE" : "ECHO_ONLY",
                echo == 3 ? "00" : "-");
  printBytes(buf + echo - 2, 2);
  Serial.print(" response_raw=");
  printBytes(buf + echo, n);
  if (!n || expectedLength == 0) {
    Serial.println(" length=unknown checksum=unknown");
  } else if (n != expectedLength + 1) {
    Serial.printf(" length=MISMATCH observed=%u expected_data=%u checksum=unknown\n", (unsigned)n, expectedLength);
  } else {
    uint8_t cs = buf[count - 1];
    bool classic = linChecksum(buf + echo, expectedLength, 0, false) == cs;
    bool enhanced = linChecksum(buf + echo, expectedLength, pid, true) == cs;
    Serial.printf(" length=matches_assumption data=%u checksum_classic=%s checksum_enhanced=%s\n", expectedLength, classic ? "match" : "no", enhanced ? "match" : "no");
  }
  return true;
}

void setup() {
  pinMode(LIN_EN, OUTPUT);
  digitalWrite(LIN_EN, LOW);
  Serial.begin(115200);
  const esp_err_t result = initLin();
  linReady = result == ESP_OK;
  if (!linReady) Serial.printf("LIN init failed: %s. TX disabled.\n", esp_err_to_name(result));
  Serial.println("LIN bankprov v0.2: TX disabled. Commands: poll <ID decimal 0-59> <data length 0-8> <count 1-100> <interval ms 100-5000>; stop");
  Serial.println("0 length means unknown. Hardware and wiring must be verified first.");
}

void loop() {
  if (!Serial.available()) { delay(10); return; }
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (!linReady) { Serial.println("LIN disabled; reset after checking initialization."); return; }
  unsigned id, len, count, interval;
  char extra;
  if (sscanf(line.c_str(), "poll %u %u %u %u %c", &id, &len, &count, &interval, &extra) != 4 || id > 59 || len > 8 || count < 1 || count > 100 || interval < 100 || interval > 5000) {
    digitalWrite(LIN_EN, LOW);
    Serial.println("Invalid command; TX disabled. Example: poll 18 0 30 500");
    return;
  }
  digitalWrite(LIN_EN, HIGH); // RMT TX is already idle high.
  delay(10);
  Serial.println("Polling; send stop followed by Enter to stop.");
  for (unsigned i = 0; i < count; ++i) {
    if (Serial.available()) { Serial.readStringUntil('\n'); Serial.println("Stopped."); break; }
    if (!readFrame(id, len)) break;
    unsigned long started = millis();
    while (millis() - started < interval) {
      if (Serial.available()) break;
      delay(5);
    }
  }
  digitalWrite(LIN_EN, LOW);
  Serial.println("TX disabled.");
}
