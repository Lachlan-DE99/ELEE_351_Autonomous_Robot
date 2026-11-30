#include "shared.h"

const int trigPin = 52;
const int echoPin = 50;

float distance = 0;

void configurePinger(void) {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void updateDistance(void) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  float duration = pulseIn(echoPin, HIGH);
  distance = (duration*.0343)/2;

}