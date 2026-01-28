#define PULSE_PIN 34

void setup() {
  Serial.begin(115200);
}

void loop() {
  int pulseValue = analogRead(PULSE_PIN);
  Serial.println(pulseValue);
  delay(100);
}
