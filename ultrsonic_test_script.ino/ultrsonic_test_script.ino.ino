// Ultrasonic Sensor Test for Arduino UNO
// Connections:
//   Trig  -> D3
//   Echo  -> D4
//   VCC   -> 5V
//   GND   -> GND

const int trigPin = 3;
const int echoPin = 4;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("Ultrasonic Sensor Test Started...");
}

void loop() {
  long duration, distance;

  // Send 10µs pulse on Trig
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echo time
  duration = pulseIn(echoPin, HIGH, 30000);  // timeout 30ms

  if (duration == 0) {
    Serial.println("No echo (check wiring or out of range)");
  } else {
    distance = duration / 58;  // convert to cm
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(200);
}
