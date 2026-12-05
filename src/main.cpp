#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const int PIN_LUZ = 34;       // Potenciómetro (simula el sensor de luz)

WebServer server(80);
bool servidorActivo = false;
int lecturaRaw = 0;
float porcentaje = 0.0;

String estadoLuz(float p) {
  if (p < 33) return "Oscuro";
  if (p < 66) return "Medio";
  return "Brillante";
}

void handleRoot() {
  String html = "<html><head><meta charset='UTF-8'>"
                "<meta http-equiv='refresh' content='2'>"
                "<title>Monitor de luminosidad</title></head><body>"
                "<h1>Monitor de luminosidad</h1>"
                "<p>Lectura ADC: " + String(lecturaRaw) + " / 4095</p>"
                "<p>Porcentaje: " + String(porcentaje, 1) + " %</p>"
                "<p>Estado: " + estadoLuz(porcentaje) + "</p>"
                "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  WiFi.begin(ssid, password);
  unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 8000) {
    delay(200);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Wi-Fi conectado. IP: ");
    Serial.println(WiFi.localIP());
    server.on("/", handleRoot);
    server.begin();
    servidorActivo = true;
  } else {
    Serial.println("Wi-Fi no disponible: solo se muestra el monitor serial.");
  }
}

void loop() {
  if (servidorActivo) server.handleClient();

  static unsigned long ultimo = 0;
  if (millis() - ultimo >= 1000) {
    ultimo = millis();
    lecturaRaw = analogRead(PIN_LUZ);
    porcentaje = lecturaRaw * 100.0 / 4095.0;

    Serial.printf("ADC=%d | Luz=%.1f %% | Estado=%s\n",
                  lecturaRaw, porcentaje, estadoLuz(porcentaje).c_str());
  }
}