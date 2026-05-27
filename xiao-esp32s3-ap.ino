/**
 * Xiao ESP32S3 - WiFi Access Point
 *
 * Creates a soft access point (AP) and serves a simple status page.
 * Connect to the AP and visit http://192.168.4.1 in a browser.
 *
 * Board: Seeed XIAO ESP32S3
 * Required library: WiFi (bundled with ESP32 Arduino core)
 */

#include <WiFi.h>
#include <WebServer.h>

// ── AP Configuration ──────────────────────────────────────────────────────────
const char* AP_SSID     = "XIAO-AP";
const char* AP_PASSWORD = "12345678";   // min 8 chars; set to nullptr for open AP
const uint8_t AP_CHANNEL   = 1;         // WiFi channel 1–13
const uint8_t AP_MAX_CONN  = 4;         // max simultaneous clients

// ── Web Server ────────────────────────────────────────────────────────────────
WebServer server(80);

// ── HTML Page ─────────────────────────────────────────────────────────────────
static const char INDEX_HTML[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>XIAO ESP32S3 AP</title>
  <style>
    body { font-family: sans-serif; max-width: 480px; margin: 40px auto; padding: 0 16px; }
    h1   { color: #2e7d32; }
    td   { padding: 4px 12px 4px 0; }
  </style>
</head>
<body>
  <h1>XIAO ESP32S3</h1>
  <p>Access Point is running.</p>
  <table>
    <tr><td><b>SSID</b></td>      <td>XIAO-AP</td></tr>
    <tr><td><b>IP</b></td>        <td>192.168.4.1</td></tr>
  </table>
</body>
</html>
)rawhtml";

// ── Handlers ──────────────────────────────────────────────────────────────────
void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== XIAO ESP32S3 Access Point ===");

  // Start AP
  WiFi.mode(WIFI_AP);
  bool ok = WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, 0 /*hidden=false*/, AP_MAX_CONN);

  if (!ok) {
    Serial.println("[ERROR] softAP() failed – check password length (≥8 chars)");
    while (true) delay(1000);
  }

  IPAddress ip = WiFi.softAPIP();
  Serial.printf("[AP]  SSID     : %s\n", AP_SSID);
  Serial.printf("[AP]  Password : %s\n", AP_PASSWORD ? AP_PASSWORD : "(open)");
  Serial.printf("[AP]  IP       : %s\n", ip.toString().c_str());
  Serial.printf("[AP]  Channel  : %d\n", AP_CHANNEL);

  // Register web routes
  server.on("/", HTTP_GET, handleRoot);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("[HTTP] Server started on port 80");
}

// ── Loop ──────────────────────────────────────────────────────────────────────
void loop() {
  server.handleClient();

  // Optional: periodically report connected clients
  static unsigned long lastReport = 0;
  if (millis() - lastReport >= 5000) {
    lastReport = millis();
    Serial.printf("[AP]  Connected clients: %d\n", WiFi.softAPgetStationNum());
  }
}
