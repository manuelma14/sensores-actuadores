#include <Servo.h>

Servo miServo;
const int PIN_CONTROL = 9;

// Calibración del servo
constexpr float PULSO_MIN_ADELANTE = 1530.0;
constexpr float PULSO_MIN_ATRAS    = 1460.0;
constexpr float PULSO_PARADO       = 1500.0;
constexpr float PULSO_MAX_ADELANTE = 1720.0;
constexpr float PULSO_MAX_ATRAS    = 1280.0;

void setup() {
  Serial.begin(9600);
  //para vincular el objeto miServo con el pin de la placa que controlará el servo
  miServo.attach(PIN_CONTROL);
  //para que inicie quieto
  miServo.writeMicroseconds(PULSO_PARADO);

  Serial.println("Ingrese un valor entre -100 y 100 (proporcional).");
}

void loop() {
  if (Serial.available() > 0) {

    float comando = Serial.parseFloat();

    // Saturación
    if (comando > 100) comando = 100;
    if (comando < -100) comando = -100;

    //calcula el ancho de pulso en microsegundos correspondiente al comando recibido, teniendo en cuenta la dirección y velocidad.
    int pulso = calcularPulsoPorcentaje(comando);
    //envía el pulso calculado al servo para que se mueva según el valor determinado por el comando.
    miServo.writeMicroseconds(pulso);

    Serial.print("cmd = ");
    Serial.print(comando);
    Serial.print("  pulso = ");
    Serial.println(pulso);
  }
}

//función que calcula el porcentaje que se usará posterior para determinar la velocidad y dirección de giro del servo
int calcularPulsoPorcentaje(float cmd) {

  float p = cmd / 100.0;  // porcentaje entre -1.0 y 1.0

  // Zona muerta / parado
  if (p==0) {
    return PULSO_PARADO;
  }

  if (p > 0) {
    // Movimiento adelante
    float rango = PULSO_MAX_ADELANTE - PULSO_MIN_ADELANTE;
    return PULSO_MIN_ADELANTE + p * rango;
  } else {
    // Movimiento atrás
    float rango = PULSO_MAX_ATRAS - PULSO_MIN_ATRAS;
    return PULSO_MIN_ATRAS + (-p) * rango;  // -p lo convierte en positivo
  }
}

