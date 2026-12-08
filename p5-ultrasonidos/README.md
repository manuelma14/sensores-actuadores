# Práctica 5: Ultrasonidos

## AUTORES:
Manuel Martínez Arranz, Claudia Morales Rojas

## OBJETIVOS:
Comprender el funcionamiento del *sensor de ultrasonidos* y su relación con el *efecto Doppler*, aplicando sus principios para medir distancias con precisión y representar visualmente la proximidad mediante indicadores luminosos.


## RESUMEN:
En esta práctica se empleó un *sensor de ultrasonidos HC-SR04* para medir la distancia a un objeto mediante el tiempo que tarda una señal sonora de alta frecuencia (*40 kHz*) en ir y volver tras reflejarse en dicho objeto. A partir de este tiempo y conociendo la *velocidad del sonido en el aire*, se calcula la distancia con gran precisión.  

Para el montaje se utilizaron una **placa Arduino**, una **protoboard**, el **sensor de ultrasonidos**, y **tres LEDs** (*verde*, *amarillo* y *rojo*) conectados de forma que indiquen el nivel de proximidad del objeto detectado.  

Los pines del sensor se conectaron de la siguiente forma:  
- **VCC:** alimentación a *5V*.
- **TRIG:** pin de disparo (*salida*) que inicia la medición.
- **ECHO:** señal de *entrada* que recibe el eco.
- **GND:** toma de tierra.

El programa envía un pulso desde el pin `TRIG` y mide el tiempo hasta que el eco regresa al pin `ECHO`. En función de la distancia calculada, se enciende un LED distinto:  
- **Verde**, si el objeto está lejos (*zona segura*).  
- **Amarillo**, si se encuentra a una distancia intermedia (*zona de precaución*).  
- **Rojo**, si está muy cerca (*zona de peligro*).  

De esta forma, el sistema ofrece una *indicación visual clara del nivel de proximidad*.  

A continuación se muestra el esquemático correspondiente y el código asociado:

![](https://github.com/urjc-docencia-sensores-actuadores/p5-ultrasonidos-manuelma14/blob/main/esquematicos/inicial.png)

``` c++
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
```

Como **funcionalidad extra**, se sustituyeron los *tres LEDs individuales* por un **LED RGB**, que cambia progresivamente de color según la distancia: *verde* cuando el objeto está lejos y *rojo* cuando se aproxima, transitando por el color amarillo.  

Además, se añadió un **zumbador** que emite un sonido intermitente cuando el objeto se encuentra demasiado cerca. Este parpadeo se genera mediante un pequeño retardo (`delay(100)`) dentro de la condición que activa el zumbador, creando un *efecto de aviso acústico y visual simultáneo* para indicar la cercanía extrema del objeto.  

A continuación se muestra el esquemático correspondiente y el código asociado:

![](https://github.com/urjc-docencia-sensores-actuadores/p5-ultrasonidos-manuelma14/blob/main/esquematicos/extra.png)

```c++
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
```

## PARTICULARIDADES:
Durante la elaboración de la práctica se observó que el principal desafío no residía en el código, sino en el montaje físico del circuito. Fue necesario ser cuidadosos con la conexión de los cables, ya que una colocación incorrecta en el sensor o en los LEDs podía provocar lecturas erróneas o la ausencia total de señal. Este detalle resultó ser el único problema real durante la práctica, más allá de organizar el cálculo de la distancia dentro de una función para mantener el código limpio y estructurado.

Como funcionalidad extra, se incorporó un LED RGB que cambia progresivamente de verde a rojo según la distancia del objeto. Además, se añadió un zumbador que emite un sonido intermitente cuando el objeto está demasiado cerca, creando un aviso acústico y visual claro ante una proximidad extrema.
