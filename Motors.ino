

const int AI_1 = 2;
const int AI_2 = 3;
const int STBY = 4;
const int PWM= 5; //Goes into PWM

// const int BI_1=8;
// const int BI_2=7;
// const int PWM_B=6;

void configureMotors(void) {
  pinMode(STBY, OUTPUT);
  pinMode(PWM,OUTPUT);
  pinMode(AI_1, OUTPUT);
  pinMode(AI_2, OUTPUT);

  digitalWrite(STBY,HIGH);
  pinMode(PWM, HIGH);
  // digitalWrite(AI_1,HIGH);
  // digitalWrite(AI_2,LOW);
  // digitalWrite(BI_1,HIGH);
  // digitalWrite(BI_2,LOW);
}

void driveMotors(int leftSpeed, int rightSpeed) {
  analogWrite(AI_1, leftSpeed);
  analogWrite(AI_2, rightSpeed);
}

void coastMotors(void) {
  analogWrite(AI_1, 0);
  analogWrite(AI_2, 0);
}

// void breakMotors(void) {}

// void pivotDegrees(int degrees) {}