#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h> // Include mDNS library
#include "html.h"

// 1. CONFIGURATION MATRIX
// const String DeviceName = "olededitor"; // This will become http://relay.local
const char* ssid = "ESP32_Test";
const char* password = "ThisIsATest";

// const int RELAY_PIN = 12;
bool relayState = false;
WebServer server(80);

void setup() {
  Serial.begin(115200);
  // pinMode(RELAY_PIN, OUTPUT);
  // digitalWrite(RELAY_PIN, LOW);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.print("[OK] Connected. Operational Node IP: "); Serial.println(WiFi.localIP());
  
  // Dynamic mDNS initialization using your DeviceName variable [INDEX]
  if (MDNS.begin(DeviceName.c_str())) { 
    Serial.print("[OK] mDNS engine running. Access layout via: http://");
    Serial.print(DeviceName);
    Serial.println(".local");
  }
  
  server.on("/", []() { server.send(200, "text/html", html_page); });
  server.on("/toggle", []() {
    relayState = !relayState;
    // digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
    server.send(200, "application/json", "{\"status\":" + String(relayState ? 1 : 0) + "}");
    Serial.print(relayState);
    Serial.print("\t");
    Serial.println("Test");
  });
  server.begin();
}

void loop() { 
  server.handleClient(); 
}