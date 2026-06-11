#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>

const char* ssid = "iPhone Amir";
const char* password = "0987654321";

WebServer server(80);

void handleRoot() {
  server.send(200, "application/json", "{\"status\":\"Web is running\"}");
}

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("Sketch started");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  if (MDNS.begin("iphone")) {
    Serial.println("mDNS initialized");
    Serial.println("Open: http://iphone.local/");
  } else {
    Serial.println("Error setting up mDNS");
  }

  server.on("/", handleRoot);
  server.on("/health", handleRoot);

  server.begin();

  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  delay(2);
}