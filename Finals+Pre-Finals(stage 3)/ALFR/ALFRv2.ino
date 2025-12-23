// Line follower with 8 analog IR sensors + ultrasonic obstacle stop
// Motors: L298N (or similar). Adjust pins & Kp to tune behavior.

const int irPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7}; // S0..S7 (left->right)
const int numSensors = 8;

// Ultrasonic HC-SR04 pins
const int trigPin = 9;
const int echoPin = 8;
const long obstacleDistanceCM = 15; // stop when object closer than this (cm)

// Motor pins (example for L298N)
// Left motor
const int leftPWM = 3;   // ENA (PWM)
const int leftIn1 = 4;   // IN1
const int leftIn2 = 5;   // IN2
// Right motor
const int rightPWM = 10; // ENB (PWM)
const int rightIn1 = 6;  // IN3
const int rightIn2 = 7;  // IN4

// Steering control
float Kp = 18.0; // proportional gain (tune this)
int baseSpeed = 150; // base PWM speed (0-255)
int maxSpeed = 240;

int weights[8] = {-35, -20, -10, -5, 5, 10, 20, 35}; 
// Larger magnitude for outer sensors so corners get stronger correction.
// You can adjust to suit your robot & track.

void setup() {
  Serial.begin(115200);
  // IR pins (analog, no pinMode needed)

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(leftPWM, OUTPUT);
  pinMode(leftIn1, OUTPUT);
  pinMode(leftIn2, OUTPUT);

  pinMode(rightPWM, OUTPUT);
  pinMode(rightIn1, OUTPUT);
  pinMode(rightIn2, OUTPUT);

  // stop motors initially
  stopMotors();
  delay(200);
}

void loop() {
  // 1) check obstacle
  long d = readUltrasonicCM();
  if (d > 0 && d <= obstacleDistanceCM) {
    // obstacle detected -> stop
    stopMotors();
    Serial.print("Obstacle detected at cm: "); Serial.println(d);
    while (true) {
      // remain stopped until reset - or you can change to wait until obstacle clears:
      delay(200);
      long dd = readUltrasonicCM();
      if (dd > obstacleDistanceCM + 5) { // obstacle cleared
        break;
      }
    }
    delay(200);
  }

  // 2) read sensors
  int vals[8];
  long sumWeighted = 0;
  long sum = 0;
  for (int i = 0; i < numSensors; i++) {
    vals[i] = analogRead(irPins[i]); // 0..1023, darker = lower or higher depending on sensor
    // If your sensor returns higher for white and lower for black, you may invert below.
    // We assume darker (black) gives lower reading; we'll convert to "line detection" value.
    int v = map(vals[i], 0, 1023, 1000, 0); // invert so black->1000, white->0
    if (v < 0) v = 0;
    if (v > 1000) v = 1000;
    sumWeighted += (long)weights[i] * v;
    sum += v;
  }

  if (sum == 0) {
    // Lost line: stop or search
    Serial.println("Line lost - stopping briefly");
    stopMotors();
    // simple search routine: rotate a bit to find line
    rotateSearch();
    delay(50);
    return;
  }

  float pos = (float)sumWeighted / (float)sum; // negative = left side, positive = right
  // pos roughly in range -35..+35 depending on weights and readings
  float error = pos; // desired position is 0
  float correction = Kp * error; // proportional only

  int leftSpeed = baseSpeed - (int)correction;
  int rightSpeed = baseSpeed + (int)correction;

  // constrain
  leftSpeed = constrain(leftSpeed, 0, maxSpeed);
  rightSpeed = constrain(rightSpeed, 0, maxSpeed);

  // set motors forward with computed speeds
  setMotorForward(leftSpeed, rightSpeed);

  // debugging
  Serial.print("Dist: "); Serial.print(d);
  Serial.print("  Sum: "); Serial.print(sum);
  Serial.print("  Pos: "); Serial.print(pos);
  Serial.print("  L: "); Serial.print(leftSpeed);
  Serial.print("  R: "); Serial.println(rightSpeed);

  delay(10); // loop speed
}

// ---------- Motor helper functions ----------
void setMotorForward(int leftSpd, int rightSpd) {
  // Left forward
  digitalWrite(leftIn1, HIGH);
  digitalWrite(leftIn2, LOW);
  analogWrite(leftPWM, leftSpd);

  // Right forward
  digitalWrite(rightIn1, HIGH);
  digitalWrite(rightIn2, LOW);
  analogWrite(rightPWM, rightSpd);
}

void stopMotors() {
  analogWrite(leftPWM, 0);
  analogWrite(rightPWM, 0);
  digitalWrite(leftIn1, LOW);
  digitalWrite(leftIn2, LOW);
  digitalWrite(rightIn1, LOW);
  digitalWrite(rightIn2, LOW);
}

void rotateSearch() {
  // rotate in place to find line: left backward, right forward (adjust as needed)
  digitalWrite(leftIn1, LOW);
  digitalWrite(leftIn2, HIGH);
  analogWrite(leftPWM, 120);
  digitalWrite(rightIn1, HIGH);
  digitalWrite(rightIn2, LOW);
  analogWrite(rightPWM, 120);
  delay(200); // quick nudge
  stopMotors();
}

// ---------- Ultrasonic ----------
long readUltrasonicCM() {
  // returns distance in cm, or -1 if reading invalid
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000); // timeout 30 ms
  if (duration == 0) return -1;
  long distance = duration / 58; // approx cm
  return distance;
}