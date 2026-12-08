# Práctica 8: Fuerza y presencia

## AUTORES
Manuel Martínez Arranz, Claudia Morales Rojas.

## OBJETIVOS
El objetivo de esta práctica es aprender cómo funciona un sensor de fuerza FSR y un sensor de presencia HC-SR501, entender cómo se conectan y cómo leer sus valores desde Arduino. También vamos a combinarlos para crear un pequeño sistema de iluminación inteligente que solo se active cuando realmente haya una persona.

## RESUMEN
En primer lugar, se comprobará el funcionamiento de ambos sensores de manera sencilla. El esquemático correspondiente es el siguiente:

![](https://github.com/urjc-docencia-sensores-actuadores/p8-fuerza-presencia-claudiaamr/blob/main/esquematicos/sensores-b%C3%A1sico.png)

### SENSOR DE FUERZA
Este sensor cambia su resistencia dependiendo de cuánta presión le hagamos. Como Arduino no mide resistencia directamente, lo conectamos con una resistencia fija de 10 kΩ formando un divisor de tensión. Así podemos leer un valor analógico entre 0 y 1023 en el pin A0.

El código empieza indicando que el sensor está conectado al pin A0 y establece dos valores de referencia para distinguir entre una presión fuerte y una suave. En el `setup()` se activa la comunicación serial, necesaria para mostrar los resultados en el monitor.

En el `loop()`, el programa lee el valor del sensor y lo guarda como un número entre 0 y 1023. Luego compara ese valor con los umbrales: si supera el mayor, se considera una presión fuerte; si solo supera el menor, se interpreta como presión suave; y si no llega a ninguno, se toma como que no hay presión. Según el caso, se imprime un mensaje distinto. Al final, un `delay(700)` hace que la lectura se repita de forma más controlada.

``` c++
// definición de los pines:
const int pinSensor = A0; // entrada analógica: innecesaria
// umbrales de fuerza:
const int UMBRAL_FUERTE  = 700; 
const int UMBRAL_SUAVE = 450;

void setup() {
  // comunicación serial:
  Serial.begin(9600);
}

void loop() {
  int valor = analogRead(pinSensor); // variable en la que se guarda el estado

  if (valor > UMBRAL_FUERTE) { // ESTADO: presionado fuerte
    Serial.println("Estado: presionado fuerte.");
  } 
  else if (valor > UMBRAL_SUAVE) { // ESTADO: presionado suave
    Serial.println("Estado: presionado suave.");
  } 
  else { // ESTADO: sin presionar
    Serial.println("Estado: sin presionar.");
  }
  delay(700);
}
```
### SENSOR DE PRESENCIA
Este sensor detecta cambios en radiación infrarroja. Tiene tres pines: VCC, GND y OUT, que da HIGH cuando hay presencia.
Además incluye dos tornillos y un jumper: Un tornillo regula cuánto tiempo permanece en HIGH (en nuestro caso este tiempo son 5 segundos), y el otro controla la sensibilidad. El jumper cambia entre modo L (solo 1 activación) y modo H (se activa cada vez que detecta algo).

<img width="566" height="356" alt="image" src="https://github.com/user-attachments/assets/2dcfe134-6c83-4558-acd4-1f7328b0e562" />

El código comienza definiendo que el sensor de presencia PIR está conectado al pin digital 7. En el `setup()` se inicia la comunicación serial para mostrar los resultados y se configura el pin del sensor como entrada.

En el `loop()`, se lee el estado del sensor con `digitalRead()`, que devuelve HIGH si detecta presencia y LOW si no. Según el valor leído, se imprime un mensaje indicando si se detectó o no presencia. Finalmente, se incluye un `delay(500)` para espaciar las lecturas y evitar que los mensajes se repitan demasiado rápido.

``` c++
// Pin digital donde está conectado el sensor de presencia HC-SR501
const int sensorPin = 7;   

void setup() {
  Serial.begin(9600);
  //definimos pin como input
  pinMode(sensorPin, INPUT);
}

void loop() {
  int valor = digitalRead(sensorPin); // variable en la que se guarda el valor

  // conidicional en el que en función del estado nos dice
  if (valor == HIGH) {
    Serial.println("Se detectó una presencia");
  } else {
    Serial.println("No hay presencia");
  }
  delay(500); // no sería necesario
}
```
### SISTEMA DE ILUMINACIÓN INTELIGENTE
La idea del sistema es que solo se active el detector de presencia si antes alguien pisa el FSR.
Así evitamos que los animales del jardín activen la luz por la noche.

El funcionamiento es:
- Si el FSR detecta presión (un valor mayor que 100), se activa un temporizador de 30 segundos.
- Durante esos 30 segundos, el PIR va comprobando si hay movimiento.
- Si detecta presencia, encendemos un LED con un efecto de desvanecimiento.
- Cuando todo vuelve a la normalidad, el LED se apaga, y a los 30 segundos para que funcione el PIR se debe pulsar de nuevo el FSR.

![](https://github.com/urjc-docencia-sensores-actuadores/p8-fuerza-presencia-claudiaamr/blob/main/esquematicos/sensores-led.png)

El programa empieza definiendo los pines: el sensor PIR de presencia en el pin digital 7, el sensor de fuerza FSR en el pin analógico A0 y un LED en el pin 10. En el `setup()` se inicia la comunicación serial, se configura el sensor de presencia como entrada, el LED como salida y se apaga el LED al inicio.

En el `loop()`, primero se lee el valor del FSR con `analogRead()`. Si supera 100, se considera que alguien presionó el sensor, evitando activaciones por animales. Cuando esto ocurre, se imprime "PRESIONADO" y durante 30 segundos se comprueba continuamente el sensor de presencia. Si el PIR detecta presencia, se llama a la función `desvanecer()`, que atenúa progresivamente el LED hasta apagarlo. Cada lectura dentro de este ciclo tiene un retraso de 1 segundo.

Si el FSR no supera el umbral, se considera que no hay presión y se imprime "SIN PRESIONAR". Además, se asegura que el LED pueda volver a activarse en la próxima detección. La función `desvanecer()` utiliza un bucle que disminuye el brillo del LED desde 255 hasta 0, con pequeños retardos, generando un efecto de apagado gradual.

``` c++
// Pin digital donde está conectado el sensor de presencia HC-SR501
const int sensorPin = 7; 
// entrada analógica: innecesaria
const int pinSensor = A0; 
// pin del led 
const int pin_led = 10;

void setup() {
  Serial.begin(9600);
  // definimos pin como input
  pinMode(sensorPin, INPUT);
  // definimos led como output
  pinMode(pin_led, OUTPUT);
  // para que comience apagado el led
  digitalWrite(pin_led, LOW);
}

void loop() {
  bool estado_led = false;
  int valor = analogRead(pinSensor); // variable en la que se guarda el estado
  if (valor > 100) { // ESTADO: presionado (así no detecta animales)
    Serial.println("PRESIONADO");
    for(int i=0; i<30; i++){
      int valor = digitalRead(sensorPin);
      Serial.println(valor);
      if(digitalRead(sensorPin)==HIGH){
        desvanecer();
      }
    delay(1000);
    }
  } 
  else { // ESTADO: sin presionar
    Serial.println("SIN PRESIONAR");
    estado_led = false;  // Permite volver a activar en la próxima detección
  }
}
void desvanecer(){
  for(int i = 255; i >= 0; i--){
    analogWrite(pin_led, i);
    delay(10);
  }
}
```
### FUNCIONALIDAD EXTRA
Para la parte extra hicimos una pequeña "melodía" usando un buzzer.
Antes de empezar, el programa nos pide que escribamos “OK” por el monitor serie y cuando lo hacemos comienza a tomar 5 mediciones del FSR.
Luego reproduce una melodía usando esos valores como frecuencias.

![](https://github.com/urjc-docencia-sensores-actuadores/p8-fuerza-presencia-claudiaamr/blob/main/esquematicos/extra.png)

El programa comienza definiendo los pines: el sensor de fuerza FSR en el pin analógico A0 y un buzzer en el pin digital 9. También se declara un array `valores[5]` para almacenar cinco lecturas del sensor.

En el `setup()`, se inicia la comunicación serial para mostrar mensajes en el monitor. Primero se solicita al usuario que escriba "OK" y presione Enter; el programa espera hasta recibir esa entrada antes de continuar. Luego, se leen cinco valores del sensor usando `analogRead()` y se guardan en el array `valores`. Cada lectura se imprime en el monitor serie y se realiza con un retraso de 1 segundo entre ellas. Una vez tomadas todas las medidas, se indica que los valores han sido guardados y que se empezará a reproducir la melodía.

En el `loop()`, se recorre el array `valores` y se reproduce un tono en el buzzer con cada valor como frecuencia, usando la función `tone()`. Cada nota dura 350 milisegundos. Al final de cada ciclo completo hay un retraso de 1 segundo antes de repetir la secuencia, creando así una melodía basada en los valores del sensor.


``` c++
const int sensorPin = A0;   // Sensor de fuerza
const int buzzerPin = 9;    // Buzzer
int valores[5];             // Para guardar las 5 lecturas

void setup() {
  Serial.begin(9600);
  Serial.println("Escribe OK y presiona Enter cuando estés listo para aplicar presión...");

  // Esperar hasta que el usuario escriba algo
  while (Serial.available() == 0) {
    // Espera activa
  }
  String entrada = Serial.readStringUntil('\n');
  Serial.println("¡Listo! Comenzando la lectura de valores...");
  delay(1000);
  // Leer 5 valores del sensor
  for (int i = 0; i < 5; i++) {
    valores[i] = analogRead(sensorPin);

    Serial.print("Valor ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.println(valores[i]);

    delay(1000); // Pequeña pausa antes de la siguiente lectura
  }

  Serial.println("Todos los valores guardados. Reproduciendo melodía...");
}

void loop() {
  // Reproducir melodía basada en los valores
  for (int i = 0; i < 5; i++) {
    tone(buzzerPin, valores[i]);
    delay(350);
  }

  delay(1000); // Pausa antes de repetir
}
```
## PARTICULARIDADES
El sensor FSR necesita sí o sí una resistencia de 10 kΩ para que funcione correctamente como divisor de tensión.
El sensor PIR cambia muchísimo al ajustar sus tornillos, especialmente el del tiempo de activación y su jumper cambia el modo de detección, y esto afecta bastante a cómo se comporta en las pruebas.

Como funcionalidad extra se programó que, cuando el sensor de fuerza detecta una presión fuerte, se guarden cinco lecturas consecutivas y luego se reproduzca una melodía en el buzzer usando esos valores como frecuencia. Si el sensor no está presionado, no se realiza ninguna acción y el buzzer permanece apagado. Cada nota de la melodía se reproduce durante 350 milisegundos, y después de cada ciclo completo hay un pequeño retraso de un segundo antes de repetir la secuencia. De esta manera, el sistema convierte la intensidad de presión aplicada en una secuencia sonora reproducida por el buzzer.

