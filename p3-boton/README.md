# **PRÁCTICA 3 - USO DE INTERRUPCIONES PARA LEER VALORES DE UN BOTÓN**

## AUTORES:
Manuel Martínez Arranz, Claudia Morales Rojas

## OBJETIVOS:
El objetivo principal de la práctica es comprender el **funcionamiento básico de los botones**, detectar cuando se pulsa el botón, así como la **generación y manejo de eventos asíncronos** mediante el **uso de interrupciones**. Además, se profundizará en el rebote de los botones y cómo evitarlo, tanto en **software** como **hardware**, mediante **técnicas antirrebote**.

## RESUMEN:
En esta práctica se trabaja con **interrupciones externas en Arduino** aplicadas al control de botones, profundizando en cómo estas permiten detectar **eventos asíncronos** sin sobrecargar el bucle principal (*loop*). A través de distintos ejercicios se exploran lecturas digitales, antirrebotes por hardware y software, y la gestión simultánea de múltiples entradas para controlar un LED RGB.
### CONFIGURACIÓN DE PINES PARA EL MANEJO DE EVENTOS
Hasta el momento, habíamos trabajado con pines con configuración de salida (OUTPUT), en esta prática introduciremos los **pines de entrada (INPUT)**, que oscilará entre los valores HIGH y LOW si no está conectado a nada, por lo que deberemos leer el pin en el **momento adecuado para distinguir entre la señal real y la oscilación natural**. Para solucionar este problema fijaremos un valor al pin mientras no se recibe una señal mediante **resistencias *pull-up* o *pull-down***.

Concretamente, usaremos una **resistencia *pull-up***, que se conectará entre el pin y la alimentación a 5V, haciendo que el pin permanezca en **HIGH** hasta que la **señal externa** (en nuestro caso la pulsación) lo lleve a LOW al conectarlo a tierra. 

Una resistencia *pull-down* funciona de manera inversa, se conecta entre el pin y tierra (GND), haciendo que el pin permanezca en **LOW** hasta que la **señal externa** lo lleve a HIGH al conectarlo a la alimentación positiva (5V).

En nuestro caso, la resistencia que usaremos será una **resistencia de 10k ohmios**.

Si no usasemos resistencias *pull-up* o *pull-down* el pin quedaría **flotante**, por lo que podría leer HIGH o LOW de manera **aleatoria**.

Los pines digitales de Arduino cuentan con una resistencia *pull-up* interna de 20k ohmios, que se activa mediante software con ***pinMode(pin, INPUT_PULLUP)***.

### MANEJO DE EVENTOS
Para más claridad visual, usaremos una resistencia *pull-up* externa. Muchos microcontroladores incluyen soporte para interrupciones; cuando se pulsa un botón, podemos interrumpir el flujo del programa para ejecutar una función especial conocida como **rutina de servicio de interrupcion o ISR**. En Arduino se usa la función attachInterrupt en void setup():
``` c++
void setup(){
attachInterrupt(digitalPinToInterrupt(pin),ISR,mode); 
}
```
1. En Arduino Mega los pines que soportan interrupciones son: **2, 3, 18, 19, 20 y 21**.
2. ISR representa el nombre de la función que deberá ser del tipo void y no acepta parámetros.
3. Mode define el tipo de evento: RISING (flanco de subida), FALLING (flanco de bajada), LOW (nivel bajo), CHANGE (cambio de alto a bajo o de bajo a alto).

Veremos más detalladamente la implementación de esta función en el **ejercicio 1**.

### REBOTES EN EL PULSADOR
#### 1. Antirrebote por software
Realizaremos un método que nos permita detectar el tiempo transcurrido entre dos pulsaciones, definiendo así una *zona muerta*. En el vídeo del primer ejercicio podemos observar claramente este caso, ya que implementamos una diferencia de tiempo de 5 segundos (aunque más tarde cambiaremos este valor a 5 ms), por lo que si entre dos pulsaciones de botón no había un tiempo superior a 5 segundos el programa no lee la entrada.
#### 2. Antirrebote por hardware
Este método es más “complicado” que el anterior, ya que es necesario usar un condensador en serie con una resistencia que suaviza los rebotes mediante la carga y descarga del condensador. Veremos el montaje en los esquemáticos que se mostrarán proximamente.

