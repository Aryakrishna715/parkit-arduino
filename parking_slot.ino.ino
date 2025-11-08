#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 rtc;

const char* slotId = "A1";
const int sensorPin = 2; // change to your sensor pin

void setup() {
  Serial.begin(9600);
  pinMode(sensorPin, INPUT);
  while (!Serial);

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  Serial.println("Arduino ready");
}

void loop() {
  bool vehicleDetected = digitalRead(sensorPin);
  static bool lastState = false;

  if (vehicleDetected && !lastState) {
    lastState = true;
    DateTime now = rtc.now(); // Take RTC time now
    char buffer[30];
    sprintf(buffer, "%04d-%02d-%02dT%02d:%02d:%02dZ",
            now.year(), now.month(), now.day(),
            now.hour(), now.minute(), now.second());

    Serial.print("{\"slot_id\":\"");
    Serial.print(slotId);
    Serial.print("\",\"status\":\"occupied\",\"entry_time\":\"");
    Serial.print(buffer);
    Serial.println("\"}");
  }

  if (!vehicleDetected && lastState) {
    lastState = false;
    Serial.print("{\"slot_id\":\"");
    Serial.print(slotId);
    Serial.println("\",\"status\":\"empty\"}");
  }

  delay(500);
}
