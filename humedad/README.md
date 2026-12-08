# PRÁCTICA 7: HUMEDAD

## AUTORES:
Manuel Martínez Arranz, Claudia Morales Rojas

## OBJETIVOS:
El objetivo de la práctica es **comprender el funcionamiento del sensor de humedad modelo FC-28** y **aprender a utilizar** tanto la **detección con señal digital como analógica**, además de familiarizarse con su integración en circuitos y la interpretación de los datos que proporciona.

## RESUMEN:
El sensor de humedad de suelo, modelo FC-28, viene acompañado de un módulo comparador, modelo LM393 (que se conecta al sensor mediante dos cables), dicho módulo tiene 4 pines: 
- VCC: alimentación de 5V.
- GND: toma de tierra.
- DO: Digital Output.
- AO: Analog Output.

Cabe mencionar que este módulo no se incluyó en el esquemático de Tinkercad, pero si se encuentra implementado como se puede observar en los vídeos.

### DIGITAL
Para medir la humedad se utilizó la **salida digital (DO)** del sensor, que proporciona un **valor de 0 o 1** dependiendo de **si la humedad del suelo supera o no el umbral establecido**. Este umbral se ajusta mediante un tornillo de calibración del componente LM393.

El esquemático es el siguiente mostrado a continuación:
![](https://github.com/urjc-docencia-sensores-actuadores/p7-humedad-manuelma14/blob/main/esquematicos/digital.png) 

A continuación, se programó la lectura del **sensor de humedad mediante su entrada digital**. El **pin digital 7** se configuró como **entrada para leer el estado del sensor** mediante `digitalRead()`. Cada lectura **devuelve un valor LOW cuando la humedad del suelo está por encima del umbral establecido** y HIGH cuando está por debajo.

En el `loop()`, se **comprueba el valor leído y se envía un mensaje por consola** mediante `Serial.println()` indicando si el suelo tiene humedad suficiente o está seco. Para **evitar lecturas demasiado rápidas**, se utiliza un **`delay` de 500 ms**.
``` c++
// Pin digital donde está conectado DO del FC-28
const int sensorPin = 7;   

void setup() {
  Serial.begin(9600);
  pinMode(sensorPin, INPUT);
}

void loop() {
  int valor = digitalRead(sensorPin);
  if (valor == LOW) {
    Serial.println("Humedad suficiente (por encima del umbral).");
  } else {
    Serial.println("Suelo seco (por debajo del umbral).");
  }
  delay(500);
}
```
Este ejercicio no tiene vídeo correspondiente, ya que simplemente se mostraba por pantalla "Suelo seco (por debajo del umbral)".

### ANALÓGICO

La **señal analógica (AO)** mide de forma continua el nivel de humedad, a diferencia de la **señal digital**, que solo indica si la humedad está por encima o por debajo de un umbral.

Para el circuito, se conectaron el **sensor de humedad** y el **módulo** como en el apartado anterior, con la única diferencia de que los **VCC y GND se conectan a 5V y GND a través de la protoboard**. Para indicar si una planta necesita riego, se utilizó un **LED RGB**, conectado de manera habitual en la protoboard, mostrando visualmente el estado de humedad del suelo según los valores leídos.

El esquemático es el siguiente mostrado a continuación:
![](https://github.com/urjc-docencia-sensores-actuadores/p7-humedad-manuelma14/blob/main/esquematicos/analog.png)

Posteriormente, se programó la lectura del **sensor de humedad mediante la entrada analógica** y la actualización del **LED RGB** en función del nivel de humedad. El pin analógico **A2** se configuró para leer continuamente los valores del sensor con `analogRead()`, obteniendo un rango de 0 a 1023 donde 0 representa suelo muy húmedo y 1023 suelo muy seco.

En el `loop()`, se compara el valor leído con los **umbrales predefinidos**: si supera el **UMBRAL_SECO**, se enciende el **LED rojo** indicando que la planta necesita riego; si está entre **UMBRAL_MEDIO** y **UMBRAL_SECO**, se enciende el **LED amarillo** (led rojo + led verde) indicando un estado intermedio; y si es menor que **UMBRAL_MEDIO**, se enciende el **LED verde**, indicando que la humedad es suficiente y no se requiere riego.

Además, cada lectura se imprime por consola mediante `Serial.println()`, mostrando tanto el **nivel de humedad** como el **estado de riego**. 

``` c++
// definición de los pines:
const int pinSensor = A2; // entrada analógica: innecesaria
const int ledRojo = 4;
const int ledVerde = 3;
const int ledAzul = 2;
// umbrales de humedad:
const int UMBRAL_SECO  = 700; 
const int UMBRAL_MEDIO = 450; // medio: será el color amarillo

void setup() {
  // comunicación serial:
  Serial.begin(9600);
  // LED de SALIDA:
  pinMode(ledRojo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAzul, OUTPUT);
  // Apagar RGB (ánodo común):
  digitalWrite(ledRojo, HIGH);
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledAzul, HIGH);
}

void loop() {
  int valor = analogRead(pinSensor);
  Serial.print("Nivel de humedad (0=mojado, 1023=seco): ");
  Serial.println(valor);

  if (valor > UMBRAL_SECO) { // ESTADO: muy seco!, necesita riego
    digitalWrite(ledRojo, LOW); // encendemos el rojo
    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledAzul, HIGH);
    Serial.println("Estado: muy seco!, necesita riego.");
  } 
  else if (valor > UMBRAL_MEDIO) { // ESTADO: intermedio!, vigilar el riego
    digitalWrite(ledRojo, LOW);
    digitalWrite(ledVerde, LOW); // encedemos el amarillo!
    digitalWrite(ledAzul, HIGH);
    Serial.println("Estado: intermedio!, vigilar el riego");
  } 
  else { // ESTADO: humedo!, no necesita riego
    digitalWrite(ledRojo, HIGH);
    digitalWrite(ledVerde, LOW); // encendemos el verde!
    digitalWrite(ledAzul, HIGH);
    Serial.println("Estado: humedo!, no necesita riego");
  }
  delay(700);
}
```

#### FUNCIONALIDAD EXTRA

Para la **funcionalidad extra**, se conectó todo igual que en el circuito anterior y se añadieron un **servo** y un **zumbador**. El **servo** es un actuador que permite mover un eje a una posición determinada de manera controlada, mientras que el **zumbador** es un dispositivo que genera sonido eléctrico, útil como señal acústica.

El **zumbador** se conectó con su parte positiva al **pin digital 6** y su parte negativa a la toma de tierra, mientras que el **servo** de 360º del kit se conectó de la siguiente manera: 
- El cable negro representa la toma de tierra (en el esquemático representa el marrón).
- El cable rojo representa la alimentación a 5V.
- El cable blanco representa el pin digital, en nuestro caso, el pin digital 7 (en el esquemático representa el naranja).

El esquemático es el siguiente mostrado a continuación:
![](https://github.com/urjc-docencia-sensores-actuadores/p7-humedad-manuelma14/blob/main/esquematicos/extra.png)

El programa lee continuamente el **sensor de humedad** mediante la entrada analógica **A2** y actualiza los **LEDs, el zumbador y el servo** según el nivel de humedad del suelo, **imitando un sistema de riego automático**. Cuando el valor medido supera el **UMBRAL_SECO**, se enciende el **LED rojo** y se activa el **zumbador**, indicando que el suelo está muy seco. En este momento, el **servo**, que funciona como una **compuerta**, se mueve para **abrirse**, permitiendo que “caiga el agua” sobre la planta, se mantiene unos segundos en esa posición y luego se **cierra**; la variable `servo_bool` asegura que esta acción solo ocurra una vez. Si el valor está entre **UMBRAL_MEDIO** y **UMBRAL_SECO**, se enciende el **LED amarillo**, se apaga el zumbador y la compuerta permanece **cerrada**. Finalmente, si el valor es menor que **UMBRAL_MEDIO**, se enciende el **LED verde**, el zumbador permanece apagado y la compuerta continúa cerrada, señalando que no se requiere riego. 

Se puede consultar el vídeo para un mayor entendimiento del programa. A continuación se muestra el código:

``` c++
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
    Serial.println("Estado: muy seco!, necesita riego");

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
```

### PARTICULARIDADES

Como particularidades del circuito con el sensor de humedad y el servo, se observó que **era importante no mojar los cables** (soló se puede mojar la parte metálica del sensor de humedad). Además, el **servo permanece quieto** en `servo.write(90)`, lo que puede ser confuso. **No es necesario definir los pines analógicos** en el código, ya que Arduino los reconoce automáticamente al usarlos con `analogRead()`, pero nosostros los hemos definido para una mayor claridad visual del código.

Como funcionalidad extra se programó que, cuando el suelo está muy seco, el **zumbador se active**, el **servo abra la compuerta de riego** y se encienda el **LED rojo**, indicando que se está “regando” la planta. Si el nivel de humedad es intermedio, se enciende el **LED amarillo** y el zumbador permanece apagado, mientras que el servo permanece en reposo. Finalmente, si el suelo está húmedo, se enciende el **LED verde**, el zumbador permanece apagado y la compuerta continúa cerrada, indicando que no se requiere riego.
