#include <Arduino.h>
#include <esp_camera.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <time.h>
#include "settings.h"

HardwareSerial calc(1);
bool cameraReady;

bool setupCamera() {
  camera_config_t c{};
  c.pin_pwdn = 32;
  c.pin_reset = -1;
  c.pin_xclk = 0;
  c.pin_sccb_sda = 26;
  c.pin_sccb_scl = 27;
  c.pin_d0 = 5;
  c.pin_d1 = 18;
  c.pin_d2 = 19;
  c.pin_d3 = 21;
  c.pin_d4 = 36;
  c.pin_d5 = 39;
  c.pin_d6 = 34;
  c.pin_d7 = 35;
  c.pin_vsync = 25;
  c.pin_href = 23;
  c.pin_pclk = 22;
  c.xclk_freq_hz = 20000000;
  c.ledc_timer = LEDC_TIMER_0;
  c.ledc_channel = LEDC_CHANNEL_0;
  c.pixel_format = PIXFORMAT_JPEG;
  c.frame_size = FRAMESIZE_XGA;
  c.jpeg_quality = 10;
  c.fb_count = 1;
  c.fb_location = CAMERA_FB_IN_PSRAM;
  c.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  return psramFound() && esp_camera_init(&c) == ESP_OK;
}

void capture(const char *mode) {
  if (!cameraReady) { calc.println("ERR Camera or PSRAM unavailable"); return; }
  if (WiFi.status() != WL_CONNECTED) { calc.println("ERR Wi-Fi disconnected"); return; }
  if (time(nullptr) < 1700000000) { calc.println("ERR Waiting for internet clock"); return; }
  // Drop the queued frame so the photo reflects the current aim.
  camera_fb_t *queued = esp_camera_fb_get();
  if (queued) esp_camera_fb_return(queued);
  camera_fb_t *frame = esp_camera_fb_get();
  if (!frame) { calc.println("ERR Capture failed"); return; }
  if (frame->len > 512 * 1024) {
    esp_camera_fb_return(frame);
    calc.println("ERR Photo exceeds upload limit");
    return;
  }
  WiFiClientSecure tls;
  tls.setCACert(SERVER_ROOT_CA);
  HTTPClient http;
  const String url = String(SERVER_URL) + "/capture/" + mode;
  if (!http.begin(tls, url)) {
    esp_camera_fb_return(frame);
    calc.println("ERR Invalid backend URL");
    return;
  }
  http.setConnectTimeout(6000);
  http.setTimeout(38000);
  http.addHeader("Content-Type", "image/jpeg");
  http.addHeader("Authorization", String("Bearer ") + SIDECAR_TOKEN);
  const int code = http.POST(frame->buf, frame->len);
  esp_camera_fb_return(frame);
  if (code == 200) {
    String answer = http.getString();
    answer.replace("\r", " ");
    answer.replace("\n", " ");
    calc.println(String("OK ") + answer.substring(0, 460));
  } else {
    calc.println(String("ERR Backend status ") + code);
  }
  http.end();
}

void setup() {
  calc.begin(9600, SERIAL_8N1, 13, 14);
  Serial.begin(115200);
  cameraReady = setupCamera();
  Serial.println(cameraReady ? "Camera ready" : "Camera initialization failed");
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  configTime(0, 0, "time.google.com", "pool.ntp.org");
}

void loop() {
  static String command;
  while (calc.available()) {
    char ch = calc.read();
    if (ch == '\r') continue;
    if (ch != '\n') {
      if (command.length() < 32) command += ch;
      continue;
    }
    if (command == "PING") calc.println("OK Camera link connected");
    else if (command == "EXPLAIN") capture("explain");
    else if (command == "HINT") capture("hint");
    else if (command == "DESCRIBE") capture("describe");
    else calc.println("ERR Unknown command");
    command = "";
  }
  delay(5);
}
