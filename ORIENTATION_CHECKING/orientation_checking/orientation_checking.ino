#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  mpu.initialize();
  if (mpu.testConnection()) {
    Serial.println("MPU6050 connected");
  } else {
    Serial.println("MPU6050 connection failed");
  }
}

void loop() {
  int16_t ax, ay, az;

  mpu.getAcceleration(&ax, &ay, &az);

  if (ax > 10000) {
  Serial.println("Tilt Right");
}
else if (ax < -10000) {
  Serial.println("Tilt Left");
}
else if (ay > 10000) {
  Serial.println("Tilt Forward");
}
else if (ay < -10000) {
  Serial.println("Tilt Backward");
}
else if (az < 0) {
  Serial.println("Upside Down");
}
else {
  Serial.println("Flat");
}

  delay(500);
}
