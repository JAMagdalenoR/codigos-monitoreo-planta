#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "TU_RED_WIFI";
const char* password = "TU_PASSWORD_WIFI";
const char* serverUrl = "http://192.168.0.175:5000/api/mediciones";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    float ph = 6.85;
    float temperatura = 25.8;
    float tds = 275.4;

    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"ph\":" + String(ph, 2) +
                     ",\"temperatura\":" + String(temperatura, 2) +
                     ",\"tds\":" + String(tds, 2) + "}";

    http.POST(payload);
    http.end();
  }
  delay(10000);
}
