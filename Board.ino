#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pins
const int trigPin = 4;
const int echoPin = 2;
const int laserPin = 7;
const int buttonPin = 9;

// Variables
long duration;
int distance;
int savedDistance = 0;

bool measuring = false;
bool lastButtonState = HIGH;

void setup() {
  pinMode(laserPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;);
  }

  display.setTextColor(SSD1306_WHITE);
}

void loop() {

  bool buttonState = digitalRead(buttonPin);

  // Detect press
  if (lastButtonState == HIGH && buttonState == LOW) {
    measuring = true;
  }

  // Detect release
  if (lastButtonState == LOW && buttonState == HIGH) {
    measuring = false;
    savedDistance = distance;
  }

  lastButtonState = buttonState;

  display.clearDisplay();

  if (measuring) {

    digitalWrite(laserPin, HIGH);

    // Measure distance
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH);
    distance = duration * 0.034 / 2;

    // ---- CENTERED LIVE DISTANCE ----
    display.setTextSize(1);
    String title = "Measuring...";
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(title, 0, 0, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - w) / 2, 5);
    display.print(title);

    display.setTextSize(2);
    String distText = String(distance) + " cm";
    display.getTextBounds(distText, 0, 0, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - w) / 2, 25);
    display.print(distText);

  } 
else {

  digitalWrite(laserPin, LOW);

  int16_t x1, y1;
  uint16_t w, h;

  display.setTextSize(1);

  // ---- LINE 1 ----
  String line1 = "Press button";
  display.getTextBounds(line1, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 10);
  display.print(line1);

  // ---- LINE 2 ----
  String line2 = "to measure";
  display.getTextBounds(line2, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 22);
  display.print(line2);

  // ---- SAVED DISTANCE ----
  if (savedDistance > 0) {
    display.setTextSize(2);
    String savedText = String(savedDistance) + " cm";
    display.getTextBounds(savedText, 0, 0, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - w) / 2, 40);
    display.print(savedText);
  }
}

  display.display();
  delay(50);
}
