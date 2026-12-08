#include <Servo.h>

// definición de los pines:
const int pinSensor = A2; 
const int ledRojo = 4;
const int ledVerde = 3;
const int ledAzul = 2;
const int buzz = 6;
const int pinServo = 7;

const int UMBRAL_SECO  = 700; 
const int UMBRAL_MEDIO = 450;
bool servo_bool=false;
Servo servo; 

void setup() {
  Serial.begin(9600);

  pinMode(ledRojo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAzul, OUTPUT);
  pinMode(buzz, OUTPUT);

  digitalWrite(ledRojo, HIGH);
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledAzul, HIGH);

  servo.attach(pinServo);
  servo.write(0); // cerrado al inicio
}

void loop() {
  int valor = analogRead(pinSensor);
  Serial.print("Nivel de humedad (0=mojado, 1023=seco): ");
  Serial.println(valor);

  if (valor > UMBRAL_SECO) { 
    digitalWrite(ledRojo, LOW); 
    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledAzul, HIGH);
    tone(buzz, 450);
    if(servo_bool==false){
    // abrir compuerta
    servo.write(180); // girar en un sentido
    delay(1000);      // tiempo que tarda en abrir
    servo.write(90);  // detener
    delay(2000);      // esperar que "caiga el agua"
    // cerrar compuerta
    servo.write(0);   // girar en sentido contrario
    delay(1000);      
    servo.write(90);  // detener
    delay(2000);
    servo_bool=true;
    }
    Serial.println("Estado: muy seco!, necesita riego.");

  } else if (valor > UMBRAL_MEDIO) {
    digitalWrite(ledRojo, LOW);
    digitalWrite(ledVerde, LOW); // amarillo
    digitalWrite(ledAzul, HIGH);
    noTone(buzz);
    servo.write(90);
    Serial.println("Estado: intermedio!, vigilar el riego");

  } else {
    digitalWrite(ledRojo, HIGH);
    digitalWrite(ledVerde, LOW); // verde
    digitalWrite(ledAzul, HIGH);
    noTone(buzz);
    servo.write(90);
    Serial.println("Estado: humedo!, no necesita riego");
  }

  delay(700);
}