La constante de tiempo se obtiene de multiplicar el valor de la resistencia por la del condensador, obteniendo un valor de 1ms. 

En nuestro caso, combinaremos ambos métodos.

## EJERCICIOS:
### EJERCICIO 1
En este primer ejercicio se busca entender el **flujo completo del uso de interrupciones con botones** y cómo aplicar **métodos antirrebote combinados** (*hardware* y *software*) para garantizar lecturas estables.

El objetivo principal es observar cómo una **interrupción** puede detectar la pulsación de un botón **sin necesidad de mantener un bucle de lectura continua**, y cómo filtrar los rebotes *naturales* de los pulsadores mediante un **circuito RC** y una *zona muerta* (*delay* por *software*).

El montaje emplea una **resistencia *pull-up* externa** y una interrupción que se dispara en el **flanco de bajada (FALLING)**. Cada vez que se detecta una pulsación válida, tras superar el filtro antirrebote, se incrementa un contador que se muestra por consola.

Para lograrlo, combinaremos ambos métodos antirrebote, hardware y software: montaremos el circuito RC en serie e implementaremos la función *attachInterrupt*. Como se ha mencionado anteriormente, el condensador filtra la entrada de forma eficaz, por lo que en el vídeo de demostración solo se mostrará la **interrupción por software**, configurada inicialmente con una diferencia de 5 segundos para mayor claridad (aunque en la práctica real se utilizará un valor de **5 ms**).
A continuación se muestra el código y el esquemático correspondiente (Figura 1):
``` c++
// boton_interrupciones_antirrebotes.ino
const byte botonPin = 2;
volatile bool pulsado = false;
int contador = 0;
unsigned long ultimoTiempo = 0;
void setup(){
 Serial.begin(9600);
 pinMode(botonPin, INPUT);
 attachInterrupt(digitalPinToInterrupt(botonPin), interrupcionBoton, FALLING); // explicado anteriormente en el resumen
}
void loop(){
 if(digitalRead(botonPin)==LOW){ // código propio del fichero boton_interrupciones.ino
   //llamamos a interrupción
   if(pulsado){ //considera el true
     contador++;
     Serial.println(contador);
     pulsado = false; // Reset estado del boton
   }
 }
}
// Funcion llamada por la interrupcion software
void interrupcionBoton() {
 unsigned long tiempoActual = millis();
 if (tiempoActual - ultimoTiempo > 5) { // Anti-rebote: 5ms
   pulsado = true;
   ultimoTiempo = tiempoActual;
 }
}
```
![Figura 1](https://github.com/urjc-docencia-sensores-actuadores/p3-boton-manuelma14/blob/main/esquematicos/esquematico-boton_interrupciones_antirrebotes.png)

### EJERCICIO 2
En este segundo ejercicio se amplía la práctica con un doble sistema de entrada, utilizando dos botones independientes para controlar un LED RGB de ánodo común (cada botón encenderá un LED y se apagará al soltar dicho botón).

El propósito es comprender cómo manejar múltiples interrupciones o lecturas digitales simultáneamente y cómo asignar funciones diferenciadas a cada pulsador.

Para comenzar, implementaremos el control básico de los dos botones de forma secuencial y sin interrupciones, trabajando únicamente con lectura directa de pines. Posteriormente, se evolucionará hacia una versión con interrupciones y otra con antirrebotes combinados.
#### 2.1. doble_boton_simple.ino
En esta primera variante del segundo ejercicio se busca extender el uso de entradas digitales para manejar **dos botones independientes** y controlar con ellos un LED RGB de **ánodo común**.

A diferencia del primer ejercicio, en este caso **no** se utilizan interrupciones, sino que el programa se basa en la lectura secuencial del estado de los pines dentro del bucle principal (*loop()*), lo que permite comprender el comportamiento básico de detección sin eventos asíncronos.

Como hemos mencionado anteriormente, será necesario implementar una resistencia *pull-up* de 10 k ohmios para asegurar el correcto funcionamiento de los botones y evitar lecturas flotantes. Este circuito servirá como base para las versiones posteriores con interrupciones y antirrebote, permitiendo comparar su comportamiento.
##### FUNCIONALIDAD EXTRA:
Además, este ejercicio incorpora una funcionalidad extra que mejora la interacción con el usuario: se implementará mediante código una detección de doble pulsación en cada botón. Cuando un botón se pulsa dos veces seguidas, el LED correspondiente se mantiene encendido de forma continua (modo fijo). Con una tercera pulsación consecutiva, el color se desfija y vuelve al modo normal, donde el LED solo permanece encendido mientras el botón se mantiene presionado.

Para que el sistema detecte correctamente estas secuencias, las pulsaciones deben ser consecutivas en el mismo botón: si se pulsa otro botón entre medias, la secuencia se reinicia.

A continuación se muestra el código y el esquemático correspondiente (Figura 2):
``` c++
const byte botonpin1 = 2;
const byte botonpin2 = 3;
const int greenPin = 11;
const int bluePin = 10;
volatile bool pulsado1 = false; //para gestionar si se ha pulsado o no el botón 1
volatile bool pulsado2 = false; //lo mismo pero con el dos
int contador1 = 0; //incrementa con cada vez que se pulse el botón 1
int contador2 = 0; //lo mismo pero con el dos
bool fijoAzul = false; //variable para saber si ha pulsado 2 veces seguidas
bool fijoVerde = false;

void setup() { 
  //definimos los botones como input
  pinMode(botonpin1, INPUT); 
  pinMode(botonpin2, INPUT);

  //inicializamos pulsado1 y pulsado2 según el estado inicial de los pines (para que no se imprima 1 1 sin pulsar al principio)
  pulsado1 = (digitalRead(botonpin1) == HIGH);
  pulsado2 = (digitalRead(botonpin2) == HIGH);
  
  //y el led rgb como output (que serán controlados por los botones)
  pinMode(greenPin, OUTPUT);
  digitalWrite(greenPin, HIGH);//para que inicien todos apagados
  pinMode(bluePin, OUTPUT); 
  digitalWrite(bluePin, HIGH); 
  
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  Serial.println("Para encender el LED azul pulse el botón 1, para encender el LED verde, el botón 2 \nPara mantener fijo un color pulse dos veces consecutivas el mismo botón"); 
}

//funciones para encender o apagar cada LED (se enciende y apaga así porque es de ánodo común)
void encenderColor(int pin){
   digitalWrite(pin, LOW);
}
void apagarColor(int pin){
   digitalWrite(pin, HIGH);
}

//función principal
void loop() {
  //para que se pueda saber en que estado se encuentra cada botón
  bool estado1 = digitalRead(botonpin1); //para saber en que estado se encuentra
  bool estado2 = digitalRead(botonpin2);
  
  //para el botón1
  //si se ha pulsado el botón
  if(estado1 == LOW){
    if(!pulsado1){//lo mismo que decir pulsado == false 
      pulsado1=true;//marca que ya fue pulsado (para que cuente una única vez por pulsación)

      //para saber si se tiene que fijar o no
      contador1++; 
      contador2=0;
      
      // activamos o desactivamos modo fijo en la 2da y 3ra pulsación
      if (contador1 == 2){
        fijoAzul = true;
        Serial.println("LED Azul modo fijo ACTIVADO");
      } 
      else if (contador1 == 3){
        fijoAzul = false;
        Serial.println("LED Azul modo fijo DESACTIVADO");
        contador1 = 0; // reinicia secuencia
      }

      //si no está fijo, que se encienda mientras se pulse
      if(!fijoAzul){
        encenderColor(bluePin);
      }
      else{
        encenderColor(bluePin); // se mantiene encendido fijo
      }
    }
  }
  if(estado1 == HIGH && pulsado1){ //se soltó el botón
    pulsado1 = false; //marca que ya no está pulsado
    //si no está fijo,apagar al soltar
    if(!fijoAzul){
        apagarColor(bluePin);
     }
  }
  
 
  //lo mismo para el botón 2 
   if(estado2 == LOW){
    if(!pulsado2){ 
      pulsado2=true;
      contador2++; 
      contador1=0;
      
      if (contador2 == 2){
        fijoVerde = true;
        Serial.println("LED Verde modo fijo ACTIVADO");
      } 
      else if (contador2 == 3){
        fijoVerde = false;
        Serial.println("LED Verde modo fijo DESACTIVADO");
        contador2 = 0; 
      }
    
      if (!fijoVerde){
        encenderColor(greenPin);
      }
      else{
        encenderColor(greenPin);
      }
    }
  }
  
  if(estado2 == HIGH && pulsado2){ //se soltó el botón
    pulsado2 = false; //marca que ya no está pulsado
    if(!fijoVerde){
        apagarColor(greenPin);
     }
  }

  delay(50); //pequeño antirrebote
}
```
![Figura 2](https://github.com/urjc-docencia-sensores-actuadores/p3-boton-manuelma14/blob/main/esquematicos/esquematico-doble_boton_simple-%26-doble_boton_interrupcion.png)

#### 2.2. doble_boton_interrupcion.ino
Se reutiliza el montaje anterior pero reemplazando la lectura directa de pines por **interrupciones asociadas a cada botón**.

Con esto se pretende liberar el flujo principal del programa (*loop*) del trabajo de supervisión constante de los botones, dejando que las **rutinas de servicio de interrupción (ISR)** notifiquen los eventos.

Se mantiene el comportamiento de doble pulsación que activa o desactiva el modo fijo del LED, pero ahora las pulsaciones son detectadas de manera asíncrona.

A continuación se muestra el código y el esquemático correspondiente (Figura 3):
``` c++
const byte botonpin1 = 2;
const byte botonpin2 = 3;
const int greenPin = 11;
const int bluePin = 10;
volatile bool pulsado1 = false; //para gestionar si se ha pulsado o no el botón 1
volatile bool pulsado2 = false; //lo mismo pero con el dos
int contador1 = 0; //incrementa con cada vez que se pulse el botón 1
int contador2 = 0; //lo mismo pero con el dos
bool fijoAzul = false; //variable para saber si ha pulsado 2 veces seguidas
bool fijoVerde = false;

void setup() { 
  //definimos los botones como input
  pinMode(botonpin1, INPUT); 
  pinMode(botonpin2, INPUT);

  //definimos las interrupciones
  attachInterrupt(digitalPinToInterrupt(botonpin1), interrupcionBoton1, FALLING); //se dispara cuando la señal del pin cambia de high a low
  attachInterrupt(digitalPinToInterrupt(botonpin2), interrupcionBoton2, FALLING);
  
  //y el led rgb como output (que serán controlados por los botones)
  pinMode(greenPin, OUTPUT);
  digitalWrite(greenPin, HIGH); //para que inicien todos apagados
  pinMode(bluePin, OUTPUT); 
  digitalWrite(bluePin, HIGH); 
  
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  Serial.println("Para encender el LED azul pulse el botón 1, para encender el LED verde, el botón 2 \nPara mantener fijo un color pulse dos veces consecutivas el mismo botón"); 
}

//funciones para encender o apagar cada LED
void encenderColor(int pin){
   digitalWrite(pin, LOW);
}
void apagarColor(int pin){
   digitalWrite(pin, HIGH);
}

//función principal
void loop() {
  //para que se pueda saber en que estado se encuentra cada botón
  bool estado1 = digitalRead(botonpin1); //para saber en que estado anterior se encontraba y comparar
  bool estado2 = digitalRead(botonpin2);
  
  //para el botón1
  //si se ha pulsado el botón
    if(pulsado1){//lo mismo que decir pulsado == true 
      pulsado1=false;//marca que ya fue pulsado (para que cuente una única vez por pulsación)
      contador1++; 
      contador2=0;
      
      // activamos o desactivamos modo fijo en la 2da y 3ra pulsación
      if (contador1 == 2){
        fijoAzul = true;
        Serial.println("LED Azul modo fijo ACTIVADO");
      } 
      else if (contador1 == 3){
        fijoAzul = false;
        Serial.println("LED Azul modo fijo DESACTIVADO");
        contador1 = 0; //reinicia secuencia
      }

      if (!fijoAzul){ //encendido temporal
        encenderColor(bluePin); 
      }
      else{ //encendido fijo
        encenderColor(bluePin);          
      }
    }
    
    //apagado temporal al soltar
    if (estado1==LOW && !fijoAzul){
      encenderColor(bluePin);
    }
    else if (!fijoAzul){
      apagarColor(bluePin);
    }
 
  //lo mismo para el botón 2 
    if(pulsado2){ 
      pulsado2=false;
      contador2++; 
      contador1=0;
      
      if (contador2 == 2){
        fijoVerde = true;
        Serial.println("LED Verde modo fijo ACTIVADO");
      } 
      else if (contador2 == 3){
        fijoVerde = false;
        Serial.println("LED Verde modo fijo DESACTIVADO");
        contador2 = 0; 
      }

      if (!fijoVerde){
        encenderColor(greenPin); 
      }
      else{
        encenderColor(greenPin);            
      }
    }
    
    if (estado2==LOW && !fijoVerde){
      encenderColor(greenPin);
    }
    else if (!fijoVerde){
      apagarColor(greenPin);
    }
}

//funciones interrupción
void interrupcionBoton1(){
  pulsado1 = true;  //solo marcar que hubo pulsación
}
void interrupcionBoton2(){
  pulsado2 = true;  //lo mismo
}
```
![Figura 3](https://github.com/urjc-docencia-sensores-actuadores/p3-boton-manuelma14/blob/main/esquematicos/esquematico-doble_boton_simple-%26-doble_boton_interrupcion.png)

#### 2.3. doble_boton_interrupcion_antirrebotes.ino
En el último ejercicio se combina el uso de interrupciones con métodos antirrebote tanto hardware como software.

El circuito RC suaviza los rebotes del botón, mientras que el control temporal mediante ***millis()*** evita múltiples detecciones consecutivas en menos de 5 ms.

A continuación se muestra el código y el esquemático correspondiente (Figura 4):
``` c++
const byte botonpin1 = 2;
const byte botonpin2 = 3;
const int greenPin = 11;
const int bluePin = 10;
volatile bool pulsado1 = false; //para gestionar si se ha pulsado o no el botón 1
volatile bool pulsado2 = false; //lo mismo pero con el dos
int contador1 = 0; //incrementa con cada vez que se pulse el botón 1
int contador2 = 0; //lo mismo pero con el dos
bool fijoAzul = false; //variable para saber si ha pulsado 2 veces seguidas
bool fijoVerde = false;
unsigned long ultimoTiempo1 = 0; //desde la pulsación
unsigned long ultimoTiempo2 = 0;

void setup() { 
  //definimos los botones como input
  pinMode(botonpin1, INPUT); 
  pinMode(botonpin2, INPUT);

  //definimos las interrupciones
  attachInterrupt(digitalPinToInterrupt(botonpin1), interrupcionBoton1, FALLING); //se dispara cuando la señal del pin cambia de high a low
  attachInterrupt(digitalPinToInterrupt(botonpin2), interrupcionBoton2, FALLING);
  
  //y el led rgb como output (que serán controlados por los botones)
  pinMode(greenPin, OUTPUT);
  digitalWrite(greenPin, HIGH); //para que inicien todos apagados
  pinMode(bluePin, OUTPUT); 
  digitalWrite(bluePin, HIGH); 
  
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  Serial.println("Para encender el LED azul pulse el botón 1, para encender el LED verde, el botón 2 \nPara mantener fijo un color pulse dos veces consecutivas el mismo botón"); 
}

//funciones para encender o apagar cada LED
void encenderColor(int pin){
   digitalWrite(pin, LOW);
}
void apagarColor(int pin){
   digitalWrite(pin, HIGH);
}

//función principal
void loop() {
  //para que se pueda saber en que estado se encuentra cada botón
  bool estado1 = digitalRead(botonpin1); //para saber en que estado anterior se encontraba y comparar
  bool estado2 = digitalRead(botonpin2);
  
  //para el botón1
  //si se ha pulsado el botón
    if(pulsado1){//lo mismo que decir pulsado == true 
      pulsado1=false;//marca que ya fue pulsado (para que cuente una única vez por pulsación)
      contador1++; 
      contador2=0;
      
      // activamos o desactivamos modo fijo en la 2da y 3ra pulsación
      if (contador1 == 2){
        fijoAzul = true;
        Serial.println("LED Azul modo fijo ACTIVADO");
      } 
      else if (contador1 == 3){
        fijoAzul = false;
        Serial.println("LED Azul modo fijo DESACTIVADO");
        contador1 = 0; //reinicia secuencia
      }

      if (!fijoAzul){ //encendido temporal
        encenderColor(bluePin); 
      }
      else{ //encendido fijo
        encenderColor(bluePin);          
      }
    }
    
    //apagado temporal al soltar
    if (estado1==LOW && !fijoAzul){
      encenderColor(bluePin);
    }
    else if (!fijoAzul){
      apagarColor(bluePin);
    }
 
  //lo mismo para el botón 2 
    if(pulsado2){ 
      pulsado2=false;
      contador2++; 
      contador1=0;
      
      if (contador2 == 2){
        fijoVerde = true;
        Serial.println("LED Verde modo fijo ACTIVADO");
      } 
      else if (contador2 == 3){
        fijoVerde = false;
        Serial.println("LED Verde modo fijo DESACTIVADO");
        contador2 = 0; 
      }

      if (!fijoVerde){
        encenderColor(greenPin); 
      }
      else{
        encenderColor(greenPin);            
      }
    }
    
    if (estado2==LOW && !fijoVerde){
      encenderColor(greenPin);
    }
    else if (!fijoVerde){
      apagarColor(greenPin);
    }
}

//funciones interrupción que se ejecutan automáticamente cuando se detecta un flanco FALLING en el botón
void interrupcionBoton1(){
  unsigned long tiempoActual1 = millis(); //guardamos el tiempo desde que se encendió el arduino
  if (tiempoActual1 - ultimoTiempo1 > 5) { //antirrebote 5ms, evita que se cuenten múltiples pulsaciones por el rebote del botón 
   pulsado1 = true;
   ultimoTiempo1 = tiempoActual1; //guardamos este tiempo como la última pulsación registrada
 }
}
void interrupcionBoton2(){ //lo mismo
 unsigned long tiempoActual2 = millis();
 if (tiempoActual2 - ultimoTiempo2 > 5) { 
   pulsado2 = true;
   ultimoTiempo2 = tiempoActual2;
 }
}
```
![Figura 4](https://github.com/urjc-docencia-sensores-actuadores/p3-boton-manuelma14/blob/main/esquematicos/esquematico-doble_boton_interrupcion_antirrebotes.png)

### PARTICULARIDADES:
Durante las pruebas iniciales, al utilizar la condición principal estado1 == HIGH, el LED RGB de ánodo común se encendía con nivel alto, lo cual es incorrecto, ya que este tipo de LED se activa con nivel bajo. Esto ocurría porque el ánodo común se encuentra conectado a 5V y los cátodos se controlan desde el microcontrolador: por tanto, aplicar un LOW permite el paso de corriente y enciende el color correspondiente. Al invertir la lógica a estado1 == LOW, el funcionamiento se ajustó al comportamiento esperado.

Por otra parte, al conectar tanto los botones como el LED a la misma fuente de 5V, solo funcionaba el componente más próximo a la línea de alimentación. Este problema se debía a caídas de tensión y posibles interferencias entre las corrientes de ambos circuitos. La solución fue alimentar los botones y el LED desde fuentes de 5V separadas, lo que estabilizó las señales y permitió un funcionamiento correcto.

Como funcionalidad adicional, se implementó un sistema de doble pulsación que permite fijar el color del LED: tras dos clics consecutivos, el color queda fijo, y con el siguiente clic se desactiva el modo fijo. Al realizar otro clic posterior, el color vuelve a fijarse nuevamente, repitiendo así el ciclo de activación y desactivación. Para que se fijen deben ser obligatoriamente consecutivos los clicks, si se pusa un botón, luego otro, y de nuevo el anterior, no se fija.
