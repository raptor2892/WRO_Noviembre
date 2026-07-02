#include "servo_cubo.h"

static const int servoPin = 23;
static const int servoChannel = 0;
static const int servoFreqHz = 50;
static const int servoResolutionBits = 16;

static void setServoAngle(int angle) {
  const int minPulse = 500;
  const int maxPulse = 2500;
  const int periodUs = 20000;

  int pulseWidthUs = map(angle, 0, 180, minPulse, maxPulse);
  int duty = (pulseWidthUs * (1 << servoResolutionBits)) / periodUs;

  ledcWrite(servoChannel, duty);
}

void initServoCubo() {
  ledcSetup(servoChannel, servoFreqHz, servoResolutionBits);
  ledcAttachPin(servoPin, servoChannel);
  setServoAngle(90);
}

void poner_cubo() {
  setServoAngle(180);
  delay(2000);

  setServoAngle(170);
  delay(2000);

  setServoAngle(180);
  delay(2000);
}

void guardar_cubo() {
  setServoAngle(180);
  delay(2000);

  setServoAngle(90);
  delay(2000);

  setServoAngle(180);
  delay(2000);
}

void desplegar_cubos() {
  setServoAngle(180);
  delay(2000);
}

void recojer_cubos() {
  setServoAngle(50);
  delay(2000);
}
