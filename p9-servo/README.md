# Práctica 9: Servo

## AUTORES
Manuel Martínez Arranz, Claudia Morales Rojas.

## OBJETIVOS
El objetivo de esta práctica es comprender el funcionamiento de un servo, identificar sus posiciones extremas mediante los pulsos máximo y mínimo en ambos sentidos, calcular su posición y el ángulo correspondiente, y aprender a conectarlo correctamente para su control mediante Arduino.

## RESUMEN
En esta práctica se utilizó un **servo continuo con retroalimentación de posición**, capaz de girar de forma continua en ambos sentidos. Este servo, integra un **sensor de efecto Hall sin contacto** que permite obtener información de la posición del eje mediante una señal de pulsos.

Antes del montaje, se analizaron las **especificaciones técnicas** del servo para comprender su funcionamiento. De ellas se extrajo que el **periodo de la señal de control** es de **20 ms**, y que el **ancho de pulso** determina el sentido de giro, siendo valores aproximados entre **1280 y 1480 µs** los responsables del movimiento. También se identificó el **cable amarillo** como el pin de **retroalimentación de posición** (*feedback*).

La señal de realimentación presenta un **periodo de aproximadamente 1.1 ms (910 Hz)** y un **ciclo de trabajo** comprendido entre **2,9 % y 91,7 %**, lo que permite estimar la posición del eje del servo a partir del ancho del pulso recibido.

