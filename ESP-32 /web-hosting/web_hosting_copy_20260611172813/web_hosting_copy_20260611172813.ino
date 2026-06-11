#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Adafruit_NeoPixel.h>

// Maftuna's Wifi
const char* ssid = "Maftuna's";
const char* password = "ukhx1550";



// Amirbek's Wifi
// const char* ssid = "Amirbek Iphone";
// const char* password = "0987654321";

#define LED_PIN 48
#define NUMPIXELS 1
#define OUT1 11
#define OUT2 14

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);
WebServer server(80);

String html =
  "<html><body>"
  "<h2>ESP32 Control</h2>"
  "<a href=\"/on\"><button>Turn ON</button></a><br/><br/>"
  "<a href=\"/off\"><button>Turn OFF</button></a>"
  "</body></html>";

void manageLightArduinoLight(bool state) {
  if (state) {
    pixels.setPixelColor(0, pixels.Color(0, 255, 0));
  } else {
    pixels.clear();
  }
  pixels.show();
}

void handleRoot() {
  server.send(200, "text/html", html);
}

void handleOn() {
  manageLightArduinoLight(true);
  Serial.println("LED ON");

  digitalWrite(OUT1, LOW);
  digitalWrite(OUT2, HIGH);

  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff() {
  manageLightArduinoLight(false);
  Serial.println("LED OFF");

  digitalWrite(OUT1, HIGH);
  digitalWrite(OUT2, LOW);

  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  pixels.begin();
  pixels.clear();
  pixels.show();

  pinMode(OUT1, OUTPUT);
  pinMode(OUT2, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println(WiFi.localIP());

  if (MDNS.begin("esp32")) {
    Serial.println("Open: http://esp32.local/");
  }

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}