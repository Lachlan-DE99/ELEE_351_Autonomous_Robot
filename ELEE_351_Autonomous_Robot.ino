#include <elapsedMillis.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_TSL2561_U.h>
#include "shared.h"

// Timing variables
unsigned long int currentTimeMillis = 0;
unsigned long int elapsedTimeMillis = 0;
unsigned long int intervalMillis = 500;
unsigned long int timeBeforePanicMillis = 15*60*1000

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
}

void loop() {
  // put your main code here, to run repeatedly:

  // driveMotors(255, 0, 255, 0);
  // delayMicroseconds(2000000);
  
  // driveMotors(0, 1, 0,1);
  // delayMicroseconds(2000000);

  currentTimeMillis = millis();

  if (currentTimeMillis - elapsedTimeMillis >= intervalMillis) {
    updateDistance();
    updateLight();
  }

  switch (currentState) {
    case ERROR:
      Serial.println("ERROR!");
      break;

    case DRIVING_STRAIGHT:
      Serial.println("DRIVING_STRAIGHT");
      driveMotors(20, 20);
      if (light < 300) currentState = STOPPING;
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
  }
    case BUZZING:
      break;

    case PANIC:
      break;

  elapsedTimeMillis = currentTimeMillis;

}