El servo se conectó siguiendo el **esquema de conexión** proporcionado: el cable de alimentación a **+5 V**, el de tierra a **GND**, el cable de control a un **pin digital de control** (en nuestro caso al 9), y el cable amarillo de retroalimentación a un pin digital para la lectura de la señal de posición. Todos los ejercicios realizados se relacionan con el siguiente esqumático:
![](https://github.com/urjc-docencia-sensores-actuadores/p9-servo-claudiaamr/blob/main/esquematicos/basico.png)

### EJERCICIO 1
Primero se realizó la calibración del servo para que pudiera girar en ambos sentidos a distintas velocidades. Para ello, se llevaron a cabo varias pruebas enviando diferentes anchos de pulso en microsegundos hasta identificar los valores que producían un giro estable hacia delante, hacia atrás y el estado de parada, ya que estos valores pueden variar ligeramente de un servo a otro.

A continuación, se programó el **control del servo continuo mediante comandos enviados por el puerto serie** (con la lectura de un *string*), verificando el correcto funcionamiento del sistema. Para ello se utilizó la librería `Servo.h`, que permite generar la señal PWM necesaria para controlar el servo desde el **pin digital 9**. En la función `setup()`, el servo se asocia a dicho pin y se inicializa en estado de reposo enviando un pulso de **1500 µs**.

En el bucle `loop()`, el programa comprueba si hay datos disponibles en el puerto serie. Cuando se recibe un comando, este se almacena en la variable `comando` y se compara con distintas opciones. Según el texto recibido, se llaman a las funciones `moverAdelante()`, `moverAtras()` o `pararMotor()`.

Las funciones `moverAdelante()` y `moverAtras()` se encargan de ajustar la **velocidad y el sentido de giro** del servo enviando distintos anchos de pulso en microsegundos, previamente calibrados para movimiento rápido o lento. Por su parte, la función `pararMotor()` envía el pulso central para detener completamente el motor.

```c++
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
```

### EJERCICIO 2
Posteriormente, se implementó una **relación matemática sencilla entre el comando introducido por el usuario y la velocidad del servo**, partiendo de la calibración obtenida en el ejercicio anterior. El usuario envía por el puerto serie un valor comprendido entre **−100 y 100**, donde el **signo** determina el sentido de giro y el **valor absoluto** representa la velocidad deseada de forma proporcional.

El valor introducido se lee desde el monitor serie utilizando `Serial.parseFloat()`, lo que permite trabajar con **números decimales con signo**. Antes de ser utilizado, el comando se **satura** al rango permitido para evitar valores fuera de control. Este comando se interpreta como un porcentaje, que posteriormente se transforma en un ancho de pulso mediante una fórmula que tiene en cuenta la **zona muerta del servo**, asociada al estado de parada.

La función `calcularPulsoPorcentaje()` se encarga de realizar esta conversión. En su interior, el comando se normaliza y se distinguen tres casos: parada, giro hacia delante y giro hacia atrás. Para los dos sentidos de giro, se calculó el pulso correspondiente usando una **regla de tres** entre los valores mínimo y máximo de cada sentido, de manera que la velocidad del servo aumente de forma proporcional al número que ingresa el usuario, consiguiendo un control continuo y simétrico del servo, donde pequeñas variaciones en el comando producen cambios proporcionales en la velocidad.

```c++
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
```
En el vídeo se puede notar como tras enviar un valor el servo vuelve al valor inicial 0, ya que lee el salto de línea `\n`. En nuestro caso, hemos decicido no eliminar esta limitación porque sirve como una medida de anti-saturación del servo.

### EJERCICIO 3
En este ejercicio se buscó **leer de forma aproximada la posición del servo continuo** utilizando el pin de ***feedback*** (cable amarillo). Para ello, se hace girar el servo a velocidad baja durante un breve periodo y se mide la señal de retroalimentación generada por el sensor de efecto Hall.

Se utilizan las funciones `pulseIn(PIN_FEEDBACK, HIGH)` y `pulseIn(PIN_FEEDBACK, LOW)` para medir cuánto tiempo la señal permanece en **alto** y en **bajo**, y así calcular el **ciclo total de la señal**. A partir de esto, en la función `calculo()` se determina el **duty cycle** (porcentaje de tiempo en alto) y se convierte en un valor de **ángulo aproximado** mediante una regla de tres entre los valores mínimo y máximo de la señal.

El ángulo resultante se limita al rango **0–360°** y se muestra por consola, lo que permite estimar la posición del eje del servo de manera sencilla, aunque de forma aproximada, sin necesidad de un encoder externo.

En el vídeo asociado a este ejercicio se puede observar un giro completo del servo y como varía su ángulo hasta volver a 0 nuevamente.

```c++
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
```

### FUNCIONALIDAD EXTRA
Para la funcionalidad extra se decidió implementar algo sencillo y visual: automatizar el juego del dinosaurio de Google cuando no hay conexión. Para ello se utiliza un **fotoresistor (LDR)**, un sensor analógico que permite leer niveles de luz en un rango de 0 a 1023, junto con un servo que simula la pulsación de la tecla espacio mediante un giro simple. Tras realizar pruebas por ensayo y error, se detectó que el obstáculo aparece cuando el valor leído desciende aproximadamente por debajo de 820, momento en el que el servo actúa. 

Cabe destacar que el servo no pulsa físicamente la tecla espacio, sino que simula dicha acción mediante un movimiento controlado, suficiente para demostrar el concepto y el funcionamiento del sistema de automatización.

A continuación se muestra una imagen del fotoresistor, así como el esquemático del montaje y el código asociado que hacen posible esta automatización.

<img width="292" height="276" alt="image" src="https://github.com/user-attachments/assets/efee419a-7a18-4a78-bc4f-f50664d32cb2" />

![](https://github.com/urjc-docencia-sensores-actuadores/p9-servo-claudiaamr/blob/main/esquematicos/extra.png)

``` c++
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
```

## PARTICULARIDADES
- Usar delays demasiado largos con el servo puede hacer que los ángulos no se calculen correctamente. 
- Se emplearon duty cycles de 3% y 92% para garantizar el rango completo de movimiento y un posicionamiento preciso. Si no se usaran estos valores, el servo no alcanzaría sus posiciones extremas y el control se volvería impreciso.
- Lo mencionado anteriormente de la lectura del carácter `\n`: al enviar por pantalla un valor y pulsar *Enter* se interpreta como el valor `0`.

Como funcionalidad extra, se integró un **fotoresistor** al juego del dinosaurio que salta los distintos obstáculos. Cuando el sensor detecta un obstáculo, el **servo se activa** y se mueve de manera que simula el salto del dinosaurio, generando una respuesta automática.
