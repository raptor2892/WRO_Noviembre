#ifndef SEGUIDORES_DE_LINEA_H
#define SEGUIDORES_DE_LINEA_H

#include <Arduino.h>

const uint8_t LINE_SENSOR_COUNT = 8;
extern const uint8_t lineSensorPins[LINE_SENSOR_COUNT];
extern uint16_t lineSensorValues[LINE_SENSOR_COUNT];

void initSeguidoresDeLinea();
void calibrarSeguidoresDeLinea(uint16_t iteraciones = 400, uint16_t delayMs = 20);
void leerLinea();
uint16_t obtenerPosicionLinea();
void imprimirValoresLinea();

#endif // SEGUIDORES_DE_LINEA_H
