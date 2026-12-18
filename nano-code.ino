void setup() {
    
}

void loop() {
    
}

#include "USB.h"
#include "USBHIDMouse.h"
USBHIDMouse Mouse;

const bool USE_POT = false;   //potentiometer
const int  PRESS_AT_FIXED = 400;
const int  h = 50;   
const int MOTOR = D5;
const int BUZZ_MS = 30;
unsigned long buzzUntil = 0;

struct Button {
  int pin;
  uint8_t mouseButton;
  int rest;
  bool down;
};

Button buttons[2] = {
  {A0, MOUSE_LEFT,  0, false},
  {A1, MOUSE_RIGHT, 0, false},
};

int calibrate(int pin) {
  long sum = 0;
  for (int i = 0; i < 50; i++) { sum += analogRead(pin); delay(5); }
  return sum / 50;
}

void buzz() {
  digitalWrite(MOTOR, HIGH);
  buzzUntil = millis() + BUZZ_MS;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(MOTOR, OUTPUT);
  digitalWrite(MOTOR, LOW);
  Serial.begin(115200);
  Mouse.begin();
  USB.begin();
  delay(1500);
  for (auto &b : buttons) b.rest = calibrate(b.pin);
}

void loop() {
  int pressAt = USE_POT ? map(analogRead(A2), 0, 4095, 40, 600) : PRESS_AT_FIXED;
  int releaseAt = max(10, pressAt - h);

  int travel[2];
  bool anyDown = false;

  for (int i = 0; i < 2; i++) {
    Button &b = buttons[i];
    int raw = analogRead(b.pin);
    
    bool sensorOk = raw > 300 && raw < 3800;
    travel[i] = sensorOk ? abs(raw - b.rest) : 0;

    if (!b.down && travel[i] > pressAt) {
      Mouse.press(b.mouseButton);
      b.down = true;
      buzz();
    } else if (b.down && travel[i] < releaseAt) {
      Mouse.release(b.mouseButton);
      b.down = false;
    }
    if (b.down) anyDown = true;
  }

  if (millis() > buzzUntil) digitalWrite(MOTOR, LOW);
  digitalWrite(LED_BUILTIN, anyDown);

  static unsigned long last = 0;
  if (millis() - last > 50) {
    last = millis();
    Serial.print("L "); Serial.print(travel[0]);
    Serial.print("  R "); Serial.print(travel[1]);
    Serial.print("  pressAt "); Serial.println(pressAt);
  }
  delay(1);
}