#include <Servo.h>

Servo miServo;
const int PIN_FEEDBACK = 2; //Pin cable feedback
const int PIN_CONTROL = 9;  // Pin PWM
//tiempos para el cálculo del ángulo
double tHigh;
double tLow;
double tCycle;

void setup() {
  Serial.begin(9600);

  //definimos como input el cable feedback
  pinMode(PIN_FEEDBACK, INPUT);
  
  // Inicialización del motor
  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(1500);  // Iniciar parado
}

void loop() {
  miServo.writeMicroseconds(1460); // se mueve al máx de lento para que se vea bien
  delay(50); //importante para que se vea bien  que sea breve
  tHigh = pulseIn(PIN_FEEDBACK, HIGH);
  tLow  = pulseIn(PIN_FEEDBACK, LOW);
  tCycle = tHigh + tLow;
  calculo();
}


void calculo() {
  //cálculo del porcentaje del tiempo en que una señal digital está en estado alto respecto al tiempo total del ciclo.
  long duty = (tHigh*100) / tCycle;
  //cálculo del ángulo
  long angulo = ((duty -3)*360)/(92-3);

  //limitar para que no pase de 0-360
  if (angulo < 0) angulo = 0;
  if (angulo > 360) angulo = 360;

  Serial.print("Angulo aprox: ");
  Serial.println(angulo);
}
