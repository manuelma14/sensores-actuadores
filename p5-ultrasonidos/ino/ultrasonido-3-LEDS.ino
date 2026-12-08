//los pin del ultrasonido
const byte PIN_TRIGGER = 3;
const byte PIN_ECHO = 4;

//velocidad del sonido
const float V_SOUND_AIR = 0.0343f; // cm/us

//pin de colores
const byte LED_ROJO = 9;
const byte LED_AMARILLO = 10;
const byte LED_VERDE = 11; 

//para que se modifique en función de a la distancia a la que se encuentra
float distance = 0.0f;
long duration  = 0;

void setup() {
  //empieza la comunicación serial
  Serial.begin(9600);  

  //pin que envia la onda
  pinMode(PIN_TRIGGER, OUTPUT);

  //pin de señal de entrada del sistema
  pinMode(PIN_ECHO, INPUT);

  //leds como salida
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);

  //señal baja para que no esté encendido desde el inicio
  digitalWrite(PIN_TRIGGER, LOW);

  //señal baja para que empiecen apagados los leds
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_AMARILLO, LOW);
  digitalWrite(LED_VERDE, LOW);

  //mensaje de aviso 
  Serial.println("Waiting 2 seconds to stabilize ultrasonic sensor...");
  delay(2000);
}

void loop() {
  //que se apaguen (para que no se queden encendidos y se vea claramente que led se ha encendido)
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_AMARILLO, LOW);
  digitalWrite(LED_VERDE, LOW);

  medidor(); //llamamos a la función que mira los impulsos 

  //que se encienda el led en función de a la distancia a la que se encuentre el objeto
  if(distance >=20){ //más de 20 cm
    digitalWrite(LED_VERDE, HIGH);
  }
  else if(distance >=10){ //más de 10
    digitalWrite(LED_AMARILLO, HIGH);
  }
  else if(distance >=0){ //más de 0
    digitalWrite(LED_ROJO, HIGH);
  }
 
  //imprimir los datos por terminal
  Serial.print("Distance: ");
  Serial.print(distance, 2);  // show 2 decimals
  Serial.println(" cm");

  delay(1000); //que espere un segundo hasta su siguiente medición 
}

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
