// Motor pins for L298N 
// LEFT MOTOR
const int leftPWM = 10;  // ENA  -> D10  (PWM)
const int leftIn1 = 9;   // IN1  -> D9
const int leftIn2 = 8;   // IN2  -> D8

// RIGHT MOTOR
const int rightPWM = 5;  // ENB  -> D5  (PWM)
const int rightIn1 = 7;  // IN3  -> D7
const int rightIn2 = 6;  // IN4  -> D6
void setup() {
  pinMode(leftPWM, OUTPUT);
  pinMode(leftIn1, OUTPUT);
  pinMode(leftIn2, OUTPUT);

  pinMode(rightPWM, OUTPUT);
  pinMode(rightIn1, OUTPUT);
  pinMode(rightIn2, OUTPUT);

  Serial.begin(9600);
  Serial.println("Motor Test Start");
}

void loop() {
  // Forward
  Serial.println("Forward");
  digitalWrite(leftIn1, HIGH);
  digitalWrite(leftIn2, LOW);
  digitalWrite(rightIn1, HIGH);
  digitalWrite(rightIn2, LOW);
  analogWrite(leftPWM, 250);
  analogWrite(rightPWM, 250);
  delay(2000);

  // Backward
  Serial.println("Backward");
  digitalWrite(leftIn1, LOW);
  digitalWrite(leftIn2, HIGH);
  digitalWrite(rightIn1, LOW);
  digitalWrite(rightIn2, HIGH);
  analogWrite(leftPWM, 200);
  analogWrite(rightPWM, 200);
  delay(2000);

  // Stop
  Serial.println("Stop");
  analogWrite(leftPWM, 0);
  analogWrite(rightPWM, 0);
  digitalWrite(leftIn1, LOW);
  digitalWrite(leftIn2, LOW);
  digitalWrite(rightIn1, LOW);
  digitalWrite(rightIn2, LOW);
  delay(2000);
}
