const int PWM_A = 2; //Goes into A1
const int STBY = 5;
const int AI_1= 4; //PWM on board

const int AI_2=3;

const int BI_1=8;
const int BI_2=7;
const int PWM_B=6;

void configureMotors(void) {
  pinMode(PWM_A, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(AI_1, OUTPUT);
  pinMode(AI_2, OUTPUT);

  digitalWrite(STBY,HIGH);
  digitalWrite(AI_1,HIGH);
  digitalWrite(AI_2,LOW);
  digitalWrite(BI_1,HIGH);
  digitalWrite(BI_2,LOW);
}

void driveMotors(int leftSpeed, int rightSpeed) {
  analogWrite(PWM_A, leftSpeed);
  analogWrite(PWM_B, rightSpeed);
}

void coastMotors(void) {
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
}

// void breakMotors(void) {}

// void pivotDegrees(int degrees) {}