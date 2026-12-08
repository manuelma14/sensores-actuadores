#include <Servo.h>

Servo miServo;
const int PIN_CONTROL = 9;  // Pin PWM

// Ajustar según el servo para calibrar velocidades
constexpr int PULSO_MAX_ADELANTE = 1720;
constexpr int PULSO_MAX_ATRAS    = 1280;
constexpr int PULSO_PARADO       = 1500;

char comando = ' ';

void setup() {
  Serial.begin(9600);
  
  // Inicialización del motor
  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);  // Iniciar parado
  
  Serial.println("Comandos: w (adelante), s (atras), x (parar)");
}

void loop() {
  if (Serial.available() > 0) {
    comando = Serial.read();

    switch (comando) {
      case 'w':
      case 'W':
        Serial.println("Moviendo hacia delante");
        moverAdelante();
        break;

      case 's':
      case 'S':
        Serial.println("Moviendo hacia atras");
        moverAtras();
        break;

      case 'x':
      case 'X':
        Serial.println("Parando");
        pararMotor();
        break;
        
      // Ignorar saltos de línea y retorno de carro
      case '\n':
      case '\r':
        break;

      default:
        Serial.println("Error: Comando desconocido.");
        break;
    }
  }
}


void moverAdelante() {
  miServo.writeMicroseconds(PULSO_MAX_ADELANTE);
}

void moverAtras() {
  miServo.writeMicroseconds(PULSO_MAX_ATRAS);
}

void pararMotor() {
  miServo.writeMicroseconds(PULSO_PARADO); 
}
