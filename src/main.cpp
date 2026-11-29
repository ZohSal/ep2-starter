// Axis & threshold: Z-axis > 5.0 m/s^2 enables the LED
// Readings in three poses: Up = 9.65 m/s^2, Sideways = 0.25 m/s^2, Down = -9.75 m/s^2
// Testing surprise: Moving or shaking the board quickly caused brief spikes that flashed the LED even while held sideways.

#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Wire.h>

#define POT_PIN 4
#define LED_PIN 40

Adafruit_MPU6050 mpu;
const float Z_THRESHOLD = 5.0;

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0);

  Wire.begin(8, 9);
  if (!mpu.begin()) {
    Serial.println("MPU-6050 not found");
    while (true) delay(1000);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
}

void loop() {
  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);

  int raw = analogRead(POT_PIN);
  int duty = raw / 16;
  if (duty > 255) duty = 255;

  if (a.acceleration.z > Z_THRESHOLD) {
    analogWrite(LED_PIN, duty);
  } else {
    analogWrite(LED_PIN, 0);
  }

  Serial.printf("z=%.2f raw=%d duty=%d\n", a.acceleration.z, raw, duty);
  delay(20);
}