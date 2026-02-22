#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <Preferences.h>
const char* ssid = "Neha's iqoo neo9pro";
const char* password = "ashishashu";
const char* serverUrl = "http://10.12.8.127:5000/api/send_text";
const int buttonPin1 = 26;
const int buttonPin2 = 27;
const int buttonPin3 = 33;
const int buttonPin4 = 14;
#define BUTTON_PIN_MAIN 32
#define BUZZER_PIN 25
Preferences preferences;
WebServer server(80);
bool configMode = false;
String patient_id = "";
int lastButtonState[5];
int stableButtonState[5];
unsigned long lastDebounceTime[5];
unsigned long pressStartTime[5];
const unsigned long debounceDelay = 50;
bool emergencyActive = false;
void handleRoot() {
  String html = "<html><body style='text-align:center;font-family:Arial;margin-top:50px;'>";
  html += "<h2>MediVoice Bed Setup</h2>";
  html += "<form action='/save'>";
  html += "<input name='bed' placeholder='Enter Bed Number' style='padding:10px;font-size:18px;'><br><br>";
  html += "<input type='submit' value='Save' style='padding:10px 20px;'>";
  html += "</form></body></html>";
  server.send(200, "text/html", html);
}
void handleSave() {
  if (server.hasArg("bed")) {
    String bed = server.arg("bed");
    preferences.putString("bed", bed);
    server.send(200, "text/html", "<h3>Bed Saved! Restarting...</h3>");
    delay(2000);
    preferences.end();
    ESP.restart();
  }
}
void setup() {
  Serial.begin(115200);
  delay(100);
  pinMode(buttonPin1, INPUT_PULLUP);
  pinMode(buttonPin2, INPUT_PULLUP);
  pinMode(buttonPin3, INPUT_PULLUP);
  pinMode(buttonPin4, INPUT_PULLUP);
  pinMode(BUTTON_PIN_MAIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  lastButtonState[0] = digitalRead(buttonPin1);
  lastButtonState[1] = digitalRead(buttonPin2);
  lastButtonState[2] = digitalRead(buttonPin3);
  lastButtonState[3] = digitalRead(buttonPin4);
  lastButtonState[4] = digitalRead(BUTTON_PIN_MAIN);
  for (int i=0;i<5;i++) stableButtonState[i] = lastButtonState[i];
  preferences.begin("medivoice", false);
  patient_id = preferences.getString("bed", "");
  if (patient_id == "") {
    configMode = true;
    WiFi.softAP("MediVoice_Config", "12345678");
    Serial.println("Connect to WiFi: MediVoice_Config");
    Serial.println("Open browser: 192.168.4.1");
    server.on("/", handleRoot);
    server.on("/save", handleSave);
    server.begin();
    return;
  }
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 60) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n WiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.println("Bed ID: " + patient_id);
    toneBuzzer(100,2);
  } else {
    Serial.println("\n WiFi failed to connect");
  }
}
void loop() {
  if (configMode) {
    server.handleClient();
    return;
  }
  checkButton(buttonPin1,0,"Pain");
  checkButton(buttonPin2,1,"Water");
  checkButton(buttonPin3,2,"Breathing issue");
  checkButton(buttonPin4,3,"Toilet");
  checkButton(BUTTON_PIN_MAIN,4,"Emergency");
  digitalWrite(BUZZER_PIN, emergencyActive ? HIGH : LOW);
  if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  delay(10);
}
void toneBuzzer(int duration, int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(duration);
    digitalWrite(BUZZER_PIN, LOW);
    delay(duration);
  }
}
void checkButton(int pin, int index, String message) {
  int reading = digitalRead(pin);
  if (reading != lastButtonState[index]) {
    lastDebounceTime[index] = millis();
    lastButtonState[index] = reading;
  }
  if ((millis() - lastDebounceTime[index]) > debounceDelay) {
    if (reading != stableButtonState[index]) {
      stableButtonState[index] = reading;
      if (stableButtonState[index] == LOW) {
        Serial.println("Button pressed: " + message);
        toneBuzzer(100, 1);
        

if (message == "Emergency") {
    if (!emergencyActive) {
        emergencyActive = true;
        message = "EmergencyStart";
    } else {
        emergencyActive = false;
        message = "EmergencyStop"; 
    }
}
if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");
    String payload = "{\"text\":\"" + message + "\",\"patient_id\":\"" + patient_id + "\"}";
    int httpResponseCode = http.POST(payload);
    Serial.println(httpResponseCode > 0 ? " Sent: " + payload : " Error: " + String(httpResponseCode));
    http.end();
}

      }
    }
  }
}
