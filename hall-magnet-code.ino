#include "USB.h"
#include "USBHIDMouse.h"
USBHIDMouse Mouse;

const int HALL = A0;
const int PRESS_AT = 150;
const int RELEASE_AT = 100;
int rest;
bool down = false;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

  Mouse.begin();
  USB.begin();
  delay(2000);

  // calibration - basically just getting the ao50 readings from the sensor
  
  long sum = 0;
  for (int i = 0; i < 50; i++) { sum += analogRead(HALL); delay(5); }
  // this is the baseline value (no magnet close by)
  rest = sum / 50;
}

void loop() {
  int travel = abs(analogRead(HALL) - rest);

  

  if (!down && travel > PRESS_AT) {
    Mouse.press(MOUSE_LEFT);  
    down = true;
  } else if (down && travel < RELEASE_AT) {
    Mouse.release(MOUSE_LEFT); 
    down = false;
  }

  static unsigned long last = 0;
  if (millis() - last > 50) { 
    last = millis(); 
    Serial.println(travel); 
  }
  delay(1);
}