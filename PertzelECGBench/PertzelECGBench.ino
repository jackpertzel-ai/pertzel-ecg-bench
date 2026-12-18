// Pertzel Lab Season 2. Raw electrical input from the Gravity module on GPIO4.
// Board: ESP32-S3. Arduino-ESP32 3.x. The adjacent header embeds the viewer.
#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <driver/gptimer.h>
#include <esp_http_server.h>
#include <esp_random.h>
#include <esp_timer.h>
#include <lwip/sockets.h>
#include <lwip/tcp.h>
#include <inttypes.h>
#include <errno.h>
#include <string.h>
#include "viewer_page.h"

#if !defined(CONFIG_IDF_TARGET_ESP32S3)
#error Select an ESP32-S3 board for this GPIO4 bench sketch.
#endif

namespace bench {
constexpr uint8_t adcPin = 4;
constexpr uint32_t periodUs = 5000;
constexpr size_t internalHistory = 2048;
constexpr size_t minuteHistory = 60ULL * 1000000 / periodUs;
constexpr size_t maxBatch = 200;
constexpr char mimeJson[] = "application/json";
struct Sample {
  int64_t timeUs;
  uint16_t adc;
};
struct Window {
  uint64_t first;
  uint64_t next;
  uint64_t start;
  size_t count;
};

// A sequence number records a completed conversion. Device timestamps expose
// any missed 5 ms slots, while a sequence jump exposes discarded history.
class History {
 public:
  // Select the storage once, before either reader or the sampling task starts.
  void begin() {
    if (!psramFound()) return;
    auto *extended = static_cast<Sample *>(ps_malloc(minuteHistory * sizeof(Sample)));
    if (extended) {
      ring = extended;
      capacity = minuteHistory;
    }
  }

  size_t size() const { return capacity; }
  const char *storage() const { return ring == fallback ? "internal" : "PSRAM"; }

  void push(Sample sample) {
    portENTER_CRITICAL(&lock);
    ring[writeSeq % capacity] = sample;
    ++writeSeq;
    portEXIT_CRITICAL(&lock);
  }

  // -1 selects the latest limit rows. Other cursors are exclusive.
  Window read(int64_t after, Sample *destination, size_t limit) {
    portENTER_CRITICAL(&lock);
    const uint64_t end = writeSeq;
    const uint64_t first = end > capacity ? end - capacity : 0;
    uint64_t start = after < 0 ? (end > limit ? end - limit : 0)
                               : static_cast<uint64_t>(after) + 1;
    if (start < first) start = first;
    if (start > end) start = end;
    const size_t count = end - start < limit ? static_cast<size_t>(end - start) : limit;
    const size_t index = start % capacity;
    const size_t head = count < capacity - index ? count : capacity - index;
    memcpy(destination, ring + index, head * sizeof(Sample));
    memcpy(destination + head, ring, (count - head) * sizeof(Sample));
    portEXIT_CRITICAL(&lock);
    return {first, end, start, count};
  }

