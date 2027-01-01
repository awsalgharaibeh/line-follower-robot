// PID line follower: ESP32, 5-channel TCRT5000 (analog), dual H-bridge.
// Reference version written afterwards: NOT the competition code, and not yet
// tested on hardware. Check the pins and tune the constants for your robot.
#include <Arduino.h>

const int SENSOR_PINS[5] = {36, 39, 34, 35, 32};  // left to right (ADC1 pins)
const int ENA = 25, IN1 = 26, IN2 = 27;           // left motor
const int ENB = 14, IN3 = 16, IN4 = 17;           // right motor

const bool LINE_READS_HIGH = true;  // false if the line gives lower readings
const float KP = 0.06f, KI = 0.0f, KD = 0.6f;
const int BASE_SPEED = 160, MAX_SPEED = 255;

int minVal[5], maxVal[5];
float lastError = 0, integral = 0;

#if ESP_ARDUINO_VERSION_MAJOR >= 3
void pwmSetup(int pin, int) { ledcAttach(pin, 5000, 8); }
void pwmWrite(int pin, int, int duty) { ledcWrite(pin, duty); }
#else
void pwmSetup(int pin, int ch) { ledcSetup(ch, 5000, 8); ledcAttachPin(pin, ch); }
void pwmWrite(int, int ch, int duty) { ledcWrite(ch, duty); }
#endif

void setMotor(int en, int ch, int a, int b, int speed) {
  speed = constrain(speed, -MAX_SPEED, MAX_SPEED);
  digitalWrite(a, speed > 0 ? HIGH : LOW);
  digitalWrite(b, speed < 0 ? HIGH : LOW);
  pwmWrite(en, ch, abs(speed));
}

void drive(int left, int right) {
  setMotor(ENA, 0, IN1, IN2, left);
  setMotor(ENB, 1, IN3, IN4, right);
}

// Move the robot by hand across the line during these 5 seconds.
void calibrate() {
  for (int i = 0; i < 5; i++) { minVal[i] = 4095; maxVal[i] = 0; }
  unsigned long start = millis();
  while (millis() - start < 5000) {
    for (int i = 0; i < 5; i++) {
      int v = analogRead(SENSOR_PINS[i]);
      if (v < minVal[i]) minVal[i] = v;
      if (v > maxVal[i]) maxVal[i] = v;
    }
  }
}

// Line position from -2000 (far left) to +2000 (far right).
float readError() {
  long weighted = 0, total = 0;
  for (int i = 0; i < 5; i++) {
    int range = max(maxVal[i] - minVal[i], 1);
    int v = (analogRead(SENSOR_PINS[i]) - minVal[i]) * 1000L / range;
    v = constrain(v, 0, 1000);
    if (!LINE_READS_HIGH) v = 1000 - v;
    if (v < 200) v = 0;  // ignore background noise
    weighted += (long)v * (i - 2) * 1000;
    total += v;
  }
  if (total == 0) return lastError >= 0 ? 2000 : -2000;  // line lost: search
  return (float)weighted / total;
}

void setup() {
  const int outputs[] = {IN1, IN2, IN3, IN4};
  for (int pin : outputs) pinMode(pin, OUTPUT);
  pwmSetup(ENA, 0);
  pwmSetup(ENB, 1);
  drive(0, 0);
  calibrate();
  delay(2000);  // place the robot on the line
}

void loop() {
  float error = readError();
  integral = constrain(integral + error, -10000.0f, 10000.0f);
  float correction = KP * error + KI * integral + KD * (error - lastError);
  lastError = error;
  drive(BASE_SPEED + (int)correction, BASE_SPEED - (int)correction);
  delay(5);  // fixed loop period so KD stays consistent
}
