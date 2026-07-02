#include "Arduino.h"
#include "bno085.h"
#include <Wire.h>
#include <Adafruit_BNO08x.h>
#include <math.h>

Adafruit_BNO08x bno08x;

float yaw = 0.0f;

static void quaternionToYaw(float qw, float qx, float qy, float qz) {
  float siny_cosp = 2.0f * (qw * qz + qx * qy);
  float cosy_cosp = 1.0f - 2.0f * (qy * qy + qz * qz);
  yaw = atan2(siny_cosp, cosy_cosp) * 180.0f / PI;
}

void initBNO085() {
  Wire.begin();
  delay(100);

  uint8_t foundAddress = 0;
  const uint8_t candidateAddresses[] = {0x4A, 0x4B};

  for (uint8_t i = 0; i < 2; i++) {
    Wire.beginTransmission(candidateAddresses[i]);
    if (Wire.endTransmission() == 0) {
      foundAddress = candidateAddresses[i];
      break;
    }
  }

  if (foundAddress == 0) {
    for (uint8_t addr = 1; addr < 127; addr++) {
      Wire.beginTransmission(addr);
      if (Wire.endTransmission() == 0) {
        foundAddress = addr;
        break;
      }
    }
  }

  if (foundAddress == 0) {
    Serial.println("No se encontraron dispositivos I2C");
    return;
  }

  Serial.print("Dispositivo I2C encontrado en 0x");
  Serial.println(foundAddress, HEX);

  if (!bno08x.begin_I2C(foundAddress, &Wire)) {
    Serial.print("No se pudo inicializar el BNO085 en 0x");
    Serial.println(foundAddress, HEX);
    return;
  }

  if (!bno08x.enableReport(SH2_ARVR_STABILIZED_RV)) {
    Serial.println("No se pudo habilitar el reporte de rotación");
  }

  Serial.println("BNO085 inicializado");
}

void updateBNO085() {
  sh2_SensorValue_t event;
  if (bno08x.getSensorEvent(&event)) {
    if (event.sensorId == SH2_ARVR_STABILIZED_RV) {
      quaternionToYaw(
        event.un.arvrStabilizedRV.real,
        event.un.arvrStabilizedRV.i,
        event.un.arvrStabilizedRV.j,
        event.un.arvrStabilizedRV.k
      );
    }
  }
}

float obtenerYaw() {
  updateBNO085();
  return yaw;
}

void printBNO085Data() {
  Serial.print("Yaw: ");
  Serial.println(yaw, 2);
}