 private:
  Sample fallback[internalHistory]{};
  Sample *ring = fallback;
  size_t capacity = internalHistory;
  uint64_t writeSeq = 0;
  portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
};

History history;
Sample httpBatch[maxBatch];
char json[160 + maxBatch * 52]; // two 64-bit decimals, 12-bit reading, punctuation
httpd_handle_t http = nullptr;
char ssid[28];
char password[21];
char bootId[17];
TaskHandle_t sampler = nullptr;
gptimer_handle_t timerHandle = nullptr;

void randomHex(char *out, size_t bytes) {
  constexpr char alphabet[] = "0123456789abcdef";
  for (size_t i = 0; i < bytes; ++i) {
    const uint8_t byte = static_cast<uint8_t>(esp_random());
    *out++ = alphabet[byte >> 4];
    *out++ = alphabet[byte & 15];
  }
  *out = 0;
}

bool startNetwork() {
  // Enable RF for the ESP32 hardware RNG without joining an external network.
  WiFi.persistent(false);
  if (!WiFi.mode(WIFI_STA)) return false;
  randomHex(bootId, 8);
  Preferences prefs;
  if (!prefs.begin("pertzel-bench", false)) return false;
  String saved = prefs.getString("ap-pass", "");
  if (saved.length() != sizeof(password) - 1) {
    randomHex(password, 10);
    if (prefs.putString("ap-pass", password) != strlen(password)) {
      prefs.end();
      return false;
    }
  } else {
    saved.toCharArray(password, sizeof(password));
  }
  prefs.end();
  snprintf(ssid, sizeof(ssid), "Pertzel-ECG-%06" PRIX32,
           static_cast<uint32_t>(ESP.getEfuseMac() >> 24) & 0xffffffu);
  return WiFi.mode(WIFI_AP) && WiFi.softAP(ssid, password, 1, false, 2);
}

void printConnection() {
  Serial.println();
  Serial.println("Pertzel Lab | GPIO4 signal recorder");
  Serial.printf("Wi-Fi network: %s\nWi-Fi password: %s\n", ssid, password);
  Serial.print("Open http://");
  Serial.print(WiFi.softAPIP());
  Serial.println("/");
  Serial.println("USB stream: BEGIN or END on its own line. Network details: ?");
}

void sampleTask(void *) {
  int64_t lastTime = -static_cast<int64_t>(periodUs);
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    const int64_t start = esp_timer_get_time();
    // Keep the actual conversion time even if an unusually late wake is coalesced.
    if (start - lastTime < periodUs / 2) continue;
    const uint16_t value = analogRead(adcPin);
    history.push({start, value});
    lastTime = start;
  }
}

bool IRAM_ATTR wakeSampler(gptimer_handle_t, const gptimer_alarm_event_data_t *, void *context) {
  BaseType_t taskWoken = pdFALSE;
  vTaskNotifyGiveFromISR(static_cast<TaskHandle_t>(context), &taskWoken);
  return taskWoken == pdTRUE;
}

bool startSampling() {
  analogReadResolution(12);
  analogSetPinAttenuation(adcPin, ADC_11db);
  constexpr BaseType_t adcCore = portNUM_PROCESSORS > 1 ? 1 : 0;
  if (xTaskCreatePinnedToCore(sampleTask, "ecg-sample", 4096, nullptr, 6, &sampler, adcCore) != pdPASS) return false;
  gptimer_config_t timerConfig{};
  timerConfig.clk_src = GPTIMER_CLK_SRC_DEFAULT;
  timerConfig.direction = GPTIMER_COUNT_UP;
  timerConfig.resolution_hz = 1000000;
  gptimer_event_callbacks_t callbacks{};
  callbacks.on_alarm = wakeSampler;
  gptimer_alarm_config_t alarm{};
  alarm.alarm_count = periodUs;
  alarm.flags.auto_reload_on_alarm = true;
  // The hardware interrupt only wakes the sampler. ADC I/O stays in its own task.
  return gptimer_new_timer(&timerConfig, &timerHandle) == ESP_OK &&
         gptimer_register_event_callbacks(timerHandle, &callbacks, sampler) == ESP_OK &&
         gptimer_set_alarm_action(timerHandle, &alarm) == ESP_OK &&
         gptimer_enable(timerHandle) == ESP_OK && gptimer_start(timerHandle) == ESP_OK;
}

bool parseAfter(const String &input, int64_t &value) {
  if (input == "-1") { value = -1; return true; }
  if (input.isEmpty() || input.length() > 16) return false;
  for (size_t i = 0; i < input.length(); ++i) {
    if (input[i] < '0' || input[i] > '9') return false;
  }
  errno = 0;
  char *end;
  const long long parsed = strtoll(input.c_str(), &end, 10);
  if (errno || *end || parsed > 9007199254740991LL) return false;
  value = parsed;
  return true;
}

