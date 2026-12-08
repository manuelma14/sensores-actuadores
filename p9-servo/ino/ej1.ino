#include <Servo.h>

Servo miServo;
const int PIN_CONTROL = 9;  // Pin PWM

// Ajustar según el servo para calibrar velocidades
constexpr int PULSO_MIN_ADELANTE = 1530;
constexpr int PULSO_MIN_ATRAS    = 1460;
constexpr int PULSO_PARADO       = 1500;
constexpr int PULSO_MAX_ADELANTE = 2000;
constexpr int PULSO_MAX_ATRAS    = 1000;

String comando;

void setup() {
  Serial.begin(9600);
  
  // Inicialización del motor
  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);  // Iniciar parado
  
  Serial.println("Comandos: wr (adelante + rapido), wl (adelante + lento), sr (atras + rapido), sl (atras + lento), x (parar)");
}

void loop() {
  if (Serial.available() > 0) {
    comando = Serial.readStringUntil('\n');

    if (comando == "wr") {
      Serial.println("Moviendo hacia delante rapido");
      moverAdelante();
    }
    else if (comando == "wl") {
      Serial.println("Moviendo hacia delante lento");
      moverAdelante();
    }
    else if (comando == "sr") {
      Serial.println("Moviendo hacia atras rapido");
      moverAtras();
    }
    else if (comando == "sl") {
      Serial.println("Moviendo hacia atras lento");
      moverAtras();
    }
    else if (comando == "x") {
      Serial.println("Parando");
      pararMotor();
    }
    else {
      Serial.println("Error: Comando desconocido.");
    }
  }
}

//función para que se mueva el servo en dirección horaria cuya rapidez va en función de lo enviado por consola
void moverAdelante() { 
  if(comando == "wr"){
    miServo.writeMicroseconds(PULSO_MAX_ADELANTE);
  }
  else if(comando == "wl"){
    miServo.writeMicroseconds(PULSO_MIN_ADELANTE);
  }
}

//función para que se mueva el servo en dirección antihoraria cuya rapidez va en función de lo enviado por consola
void moverAtras() {
  if(comando == "sr"){
    miServo.writeMicroseconds(PULSO_MAX_ATRAS);
  }
  else if(comando == "sl"){
    miServo.writeMicroseconds(PULSO_MIN_ATRAS);
  }
}

//función para que se detenga el servo
void pararMotor() {
  miServo.writeMicroseconds(PULSO_PARADO); 
}

