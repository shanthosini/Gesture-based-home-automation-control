#include <Wire.h>
#include <SparkFun_APDS9960.h>

SparkFun_APDS9960 apds = SparkFun_APDS9960();
int LED_PIN = 9;   // LED connected to digital pin 9
int gesture = -1;

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  // Initialize APDS-9960 sensor
  if (apds.init()) {
    Serial.println("APDS-9960 initialization complete");
  } else {
    Serial.println("APDS-9960 initialization failed");
  }

  // Enable gesture sensing
  if (apds.enableGestureSensor(true)) {
    Serial.println("Gesture sensor is running");
  }
}

void loop() {
  if (apds.isGestureAvailable()) {
    gesture = apds.readGesture();

    switch (gesture) {
      case DIR_UP:
        Serial.println("UP gesture detected");
        analogWrite(LED_PIN, 255); // Full brightness
        break;

      case DIR_DOWN:
        Serial.println("DOWN gesture detected");
        analogWrite(LED_PIN, 50); // Dim LED
        break;

      case DIR_LEFT:
        Serial.println("LEFT gesture detected");
        digitalWrite(LED_PIN, LOW); // Turn OFF LED
        break;

      case DIR_RIGHT:
        Serial.println("RIGHT gesture detected");
        digitalWrite(LED_PIN, HIGH); // Turn ON LED
        break;

      default:
        Serial.println("No gesture detected");
        break;
    }
  }
}
