#define PULSE_PIN 34

unsigned long lastBeat = 0;
int threshold = 2000;   // adjust after seeing raw values
bool beatDetected = false;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int signal = analogRead(PULSE_PIN);

  if (signal > threshold && !beatDetected) {
    beatDetected = true;
    unsigned long now = millis();
    unsigned long diff = now - lastBeat;
    lastBeat = now;

    if (diff > 0) {
      int bpm = 60000 / diff;
      Serial.print("BPM: ");
      Serial.println(bpm);
    }
  }

  if (signal < threshold) {
    beatDetected = false;
  }

  delay(10);
}
