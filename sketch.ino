#include <Servo.h>

/* === Pines === */
const int PIN_TRIG = 8;
const int PIN_ECHO = 9;

const int LED_RED    = 12;
const int LED_YELLOW = 11;
const int LED_GREEN  = 10;

const int SERVO_PIN = 3;

/* === Parámetros ajustables (cámbialos si quieres) === */
const int THRESHOLD_CM       = 30;    // distancia de detección
const unsigned long YELLOW_MS = 2000; // tiempo en amarillo antes de abrir
const unsigned long CLEAR_MS   = 1000; // tiempo libre para cerrar

const int SERVO_CLOSED_DEG = 0;   // ángulo barrera cerrada
const int SERVO_OPEN_DEG   = 90;  // ángulo barrera abierta

Servo gate;

/* ===== Funciones simples y reusables ===== */

// Leer distancia en cm con HC-SR04
long readDistanceCM() {
  digitalWrite(PIN_TRIG, LOW); 
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long us = pulseIn(PIN_ECHO, HIGH, 25000UL); // timeout ~25 ms
  if (us == 0) return 400; // si no mide, devuelve "lejos"
  return (long)(us * 0.0343 / 2.0);
}

// Semáforo: enciende (R, Y, G)
void setLights(bool r, bool y, bool g) {
  digitalWrite(LED_RED,    r ? HIGH : LOW);
  digitalWrite(LED_YELLOW, y ? HIGH : LOW);
  digitalWrite(LED_GREEN,  g ? HIGH : LOW);
}

// Barrera
void gateOpen()  { gate.write(SERVO_OPEN_DEG);  }
void gateClose() { gate.write(SERVO_CLOSED_DEG); }

// Espera mientras haya algo presente (bloqueante, simple)
void waitWhilePresent() {
  while (readDistanceCM() <= THRESHOLD_CM) {
    delay(50);
  }
}

// Espera a que esté libre de forma "estable" por CLEAR_MS.
// Si vuelve a detectarse, sale para que el bucle principal decida qué hacer.
void waitClearStable(unsigned long ms) {
  unsigned long t = millis();
  while (millis() - t < ms) {
    if (readDistanceCM() <= THRESHOLD_CM) return; // volvió alguien
    delay(50);
  }
}

/* ===== Setup / Loop ===== */
void setup() {
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  gate.attach(SERVO_PIN);

  // Estado inicial
  gateClose();
  setLights(true, false, false); // ROJO por defecto

  // (Opcional) para ver distancias: abre Monitor Serie a 9600
  // Serial.begin(9600);
}

void loop() {
  long dist = readDistanceCM();

  // Si NO hay nada cerca, garantizamos ROJO y barrera cerrada
  if (dist > THRESHOLD_CM) {
    setLights(true, false, false);
    gateClose();
    delay(50);
    return;
  }

  // Hay algo a <= THRESHOLD_CM: AMARILLO 2s
  setLights(false, true, false);
  delay(YELLOW_MS);

  // Si después de amarillo sigue presente, VERDE + abrir
  if (readDistanceCM() <= THRESHOLD_CM) {
    setLights(false, false, true);
    gateOpen();

    // Mantenerse mientras haya presencia
    waitWhilePresent();

    // Confirmar que quedó libre por CLEAR_MS
    waitClearStable(CLEAR_MS);

    // Cerrar y volver a ROJO
    gateClose();
    setLights(true, false, false);
  }

  delay(50);
}