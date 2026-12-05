#include <elapsedMillis.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_TSL2561_U.h>
#include "shared.h"

// Timing variables
const unsigned long startTimeMillis = 0;
const unsigned long buzzingStartTime = 0;
const unsigned long currentTimeMillis = 0;
const unsigned long sensorTimeMillis = 0;
const unsigned long sensorIntervalMillis = 200;
const unsigned long buzzingTimeMillis = 10*1000; // 10 seconds
const unsigned long timeBeforePanicMillis = 2*60*1000; // 2 minutes

enum State {
  ERROR,
  DRIVING_STRAIGHT,
  TURNING,
  STOPPING,
  BUZZING,
  PANIC
};

State currentState = DRIVING_STRAIGHT;

void setup() {
  // put your setup code here, to run once:
  configureMotors();
  configurePinger();
  configureLuxSensor();
  configureBuzzer();

  updateDistance();
  updateLight();

  startTimeMillis = millis();
}

void loop() {
  // put your main code here, to run repeatedly:

  // driveMotors(255, 0, 255, 0);
  // delayMicroseconds(2000000);
  
  // driveMotors(0, 1, 0,1);
  // delayMicroseconds(2000000);

  currentTimeMillis = millis();

  if (currentTimeMillis - sensorTimeMillis >= sensorIntervalMillis) {
    sensorTimeMillis = currentTimeMillis;
    updateDistance();
    updateLight();
  }

  if (currentTimeMillis - startTimeMillis >= timeBeforePanicMillis) {
    currentState = PANIC;
  }

  switch (currentState) {
    case ERROR:
      Serial.println("ERROR!");
      break;

    case DRIVING_STRAIGHT:
      Serial.println("DRIVING_STRAIGHT");
      driveMotors(20, 1, 20, 1);
      if (light < 300) {
        currentState = BUZZING;
        buzzingStartTime = millis();
      }
      else if (distance < 8.0) currentState = TURNING;
      break;

    case TURNING:
      if (distance > 10.0) {
        currentState = DRIVING_STRAIGHT;
        break;
      }
      Serial.println("TURNING");
      pivotDegrees(90);
      break;

    case STOPPING:
      coastMotors();
      Serial.println("STOPPED");
      break;
  
    case BUZZING:
      buzzerOn();
      if (currentTimeMillis - buzzingStartTime >= buzzingTimeMillis) {
        buzzerOff();
        currentState = DRIVING_STRAIGHT;
      }
      timeBeforePanicMillis += currentTimeMillis;
      break;

    case PANIC:
      buzzerOn();
      driveMotors(255, 1, 255, 0);
      break;
    }
}
