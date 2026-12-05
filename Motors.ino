// Left motor is A, right motor is B

const int PWM_A = 2;
const int PWM_B = 8;

const int STBY = 5;

const int AI_1 = 4; //actual PWM
const int AI_2 = 3; 
const int BI_1 = 6; 
const int BI_2 = 7;

void configureMotors(void) {
  pinMode(PWM_A, OUTPUT);
  pinMode(PWM_B, OUTPUT);

  pinMode(STBY, OUTPUT);

  pinMode(AI_1, OUTPUT);
  pinMode(AI_2, OUTPUT);

  pinMode(BI_1, OUTPUT);
  pinMode(BI_2, OUTPUT);

  digitalWrite(STBY,LOW);
  digitalWrite(PWM_B,HIGH);
  digitalWrite(PWM_A,HIGH);

}

void driveMotors(int leftSpeed, int leftDirection, int rightSpeed, int rightDirection) {
  
  // Test direction 1
  // analogWrite(STBY,leftSpeed);

  digitalWrite(STBY,HIGH);
  if (leftDirection == 0) {
    digitalWrite(AI_2,LOW);
    // analogWrite(AI_1, leftSpeed);
    digitalWrite(AI_1,HIGH);
  } else {
    digitalWrite(AI_1,LOW);
    // analogWrite(AI_2, leftSpeed);
    digitalWrite(AI_2,HIGH);
  }

  if (rightDirection == 0) {
    digitalWrite(BI_1,LOW);
    analogWrite(BI_2, rightSpeed);
  } else {
    digitalWrite(BI_2,LOW);
    analogWrite(BI_1, rightSpeed);
  }

}

void coastMotors(void) {
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
}

// void brakeMotors(void) {}

// void pivotDegrees(int degrees) {}