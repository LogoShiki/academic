#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const char* ssid = "iPhone(2)";
const char* password = "11111111";

String serverURL = "http://172.20.10.4:5000/update";  

String seatID = "S01";

int startButton = 23;
int stopButton  = 18;
int breakButton = 19;

int ledStudy  = 2;
int ledBreak  = 4;
int ledStop   = 5;

bool running = false;
bool onBreak = false;
unsigned long startTime = 0;
unsigned long breakEndTime = 0;

void setup() {
  Serial.begin(115200);

  pinMode(startButton, INPUT_PULLUP);
  pinMode(stopButton, INPUT_PULLUP);
  pinMode(breakButton, INPUT_PULLUP);

  pinMode(ledStudy, OUTPUT);
  pinMode(ledBreak, OUTPUT);
  pinMode(ledStop, OUTPUT);

  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 50) {
    delay(200);
    Serial.print(".");
    timeout++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected!");
    Serial.println(WiFi.localIP());
    displayMessage("Ready!");
  } else {
    Serial.println("\nWiFi FAILED!");
    displayMessage("WiFi Fail!");
  }
}

void loop() {
  static bool lastStart = HIGH;
  static bool lastStop  = HIGH;
  static bool lastBreak = HIGH;

  bool startNow = digitalRead(startButton);
  bool stopNow  = digitalRead(stopButton);
  bool breakNow = digitalRead(breakButton);

  if (lastStart == HIGH && startNow == LOW) {
    delay(150);
    running = true;
    onBreak = false;
    startTime = millis();
    sendStateToServer();
  }
  lastStart = startNow;

  if (lastStop == HIGH && stopNow == LOW) {
    delay(150);
    running = false;
    onBreak = false;
    sendStateToServer();
  }
  lastStop = stopNow;

  if (lastBreak == HIGH && breakNow == LOW && running) {
    delay(150);
    onBreak = true;
    breakEndTime = millis() + 15UL * 60UL * 1000UL;
    sendStateToServer();
  }
  lastBreak = breakNow;

  if (onBreak && millis() > breakEndTime) {
    onBreak = false;
    sendStateToServer();
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 0);

  if (running) {
    unsigned long elapsed = (millis() - startTime) / 1000;
    display.printf("%02d:%02d:%02d", elapsed/3600, (elapsed%3600)/60, elapsed%60);

    if (onBreak) {
      unsigned long remain = (breakEndTime - millis()) / 1000;
      display.setTextSize(1);
      display.setCursor(0, 40);
      display.printf("Break %02d:%02d", remain/60, remain%60);
    }
  } else {
    display.print("Stopped");
  }

  display.display();
  delay(200);
  if (running == false) {
  digitalWrite(ledStudy, LOW);
  digitalWrite(ledBreak, LOW);
  digitalWrite(ledStop, HIGH);   // stop = 红灯亮
}
else if (running == true && onBreak == false) {
  digitalWrite(ledStudy, HIGH);  // study = 绿灯亮
  digitalWrite(ledBreak, LOW);
  digitalWrite(ledStop, LOW);
}
else if (running == true && onBreak == true) {
  digitalWrite(ledStudy, LOW);
  digitalWrite(ledBreak, HIGH);  // break = 黄灯亮
  digitalWrite(ledStop, LOW);
}
}

void displayMessage(String msg) {
  display.clearDisplay();
  display.setCursor(0, 20);
  display.setTextSize(2);
  display.print(msg);
  display.display();
}

void sendStateToServer() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("No WiFi! Cannot send.");
    return;
  }

  HTTPClient http;
  http.begin(serverURL);
  http.addHeader("Content-Type", "application/json");

  String json = "{\"seat_id\":\"" + seatID +
                "\",\"occupied\":" + (running ? "1" : "0") +
                ",\"on_break\":" + (onBreak ? "1" : "0") + "}";

  int code = http.POST(json);
  Serial.print("POST = ");
  Serial.println(code);

  http.end();
}
