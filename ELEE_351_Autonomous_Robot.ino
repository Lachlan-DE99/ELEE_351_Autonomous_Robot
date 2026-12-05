#include <elapsedMillis.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_TSL2561_U.h>
#include "shared.h"

// Adafruit_TSL2561_Unified tsl = Adafruit_TSL2561_Unified(TSL2561_ADDR_FLOAT, 12345);

// These variables are for the ultrasonic sensor

// int light = 0;
// int distance = 0;

// Motor variables
// const int PWM_A = 2; //Goes into A1
// const int STBY = 5;
// const int AI_1= 4; //PWM on board

// const int AI_2=3;

// const int BI_1=8;
// const int BI_2=7;
// const int PWM_B=6;

// Timing variables
unsigned long int currentTimeMillis = 0;
unsigned long int elapsedTimeMillis = 0;
unsigned long int intervalMillis = 500;

const int BUZZER_PIN = 25;

enum State {
  ERROR,
  DRIVING_STRAIGHT,
  TURNING,
  STOPPING
};

State currentState = DRIVING_STRAIGHT;

void setup() {
  // put your setup code here, to run once:
  configureMotors();
  configurePinger();
  configureLuxSensor();
  updateDistance();
  updateLight();
}

void loop() {
  // put your main code here, to run repeatedly:

  driveMotors(255, 0, 255, 0);
  // delayMicroseconds(2000000);
  
  // driveMotors(0, 1, 0,1);
  // delayMicroseconds(2000000);

  // currentTimeMillis = millis();

  // if (currentTimeMillis - elapsedTimeMillis >= intervalMillis) {
  //   updateDistance();
  //   updateLight();
  // }

  // switch (currentState) {
  //   case ERROR:
  //     Serial.println("ERROR!");
  //     break;

  //   case DRIVING_STRAIGHT:
  //     Serial.println("DRIVING_STRAIGHT");
  //     driveMotors(20, 20);
  //     if (light < 300) currentState = STOPPING;
  //     else if (distance < 8.0) currentState = TURNING;
  //     break;

  //   case TURNING:
  //     if (distance > 10.0) {
  //       currentState = DRIVING_STRAIGHT;
  //       break;
  //     }
  //     Serial.println("TURNING");
  //     driveMotors(0, 20);
  //     delay(1000);
  //     break;

  //   case STOPPING:
  //     coastMotors();
  //     Serial.println("STOPPED");
  //     break;
  // }

  // elapsedTimeMillis = currentTimeMillis;

}
