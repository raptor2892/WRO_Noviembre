#include "Arduino.h"
#include "motores.h"
#include "bno085.h"
#include "servo_cubo.h"

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);

  Serial.begin(115200);
  delay(200);
  Serial.println("Serial OK");
  Serial.println("Iniciando encoders...");
  initEncoders();
  resetEncoders();
  Serial.println("Encoders iniciados");

  Serial.println("Iniciando BNO085...");
  initBNO085();
  delay(50);

  Serial.println("Inicializando servo del cubo...");
  initServoCubo();
  poner_cubo();
  recojer_cubos();
  delay(100);

  Serial.println("Prueba: avanzar 2s");
  avanzar();
  delay(2000);

  // Detener motores
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 0);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, 0);

  long c1 = readEncoder1();
  long c2 = readEncoder2();
  Serial.print("Encoder1: "); Serial.println(c1);
  Serial.print("Encoder2: "); Serial.println(c2);
}

void loop() {
  long c1 = readEncoder1();
  long c2 = readEncoder2();

  updateBNO085();

  avanzarDistanciaRecto(10.0f, 0.0f); // Avanza 10 cm manteniendo yaw 0

  delay(50);
}
