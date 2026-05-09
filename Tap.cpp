#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <WebServer.h>
#include "base64.h"

const char* ssid = "Kannan";
const char* password = "Ka@445nnan";

#define BOT_TOKEN "YOUR_BOT_TOKEN"
#define CHAT_ID "YOUR_CHAT_ID"

String accountSid = "YOUR_SID";
String authToken  = "YOUR_TOKEN";
String fromNumber = "YOUR_TWILIO_NUMBER";
String toNumber   = "YOUR_PHONE";
String twimlUrl   = "YOUR_TWIML_URL";

#define TOUCH_SENSOR_PIN 4
#define BUZZER_PIN 26
#define LED_PIN 25

const unsigned long TAP_WINDOW = 1500;
const unsigned long REQUEST_WINDOW = 3000;
const unsigned long DEBOUNCE_TIME = 200;

bool lastSensorState = false;
unsigned long lastTapTime = 0;
unsigned long requestModeStart = 0;

int tapCount = 0;
int requestTapCount = 0;
bool inRequestMode = false;

WebServer server(80);

String patientName = "Kannan";
String caretakerName = "Care Taker";
String systemStatus = "Normal";
String currentMessage = "System Ready";

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

String voiceFileURL = "https://github.com/itsKannan04/esp32-alert/raw/main/alert.ogg";

void handleRoot() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body {
  margin: 0;
  font-family: 'Segoe UI', sans-serif;
  background: linear-gradient(135deg, #0f172a, #1e293b);
  color: white;
  text-align: center;
}
.container {
  padding: 20px;
}
.card {
  background: rgba(255,255,255,0.05);
  backdrop-filter: blur(10px);
  margin: 15px;
  padding: 20px;
  border-radius: 15px;
}
h1 {
  color: #38bdf8;
}
.status-normal { color: #22c55e; }
.status-emergency { color: #ef4444; font-weight: bold; }
.status-request { color: #facc15; }
.big { font-size: 22px; }
</style>
<meta http-equiv="refresh" content="2">
</head>
<body>

<div class="container">

<h1>🏥 Smart Healthcare System</h1>

<div class="card">
<p><b>👤 Patient:</b> )rawliteral" + patientName + R"rawliteral(</p>
<p><b>🧑‍⚕️ Caretaker:</b> )rawliteral" + caretakerName + R"rawliteral(</p>
</div>

<div class="card">
<p><b>📊 Tap Count:</b> )rawliteral" + String(tapCount) + R"rawliteral(</p>
<p><b>📊 Request Taps:</b> )rawliteral" + String(requestTapCount) + R"rawliteral(</p>
</div>

<div class="card">
<p class="big">)rawliteral" + currentMessage + R"rawliteral(</p>
</div>

<div class="card">
)rawliteral";

  if (systemStatus == "Emergency") {
    page += "<p class='status-emergency'>🚨 EMERGENCY ALERT</p>";
  } else if (systemStatus == "Request") {
    page += "<p class='status-request'>📢 Request Mode Active</p>";
  } else {
    page += "<p class='status-normal'>✅ System Normal</p>";
  }

  page += R"rawliteral(
</div>

</div>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}


void beepBuzzer(int times, int delayMs = 150) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    delay(delayMs);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    delay(delayMs);
  }
}

void blinkLED(int times, int delayMs = 150) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(delayMs);
    digitalWrite(LED_PIN, LOW);
    delay(delayMs);
  }
}

void instantTapFeedback() {
  digitalWrite(LED_PIN, HIGH);
  delay(50);
  digitalWrite(LED_PIN, LOW);
}

void sendTelegramText(String message) {
  bot.sendMessage(CHAT_ID, message, "");
}

void sendTelegramVoice(String voiceUrl) {
  WiFiClientSecure httpsClient;
  httpsClient.setInsecure();
  if (httpsClient.connect("api.telegram.org", 443)) {
    String url = "/bot" + String(BOT_TOKEN) +
                 "/sendVoice?chat_id=" + CHAT_ID +
                 "&voice=" + voiceUrl;

    httpsClient.print(String("GET ") + url + " HTTP/1.1\r\n" +
                      "Host: api.telegram.org\r\nConnection: close\r\n\r\n");
  }
}


void enterRequestMode() {
  systemStatus = "Request";
  currentMessage = "1 Tap → Water | 2 Tap → Bathroom | 3 Tap → Help";

  sendTelegramText("📢 Choose request:\n1 tap → Water\n2 taps → Bathroom\n3 taps → Assistance");

  beepBuzzer(2);
  blinkLED(2);

  inRequestMode = true;
  requestTapCount = 0;
  requestModeStart = millis();
}

void handleRequestSelection(int count) {

  if (count == 1) {
    currentMessage = "💧 Water Requested";
    sendTelegramText("💧 Water needed");
  }
  else if (count == 2) {
    currentMessage = "🚪 Bathroom Assistance";
    sendTelegramText("🚪 Bathroom needed");
  }
  else if (count == 3) {
    currentMessage = "🙋 General Assistance";
    sendTelegramText("🙋 Assistance needed");
  }
  else {
    currentMessage = "⚠️ Invalid Request";
  }

  systemStatus = "Normal";
}

void triggerEmergencyAlert() {
  systemStatus = "Emergency";
  currentMessage = "🚨 EMERGENCY TRIGGERED";

  sendTelegramText("🚨 EMERGENCY!");
  sendTelegramVoice(voiceFileURL);

  blinkLED(5);
  beepBuzzer(5);
}

void triggerCallAlert() {
  currentMessage = "📞 Calling Caretaker...";
  sendTelegramText("📞 Calling...");
  beepBuzzer(4);
  blinkLED(4);
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  client.setInsecure();

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}


void loop() {

  server.handleClient();

  bool currentSensorState = digitalRead(TOUCH_SENSOR_PIN);

  if (currentSensorState && !lastSensorState && millis() - lastTapTime > DEBOUNCE_TIME) {
    lastTapTime = millis();

    if (!inRequestMode) tapCount++;
    else requestTapCount++;

    instantTapFeedback();
  }

  lastSensorState = currentSensorState;

  if (!inRequestMode && tapCount > 0 && millis() - lastTapTime > TAP_WINDOW) {

    if (tapCount == 2) enterRequestMode();
    else if (tapCount == 3) triggerEmergencyAlert();
    else if (tapCount == 4) triggerCallAlert();

    tapCount = 0;
  }

  if (inRequestMode && millis() - requestModeStart > REQUEST_WINDOW) {
    handleRequestSelection(requestTapCount);
    inRequestMode = false;
    requestTapCount = 0;
  }

  delay(10);
}