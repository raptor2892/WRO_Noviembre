#include "seguidores_de_linea.h"

#if __has_include(<QTRSensors.h>)
#include <QTRSensors.h>
#else
class QTRSensors {
public:
  void setTypeAnalog() {}
  void setSensorPins(const uint8_t* pins, uint8_t sensorCount) {
    _pins = pins;
    _sensorCount = sensorCount;
  }

  void calibrate() {
    if (_pins == nullptr || _sensorCount == 0) {
      return;
    }
    for (uint8_t i = 0; i < _sensorCount; i++) {
      uint16_t value = analogRead(_pins[i]);
      if (value > _maxValue) {
        _maxValue = value;
      }
      if (value < _minValue) {
        _minValue = value;
      }
    }
  }

  uint16_t readLineBlack(uint16_t* sensorValues) {
    if (_pins == nullptr || _sensorCount == 0 || sensorValues == nullptr) {
      return 0;
    }

    uint32_t suma = 0;
    uint32_t total = 0;
    for (uint8_t i = 0; i < _sensorCount; i++) {
      uint16_t raw = analogRead(_pins[i]);
      uint16_t value = constrain(raw, _minValue, _maxValue);
      sensorValues[i] = value;
      suma += (uint32_t)(i + 1) * value;
      total += value;
    }

    if (total == 0) {
      return 0;
    }

    return (uint16_t)(suma / total);
  }

private:
  const uint8_t* _pins = nullptr;
  uint8_t _sensorCount = 0;
  uint16_t _minValue = 0;
  uint16_t _maxValue = 4095;
};
#endif

QTRSensors qtr;
const uint8_t lineSensorPins[LINE_SENSOR_COUNT] = {32, 33, 34, 35, 36, 39, 25, 26};
uint16_t lineSensorValues[LINE_SENSOR_COUNT];
static uint16_t linePosition = 0;

void initSeguidoresDeLinea() {
  qtr.setTypeAnalog();
  qtr.setSensorPins(lineSensorPins, LINE_SENSOR_COUNT);
}

void calibrarSeguidoresDeLinea(uint16_t iteraciones, uint16_t delayMs) {
  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);
  for (uint16_t i = 0; i < iteraciones; i++) {
    qtr.calibrate();
    delay(delayMs);
  }
  digitalWrite(2, LOW);
}

void leerLinea() {
  linePosition = qtr.readLineBlack(lineSensorValues);
}

uint16_t obtenerPosicionLinea() {
  return linePosition;
}

void imprimirValoresLinea() {
  Serial.print("Sensores: ");
  for (uint8_t i = 0; i < LINE_SENSOR_COUNT; i++) {
    Serial.print(lineSensorValues[i]);
    if (i < LINE_SENSOR_COUNT - 1) {
      Serial.print("\t");
    }
  }
  Serial.print(" | Posición: ");
  Serial.println(linePosition);
}
