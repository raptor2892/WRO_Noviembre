#include "motores.h"
#include "Arduino.h"
#include "bno085.h"

// Encoders: contadores y ISRs
volatile long encoder1Count = 0;
volatile long encoder2Count = 0;

// ISR helpers (lectura simple de cuadratura)
void IRAM_ATTR isr_enc1_A() {
  uint8_t A = digitalRead(EN1_A);
  uint8_t B = digitalRead(EN1_B);
  if (A == B) encoder1Count++;
  else encoder1Count--;
}

void IRAM_ATTR isr_enc1_B() {
  uint8_t A = digitalRead(EN1_A);
  uint8_t B = digitalRead(EN1_B);
  if (A != B) encoder1Count++;
  else encoder1Count--;
}

void IRAM_ATTR isr_enc2_A() {
  uint8_t A = digitalRead(EN2_A);
  uint8_t B = digitalRead(EN2_B);
  if (A == B) encoder2Count++;
  else encoder2Count--;
}

void IRAM_ATTR isr_enc2_B() {
  uint8_t A = digitalRead(EN2_A);
  uint8_t B = digitalRead(EN2_B);
  if (A != B) encoder2Count++;
  else encoder2Count--;
}

void initEncoders() {
  pinMode(EN1_A, INPUT_PULLUP);
  pinMode(EN1_B, INPUT_PULLUP);
  pinMode(EN2_A, INPUT_PULLUP);
  pinMode(EN2_B, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(EN1_A), isr_enc1_A, CHANGE);
  attachInterrupt(digitalPinToInterrupt(EN1_B), isr_enc1_B, CHANGE);
  attachInterrupt(digitalPinToInterrupt(EN2_A), isr_enc2_A, CHANGE);
  attachInterrupt(digitalPinToInterrupt(EN2_B), isr_enc2_B, CHANGE);
}

long readEncoder1() {
  noInterrupts();
  long v = encoder1Count;
  interrupts();
  return v;
}

long readEncoder2() {
  noInterrupts();
  long v = encoder2Count;
  interrupts();
  return v;
}

void resetEncoders() {
  noInterrupts();
  encoder1Count = 0;
  encoder2Count = 0;
  interrupts();
}

void avanzar() {
  // Avanza con los motores
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, 255);
  
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, 255);
  
}

void retroceder() {
  // Retrocede con los motores
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 255);
  
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, 255);
  
}

void girarIzquierda() {
  // Gira a la izquierda: rueda izquierda hacia atrás y derecha hacia adelante
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 255);

  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, 255);
}

void girarDerecha() {
  // Gira a la derecha: rueda izquierda hacia adelante y derecha hacia atrás
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, 255);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, 255);
}

// Función para controlar la velocidad y dirección de ambos motores
void moverMotores(int pwmIzq, int pwmDer) {
  // Configuración Motor A (Izquierdo)
  if (pwmIzq >= 0) {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
  } else {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    pwmIzq = -pwmIzq; // Convertir a positivo para analogWrite
  }
  analogWrite(PWMA, constrain(pwmIzq, 0, 255));

  // Configuración Motor B (Derecho)
  if (pwmDer >= 0) {
    // Asumiendo que BIN1 HIGH y BIN2 LOW es hacia adelante según tu código original
    digitalWrite(BIN1, HIGH); 
    digitalWrite(BIN2, LOW);
  } else {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    pwmDer = -pwmDer; 
  }
  analogWrite(PWMB, constrain(pwmDer, 0, 255));
}

// Constantes físicas de tu robot (¡Debes ajustarlas!)
const float DIAMETRO_LLANTA_CM = 6.5; // Ejemplo: llantas de laberinto
const float PERIMETRO_LLANTA = PI * DIAMETRO_LLANTA_CM;
const float TICKS_POR_VUELTA = 448.8; // Ticks totales de tu encoder por revolución

// Asegúrate de tener declaradas en la parte superior las constantes de tu robot
// const float PERIMETRO_LLANTA = PI * 3.2; // Ajustar a tu llanta
// const float TICKS_POR_VUELTA = 360.0;    // Ajustar a tu encoder

void avanzarDistanciaRecto(float distancia_cm, float setpoint_yaw) {
  
  long ticks_objetivo = (distancia_cm / PERIMETRO_LLANTA) * TICKS_POR_VUELTA;
  resetEncoders();
  
  float Kp = 3.5;           
  int velocidad_base = 150; 
  
  // Margen de error permitido en grados (zona muerta)
  float tolerancia_grados = 2.0f; 

  unsigned long ultimo_tiempo_print = 0; 

  while (true) {
    updateBNO085();
    
    long ticks_actuales = (abs(readEncoder1()) + abs(readEncoder2())) / 2;
    if (ticks_actuales >= ticks_objetivo) {
      break; 
    }

    float yaw_actual = yaw; 
    
    // Calcular el desvío (error)
    float error = setpoint_yaw - yaw_actual;
    
    // Normalizar error para evitar saltos
    if (error > 180.0f) error -= 360.0f;
    if (error < -180.0f) error += 360.0f;

    // --- ZONA MUERTA (DEADBAND) ---
    // Si el error está dentro de los +-2 grados, no hacemos corrección
    if (abs(error) <= tolerancia_grados) {
      error = 0.0f; 
    }

    // Imprimir el desvío cada 50 ms
    if (millis() - ultimo_tiempo_print >= 50) {
      Serial.print("Target: ");
      Serial.print(setpoint_yaw);
      Serial.print(" | Actual: ");
      Serial.print(yaw_actual);
      Serial.print(" | Desvio calc: ");
      Serial.println(error); // Imprimirá 0.0 si está dentro de la tolerancia
      
      ultimo_tiempo_print = millis();
    }

    // Calcular corrección (si el error fue forzado a 0, la corrección será 0)
    int correccion = error * Kp;

    int pwm_izq = velocidad_base - correccion;
    int pwm_der = velocidad_base + correccion;

    moverMotores(pwm_izq, pwm_der);
  }

  moverMotores(0, 0);
  Serial.println("Distancia completada.");
}