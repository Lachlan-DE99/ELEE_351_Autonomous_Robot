const int BUZZER_PIN = 25;
bool buzzerState = LOW;

void configureBuzzer(void) {
    pinMode(BUZZER_PIN, OUTPUT);
}

void buzzerOn(void) {
    digitalWrite(BUZZER_PIN, HIGH);
}

void buzzerOff(void) {
    digitalWrite(BUZZER_PIN, LOW);
}

void toggleBuzzer(void) {
  digitalWrite(BUZZER_PIN, !digitalRead(BUZZER_PIN)); // Flips HIGH to LOW or LOW to HIGH
}