bool readAfter(httpd_req_t *req, int64_t &after) {
  const char *query = strchr(req->uri, '?');
  if (!query) return true;
  char encoded[49];
  const esp_err_t found = httpd_query_key_value(query + 1, "after", encoded, sizeof(encoded));
  if (found == ESP_ERR_NOT_FOUND) return true;
  if (found != ESP_OK) return false;
  // Older Studio URLs may percent-encode a digit or the minus sign.
  char decoded[17];
  size_t used = 0;
  for (const char *p = encoded; *p; ++p) {
    char c = *p;
    if (c == '%') {
      if (!p[1] || !p[2] || !isxdigit(static_cast<unsigned char>(p[1])) ||
          !isxdigit(static_cast<unsigned char>(p[2]))) return false;
      const char hex[3] = {p[1], p[2], 0};
      c = static_cast<char>(strtol(hex, nullptr, 16));
      p += 2;
    }
    if (used == sizeof(decoded) - 1 || (c != '-' && (c < '0' || c > '9'))) return false;
    decoded[used++] = c;
  }
  decoded[used] = 0;
  return parseAfter(decoded, after);
}

esp_err_t serveSamples(httpd_req_t *req, size_t limit) {
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  httpd_resp_set_type(req, mimeJson);
  int64_t after = -1;
  if (!readAfter(req, after)) {
    httpd_resp_set_status(req, "400 Bad Request");
    return httpd_resp_sendstr(req, "{\"error\":\"invalid after cursor\"}");
  }
  const Window w = history.read(after, httpBatch, limit);
  char bufferInfo[128] = "";
  if (after < 0) {
    snprintf(bufferInfo, sizeof(bufferInfo),
        ",\"buffer\":{\"samples\":%u,\"period_us\":%" PRIu32 ",\"memory\":\"%s\",\"psram_bytes\":%u}",
        static_cast<unsigned>(history.size()), periodUs, history.storage(),
        static_cast<unsigned>(ESP.getPsramSize()));
  }
  size_t length = snprintf(json, sizeof(json),
      "{\"boot\":\"%s\",\"first\":%" PRIu64 ",\"next\":%" PRIu64 ",\"device_us\":%" PRId64 "%s,\"samples\":[",
      bootId, w.first, w.next, esp_timer_get_time(), bufferInfo);
  for (size_t i = 0; i < w.count; ++i) {
    const Sample &s = httpBatch[i];
    const int added = snprintf(json + length, sizeof(json) - length,
        "%s[%" PRIu64 ",%" PRId64 ",%u]", i ? "," : "", w.start + i,
        s.timeUs, static_cast<unsigned>(s.adc));
    if (added < 0 || static_cast<size_t>(added) >= sizeof(json) - length - 2) {
      httpd_resp_set_status(req, "500 Internal Server Error");
      return httpd_resp_sendstr(req, "{\"error\":\"batch encoding failed\"}");
    }
    length += static_cast<size_t>(added);
  }
  json[length++] = ']';
  json[length++] = '}';
  json[length] = 0;
  return httpd_resp_send(req, json, length);
}

