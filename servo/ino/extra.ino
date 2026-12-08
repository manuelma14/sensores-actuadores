// jueguecito dinosaurio google: muy básico 

#include <Servo.h>

int ldrPin = A0; // pin analógico
int valorLuz = 0; // variable de lectura

Servo myservo; // definición de objeto de la clase Servo
const int control = 9; // donde se encuentra el pin del servo

void setup() {
  Serial.begin(9600); // comunicación serial para mostrar el valor leído por pantalla
  myservo.attach(control);
}

void loop() {
  valorLuz = analogRead(ldrPin); // lectura del pin
  Serial.println(valorLuz); 
  delay(50); // pequeño delay
  
  if(valorLuz < 820){ // visto manualmente cuando la pantalla cambia de blanco a un gris claro (obstáculo)
    myservo.write(100); // simula la presión del espacio
    delay(200);
    myservo.write(90); // liberación
  }
  // lectura continua
}
