/*
  Automatic Solar Panel Cleaning System
  Board: ESP8266 NodeMCU
  Motor driver: L298N
  Pump: DC pump switched by a relay module

  IMPORTANT:
  - This version uses timed forward/reverse movement because the report does not
    specify end-stop/limit-switch hardware or exact sensor wiring.
  - Test with wheels lifted and pump disconnected before placing it on a panel.
  - The timed cycle is a prototype control strategy, NOT proof of full panel coverage.
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ---------------- Wi-Fi access point ----------------
const char* AP_SSID = "SolarCleaner";
const char* AP_PASSWORD = "cleanpanel123"; // At least 8 characters

ESP8266WebServer server(80);

// ---------------- Pin mapping (NodeMCU labels) ----------------
// L298N IN1/IN2 control motor group A; IN3/IN4 control motor group B.
// Leave ENA and ENB jumpers fitted for full-speed operation.
const uint8_t IN1_PIN = D1; // GPIO5
const uint8_t IN2_PIN = D2; // GPIO4
const uint8_t IN3_PIN = D5; // GPIO14
const uint8_t IN4_PIN = D6; // GPIO12
const uint8_t PUMP_RELAY_PIN = D7; // GPIO13

// Most relay modules are active LOW. Change to false if yours is active HIGH.
const bool RELAY_ACTIVE_LOW = true;

// ---------------- Cleaning-cycle settings ----------------
// Adjust these after testing your robot on a safe test surface.
const unsigned long LEG_TIME_MS = 5000;       // travel time in one direction
const unsigned long CLEANING_TIME_MS = 30000; // total automatic cycle duration

enum Motion { STOPPED, FORWARD, BACKWARD };
Motion motion = STOPPED;

bool cleaningCycle = false;
bool pumpOn = false;
unsigned long cycleStartedAt = 0;
unsigned long legStartedAt = 0;
unsigned long lastDirectionChange = 0;

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Solar Panel Cleaner</title>
<style>
body{font-family:Arial,sans-serif;background:#f3f6f8;margin:0;padding:20px;color:#17202a}
.card{max-width:520px;margin:auto;background:white;padding:22px;border-radius:14px;box-shadow:0 2px 12px #0001}
h2{margin-top:0;color:#176b45}.grid{display:grid;grid-template-columns:1fr 1fr;gap:10px}
button{padding:15px;border:0;border-radius:9px;background:#1677c8;color:white;font-size:16px}
.stop{background:#c0392b}.pump{background:#8e44ad}.auto{background:#16834a}
#status{background:#eef3f5;padding:12px;border-radius:8px;margin:15px 0;line-height:1.6}
small{color:#566573}
</style></head><body><div class="card">
<h2>☀ Solar Panel Cleaning System</h2>
<p>Connect to the robot's Wi-Fi and use these controls.</p>
<div id="status">Loading status...</div>
<div class="grid">
<button onclick="cmd('forward')">Forward</button>
<button onclick="cmd('backward')">Backward</button>
<button onclick="cmd('left')">Turn Left</button>
<button onclick="cmd('right')">Turn Right</button>
<button class="auto" onclick="cmd('start')">Start Auto Clean</button>
<button class="stop" onclick="cmd('stop')">STOP ALL</button>
<button class="pump" onclick="cmd('pump_on')">Pump ON</button>
<button class="pump" onclick="cmd('pump_off')">Pump OFF</button>
</div>
<p><small>Automatic cleaning runs for the configured duration and alternates direction
at the configured interval. Supervise the robot at all times.</small></p>
</div>
<script>
async function cmd(c){
  try { const r=await fetch('/'+c); const t=await r.text(); document.getElementById('status').innerText=t; }
  catch(e){ document.getElementById('status').innerText='Connection error'; }
}
async function refresh(){
  try { const r=await fetch('/status'); document.getElementById('status').innerText=await r.text(); }
  catch(e){}
}
setInterval(refresh,2000); refresh();
</script></body></html>
)rawliteral";

void setRelay(bool on) {
  pumpOn = on;
  digitalWrite(PUMP_RELAY_PIN,
    RELAY_ACTIVE_LOW ? (on ? LOW : HIGH) : (on ? HIGH : LOW));
}

void stopMotors() {
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, LOW);
  digitalWrite(IN4_PIN, LOW);
  motion = STOPPED;
}

void moveForward() {
  // Both motor groups rotate in their forward direction.
  digitalWrite(IN1_PIN, HIGH); digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, HIGH); digitalWrite(IN4_PIN, LOW);
  motion = FORWARD;
}

void moveBackward() {
  digitalWrite(IN1_PIN, LOW); digitalWrite(IN2_PIN, HIGH);
  digitalWrite(IN3_PIN, LOW); digitalWrite(IN4_PIN, HIGH);
  motion = BACKWARD;
}

void turnLeft() {
  // Differential turn: left group backward, right group forward.
  digitalWrite(IN1_PIN, LOW);  digitalWrite(IN2_PIN, HIGH);
  digitalWrite(IN3_PIN, HIGH); digitalWrite(IN4_PIN, LOW);
  motion = STOPPED; // A turning command is momentary/manual.
}

void turnRight() {
  digitalWrite(IN1_PIN, HIGH); digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, LOW);  digitalWrite(IN4_PIN, HIGH);
  motion = STOPPED;
}

String motionName() {
  if (motion == FORWARD) return "Forward";
  if (motion == BACKWARD) return "Backward";
  return "Stopped";
}

String statusText() {
  String s = "Robot: " + motionName();
  s += "\nPump: "; s += pumpOn ? "ON" : "OFF";
  s += "\nAutomatic cycle: "; s += cleaningCycle ? "RUNNING" : "IDLE";
  s += "\nWi-Fi: " + WiFi.softAPIP().toString();
  return s;
}

void stopAll() {
  cleaningCycle = false;
  stopMotors();
  setRelay(false);
}

void handleRoot() {
  server.send_P(200, "text/html", PAGE);
}

void handleStatus() {
  server.send(200, "text/plain", statusText());
}

void handleCommand() {
  String path = server.uri();
  if (path == "/forward") {
    cleaningCycle = false; setRelay(false); moveForward();
  } else if (path == "/backward") {
    cleaningCycle = false; setRelay(false); moveBackward();
  } else if (path == "/left") {
    cleaningCycle = false; setRelay(false); turnLeft();
  } else if (path == "/right") {
    cleaningCycle = false; setRelay(false); turnRight();
  } else if (path == "/pump_on") {
    setRelay(true);
  } else if (path == "/pump_off") {
    setRelay(false);
  } else if (path == "/start") {
    cleaningCycle = true;
    cycleStartedAt = millis();
    legStartedAt = millis();
    lastDirectionChange = millis();
    setRelay(true);
    moveForward();
  } else if (path == "/stop") {
    stopAll();
  } else {
    server.send(404, "text/plain", "Unknown command");
    return;
  }
  server.send(200, "text/plain", statusText());
}

void setupRoutes() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/forward", HTTP_GET, handleCommand);
  server.on("/backward", HTTP_GET, handleCommand);
  server.on("/left", HTTP_GET, handleCommand);
  server.on("/right", HTTP_GET, handleCommand);
  server.on("/pump_on", HTTP_GET, handleCommand);
  server.on("/pump_off", HTTP_GET, handleCommand);
  server.on("/start", HTTP_GET, handleCommand);
  server.on("/stop", HTTP_GET, handleCommand);
  server.begin();
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1_PIN, OUTPUT); pinMode(IN2_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT); pinMode(IN4_PIN, OUTPUT);
  pinMode(PUMP_RELAY_PIN, OUTPUT);

  stopMotors();
  setRelay(false);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  setupRoutes();

  Serial.println();
  Serial.println("Solar Panel Cleaning System ready.");
  Serial.print("Connect phone to Wi-Fi: "); Serial.println(AP_SSID);
  Serial.print("Password: "); Serial.println(AP_PASSWORD);
  Serial.print("Open browser: http://"); Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();

  if (cleaningCycle) {
    unsigned long now = millis();

    // Stop automatically when the configured cycle duration expires.
    if (now - cycleStartedAt >= CLEANING_TIME_MS) {
      stopAll();
      Serial.println("Cleaning cycle completed.");
      return;
    }

    // Alternate direction after each travel interval.
    if (now - lastDirectionChange >= LEG_TIME_MS) {
      if (motion == FORWARD) moveBackward();
      else moveForward();
      lastDirectionChange = now;
    }
  }
}