bool startHttp() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.core_id = 0;
  config.task_priority = 3;  // The ADC task takes priority over transmitting a page.
  config.max_req_hdr_len = 2048;
  config.max_open_sockets = 6;
  config.lru_purge_enable = true;
  config.open_fn = [](httpd_handle_t, int fd) -> esp_err_t {
    const int enabled = 1;
    return setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &enabled, sizeof(enabled)) == 0 ? ESP_OK : ESP_FAIL;
  };
  if (httpd_start(&http, &config) != ESP_OK) return false;
  // Each HTTP/1.1 client can reuse its socket. All handlers run on one server task.
  const httpd_uri_t routes[] = {
    {.uri = "/", .method = HTTP_GET, .handler = [](httpd_req_t *r) {
      httpd_resp_set_hdr(r, "Cache-Control", "no-store");
      httpd_resp_set_type(r, "text/html; charset=utf-8");
      return httpd_resp_send(r, VIEWER_HTML, sizeof(VIEWER_HTML) - 1);
    }, .user_ctx = nullptr},
    {.uri = "/cursor", .method = HTTP_GET, .handler = [](httpd_req_t *r) { return serveSamples(r, 0); }, .user_ctx = nullptr},
    {.uri = "/samples", .method = HTTP_GET, .handler = [](httpd_req_t *r) { return serveSamples(r, maxBatch); }, .user_ctx = nullptr}
  };
  for (const auto &route : routes) {
    if (httpd_register_uri_handler(http, &route) != ESP_OK) {
      httpd_stop(http);http = nullptr;
      return false;
    }
  }
  return httpd_register_err_handler(http, HTTPD_404_NOT_FOUND, [](httpd_req_t *r, httpd_err_code_t) {
    httpd_resp_set_status(r, "404 Not Found");
    httpd_resp_set_type(r, "text/plain");
    return httpd_resp_sendstr(r, "Unknown bench endpoint");
  }) == ESP_OK;
}

void serialTask(void *) {
  char command[12];
  size_t used = 0;
  bool discard = false, streaming = false, sendBoot = false;
  int64_t lastSeq = -1;
  Sample batch[24];
  for (;;) {
    while (Serial.available()) {
      const int c = Serial.read();
      if (c == '\r') continue;
      if (c != '\n') {
        if (used < sizeof(command) - 1 && !discard && c >= 32 && c <= 126)
          command[used++] = static_cast<char>(c);
        else discard = true;
        continue;
      }
      command[used] = 0;
      if (!discard && strcmp(command, "BEGIN") == 0) {
        streaming = true;
        sendBoot = true;
        lastSeq = -1;
      } else if (!discard && strcmp(command, "END") == 0) {
        streaming = false;
      } else if (!discard && strcmp(command, "?") == 0 && !streaming) {
        printConnection();
      }
      used = 0;
      discard = false;
    }
    if (streaming && sendBoot && Serial.availableForWrite() >= 24) {
      Serial.printf("#boot,%s\n", bootId);
      sendBoot = false;
    }
    if (streaming && !sendBoot && Serial.availableForWrite() >= 52) {
      const Window w = history.read(lastSeq, batch, sizeof(batch) / sizeof(batch[0]));
      for (size_t i = 0; i < w.count; ++i) {
        if (Serial.availableForWrite() < 52) break;
        char line[52];
        const uint64_t seq = w.start + i;
        const int n = snprintf(line, sizeof(line), "%" PRIu64 ",%" PRId64 ",%u\n",
            seq, batch[i].timeUs, static_cast<unsigned>(batch[i].adc));
        if (n < 1 || static_cast<size_t>(n) >= sizeof(line)) break;
        if (Serial.write(reinterpret_cast<const uint8_t *>(line), n) != static_cast<size_t>(n)) {
          streaming = false; // Reopen and send BEGIN after an interrupted transfer.
          break;
        }
        lastSeq = static_cast<int64_t>(seq);
      }
    }
    vTaskDelay(1);
  }
}

void stopOnError(const char *message) {
  for (;;) { Serial.println(message); delay(2500); }
}
} // namespace bench

void setup() {
  using namespace bench;
  Serial.begin(115200);
  if (!startNetwork()) stopOnError("Bench Wi-Fi or credential storage failed. Check board settings and restart.");
  history.begin();
  if (!startSampling()) stopOnError("Bench sampler failed to initialize.");
  if (!startHttp()) stopOnError("Bench HTTP service failed to initialize.");
  printConnection();
  if (xTaskCreate(serialTask, "ecg-serial", 4096, nullptr, 2, nullptr) != pdPASS)
    stopOnError("Bench serial service failed to initialize.");
}

void loop() {
  delay(1000);  // Sampling, the HTTP server and UART each have their own task.
}
