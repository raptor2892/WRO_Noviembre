#ifndef MOTORES_H
#define MOTORES_H

#define AIN1 26
#define AIN2 27
#define PWMA 32
#define BIN1 12
#define BIN2 13
#define PWMB 25

void avanzar();
void retroceder();
void girarIzquierda();
void girarDerecha();
void avanzarDistanciaRecto(float distancia_cm, float setpoint_yaw = 0.0f);

// Encoders (pines)
#define EN1_A 19
#define EN1_B 18
#define EN2_A 5
#define EN2_B 17

// Encoders API
void initEncoders();
long readEncoder1();
long readEncoder2();
void resetEncoders();

#endif // MOTORES_H
