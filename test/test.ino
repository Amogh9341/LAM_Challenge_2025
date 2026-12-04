#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_OpenNetwork";
WebServer server(80);

void handleRoot() {
  server.send(200, "text/plain", "Hello from ESP32!");
}

void handleData() {
  if (server.hasArg("msg")) {
    String msg = server.arg("msg");
    Serial.println("Received: " + msg);
    server.send(200, "text/plain", "ESP received: " + msg);
  } else {
    server.send(400, "text/plain", "Missing msg");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.softAP(ssid);
  Serial.println("Access Point started");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}
