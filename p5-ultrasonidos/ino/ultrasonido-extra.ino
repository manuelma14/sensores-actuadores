// Pines del ultrasonido
const byte PIN_TRIGGER = 3;
const byte PIN_ECHO = 4;

// Velocidad del sonido en cm/us
const float V_SOUND_AIR = 0.0343f;

// Pines del LED RGB
const int LED_ROJO  = 9;
const int LED_VERDE = 11;
const int LED_AZUL  = 10; // innecesario

// Variables
float distance = 0.0f;
long duration  = 0;

// Distancias límite para la transición de verde-amarillo-rojo
const float MAX_DIST = 30.0; // cm donde está verde
const float MIN_DIST = 6.0;  // cm donde está rojo
// usaremos 6 debido a las limitaciones del sensor de ultrasonidos

void setup() {
  Serial.begin(9600); // comunicación serial

  pinMode(PIN_TRIGGER, OUTPUT); // salida
  pinMode(PIN_ECHO, INPUT); // entrada

  // LEDS y zumbador de SALIDA
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(6, OUTPUT);

  digitalWrite(PIN_TRIGGER, LOW);
  // apagado al inicio porque estamos conectados a 5V
  analogWrite(LED_ROJO, 255);
  analogWrite(LED_VERDE, 255);
  analogWrite(LED_AZUL, 255);

  Serial.println("Waiting 1 second to stabilize ultrasonic sensor...");
  delay(1000);
}

void loop() {
  // para que el zumbador no suene
  noTone(6);
  // medir la distancia/calculo
  distance = medidor();

// Si la distancia es mayor que el máximo, mantén verde total
  if (distance > MAX_DIST){
    distance = MAX_DIST; // no "mediremos" una distancia mayor a 30 cm
  }
  // Si es menor que el mínimo, mantén rojo total
  if (distance < MIN_DIST){
    distance = MIN_DIST; // si la distancia es menor que la limitación, que quede limitada
  }

  // Calcular proporción (0 = cerca/rojo, 1 = lejos/verde)
  float formula = (distance - MIN_DIST) / (MAX_DIST - MIN_DIST); // formula pensada para obtener un numero del 0-1 para ajustar la intensidad
  // ajuste para no sobrepasar el limite de los LEDS (ya que tienen 255 como máximo y no queremos romperlos)
  if (formula < 0){
    formula = 0;
  }
  if (formula > 1){
    formula = 1;
  }

  // Calculo de los valores de los LEDS
  int valorRojo  = (1.0 - formula) * 250;  // rojo aumenta al acercarse
  int valorVerde = formula * 250;          // verde aumenta al alejarse
  int valorAzul  = 0; // innecesario!

  // Zumbador ON cuando llegamos a una distancia concreta
  if(valorRojo>=240){
    tone(6, 430);
    delay(100); // con este delay generamos un PARPADEO!
    noTone(6);
  }
  // Enviar PWM a los pines
  analogWrite(LED_ROJO, 255 - valorRojo);
  analogWrite(LED_VERDE, 255 - valorVerde);
  analogWrite(LED_AZUL, 255 - valorAzul); // siempre será 255, que es apagado total

  // delay para no volver loco al programa
  delay(500);
}

// usaremos una función para más claridad de código en la función principal
float medidor(){
  //se genera un pulso para ver la distancia
  digitalWrite(PIN_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW);

  //lee la duración del pulso
  duration = pulseIn(PIN_ECHO, HIGH);

  //en función de eso cálcula la distancia
  distance = duration * V_SOUND_AIR / 2.0f;

  return distance;
}
