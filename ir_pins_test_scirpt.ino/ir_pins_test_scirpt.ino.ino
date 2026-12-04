// IR Array Test: Reads A0 to A7 and prints values
// Wiring from schematic:
//  Pin1 = +5V
//  Pin2 = GND
//  Pin3 = A0
//  Pin4 = A1
//  Pin5 = A2
//  Pin6 = A3
//  Pin7 = A4
//  Pin8 = A5
//  Pin9 = A6
//  Pin10 = A7

int irPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

void setup() {
  Serial.begin(9600);
  Serial.println("IR Sensor Array Test Started...");
}

void loop() {
  Serial.print("A0=");
  Serial.print(analogRead(A0));

  Serial.print(" | A1=");
  Serial.print(analogRead(A1));

  Serial.print(" | A2=");
  Serial.print(analogRead(A2));

  Serial.print(" | A3=");
  Serial.print(analogRead(A3));

  Serial.print(" | A4=");
  Serial.print(analogRead(A4));

  Serial.print(" | A5=");
  Serial.print(analogRead(A5));

  Serial.print(" | A6=");
  Serial.print(analogRead(A6));

  Serial.print(" | A7=");
  Serial.println(analogRead(A7));

  delay(150);
}
