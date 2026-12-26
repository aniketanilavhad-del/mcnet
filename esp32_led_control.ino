#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32-LED";
const char* password = "12345678";

const int pins[5] = {13, 14, 25, 26, 27};
bool state[5] = {false, false, false, false, false};

WebServer server(80);

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
    "<style>"
    "body{font-family:sans-serif;text-align:center;background:#111;color:#fff}"
    "a{display:block;max-width:300px;margin:12px auto;padding:18px;"
    "border-radius:12px;text-decoration:none;color:#fff;font-size:20px}"
    ".on{background:#16a34a}.off{background:#555}"
    "</style></head><body><h2>ESP32 LED Control</h2>";

  for (int i = 0; i < 5; i++) {
    html += "<a class='" + String(state[i] ? "on" : "off") +
            "' href='/toggle?led=" + String(i) + "'>LED " + String(i + 1) +
            (state[i] ? " : ON" : " : OFF") + "</a>";
  }

  html += "<a class='on' href='/all?s=1'>ALL ON</a>"
          "<a class='off' href='/all?s=0'>ALL OFF</a>"
          "</body></html>";
  server.send(200, "text/html", html);
}

void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleToggle() {
  if (server.hasArg("led")) {
    int i = server.arg("led").toInt();
    if (i >= 0 && i < 5) {
      state[i] = !state[i];
      digitalWrite(pins[i], state[i]);
    }
  }
  goHome();
}

void handleAll() {
  bool on = server.arg("s") == "1";
  for (int i = 0; i < 5; i++) {
    state[i] = on;
    digitalWrite(pins[i], on);
  }
  goHome();
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 5; i++) {
    pinMode(pins[i], OUTPUT);
    digitalWrite(pins[i], LOW);
  }

  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.on("/all", handleAll);
  server.begin();
}

void loop() {
  server.handleClient();
}
