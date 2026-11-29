#include <WiFi.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const char* ssid = "TU_RED_WIFI";
const char* password = "TU_PASSWORD_WIFI";
const char* serverUrl = "http://192.168.0.175:5000/api/mediciones";

const int PIN_DS18B20 = 4;
const int PIN_PH      = 34;
const int PIN_TDS     = 35;

const float VREF = 3.3;
const float ADC_RES = 4095.0;
const float PH_OFFSET = 0.00;
const float TDS_FACTOR = 0.5;

OneWire oneWire(PIN_DS18B20);
DallasTemperature sensorTemp(&oneWire);

float leerVoltajeEstable(int pin) {
  int muestras[10];
  for (int i = 0; i < 10; i++) {
    muestras[i] = analogRead(pin);
    delay(20);
  }
  for (int i = 0; i < 9; i++) {
    for (int j = i + 1; j < 10; j++) {
      if (muestras[i] > muestras[j]) {
        int temp = muestras[i];
        muestras[i] = muestras[j];
        muestras[j] = temp;
      }
    }
  }
  float promedioCentral = (muestras[4] + muestras[5]) / 2.0;
  return (promedioCentral * VREF) / ADC_RES;
}

void setup() {
  Serial.begin(115200);
  sensorTemp.begin();
  analogReadResolution(12);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado");
}

void loop() {
  sensorTemp.requestTemperatures();
  float temperatura = sensorTemp.getTempCByIndex(0);
  if (temperatura == DEVICE_DISCONNECTED_C || temperatura < -10.0) {
    temperatura = 25.0;
  }

  float voltajePH = leerVoltajeEstable(PIN_PH);
  float ph = 3.5 * voltajePH + PH_OFFSET;

  float voltajeTDS = leerVoltajeEstable(PIN_TDS);
  float coefCompensacion = 1.0 + 0.02 * (temperatura - 25.0);
  float voltajeCompensado = voltajeTDS / coefCompensacion;
  float tds = (133.42 * pow(voltajeCompensado, 3)
             - 255.86 * pow(voltajeCompensado, 2)
             + 857.39 * voltajeCompensado) * TDS_FACTOR;
  if (tds < 0) tds = 0.0;

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"ph\":" + String(ph, 2) +
                     ",\"temperatura\":" + String(temperatura, 2) +
                     ",\"tds\":" + String(tds, 2) + "}";

    int httpCode = http.POST(payload);
    if (httpCode > 0) {
      Serial.println(http.getString());
    }
    http.end();
  }
  delay(10000);
}
