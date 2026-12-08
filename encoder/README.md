# PRÁCTICA 4: CONSTRUCCIÓN DE UN ENCODER USANDO UN SENSOR ÓPTICO

## AUTORES:
Manuel Martínez Arranz, Claudia Morales Rojas

## OBJETIVOS:
El objetivo de la práctica es comprender el funcionamiento del optointerruptor, identificando las conexiones correspondientes en cada una de sus patillas, y utilizarlo para construir un encoder capaz de medir la velocidad angular, en revoluciones por minuto (rpm). Para ello, se empleó un disco con orificios acoplado de forma casera a un bastoncillo, permitiendo hacerlo girar y así verificar el correcto desempeño del sistema.

## RESUMEN:
En primer lugar, se seleccionaron los materiales necesarios para la práctica: la placa y el protoboard como componentes principales, junto con cables de doble extremo para realizar las conexiones. Además, se utilizaron cuatro resistencias calculadas según los requerimientos de cada componente, un LED y un botón, estos dos últimos destinados a añadir una funcionalidad extra al circuito.

En el optointerruptor, la flecha grabada en la parte superior indica la dirección del flujo de corriente del LED emisor infrarrojo, es decir, desde el ánodo (+) hacia el cátodo (–). Por tanto, la patilla hacia la que apunta la flecha corresponde al ánodo, que se conecta a +5V mediante una resistencia de 330 Ω, mientras que la patilla opuesta a la flecha es el cátodo, conectado a GND. En el lado del fototransistor, la patilla con punto corresponde al colector, que se conecta simultáneamente al pin digital 2 de la placa y a una resistencia de 10 kΩ hacia +5V (funcionando como resistencia pull-up). La patilla sin marca es el emisor, conectado directamente a GND.

![](https://github.com/urjc-docencia-sensores-actuadores/p4-encoder-manuelma14/blob/main/esquematicos/esquematico-optointerruptor-solo.png)

Una vez quedó el circuito montado, se escribieron los programas para que cumpliesen el objetivo.

La práctica consiste en calcular la velocidad de giro en revoluciones por minuto (rpm) de un disco con cuatro ranuras usando un optointerruptor. Este sensor detecta el paso de cada ranura porque el haz de luz pasa de estar bloqueado a dejarse ver por el receptor, generando un cambio que el Arduino cuenta como una detección.

Sabemos que cada cuatro detecciones equivalen a una vuelta completa del disco. En el código, el pin 2 está configurado como entrada y tiene una interrupción que llama a la función `contarPulso()` cada vez que ocurre una detección, sumando uno al contador y evitando errores con un pequeño retardo de 5 ms. A los 10 segundos, se ejecuta la función `calculo_rpm()`, que calcula las rpm dividiendo los pulsos entre cuatro (para obtener las vueltas) y multiplicando por 6 (60/10) para pasarlo a minutos. Al final, el programa muestra por el monitor serial cuántos pulsos ha contado y la velocidad del disco en rpm.

``` c++

const int collector = 2; //pin del collector
int contador = 0; //cada vez que pasa por una ranura
unsigned long ultimoTiempo = 0;
unsigned long t = 10000; //cada 10 segundos
bool yaCalculado = false;//variable para que no se meta dos veces en el calculo

void setup() { 
  //definimos el collector como input
  pinMode(collector, INPUT); 
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  //Serial.println("Comenzamos"); 
  attachInterrupt(digitalPinToInterrupt(collector), contarPulso, FALLING);
}

//función principal
void loop() {
  unsigned long tiempo=millis(); //que se guarde el tiempo que lleva el programa funcionando 
  //!yaCalculado --> para que no se imprima dos veces (porque el loop se repite cada tan poco siempre que se ejecuta 2 veces en un mismo tiempo
  //tiempo>=t --> por si el loop pasa de 9999 a 10001 y no se ajecuta en exactamente 10000
  if (!yaCalculado && tiempo>=t) { //si han pasado 10 segundos y aún no ha entrado al loop 
    calculo_rpm();
    yaCalculado = true;//ya se ejecutó
  }
}

void calculo_rpm(){
  const float N = 4.0;  //número de ranuras del disco
  float rpm = (contador / N) * (60.0 / 10.0);  // rpm = (vueltas / tiempo_minutos) que calcule el rpm 
  Serial.print("Pulsos: ");
  Serial.println(contador);
  Serial.print("Velocidad: ");
  Serial.print(rpm);
  Serial.println(" rpm");
}

void contarPulso(){ //función que desprecie todo lo que no son pulsos (antirrebote)
  unsigned long tiempoActual = millis(); 
 if (tiempoActual - ultimoTiempo > 5) { // Anti-rebote: 5ms
   contador++;
   ultimoTiempo = tiempoActual;
 }
}
```

Una vez finalizado el código principal, se decidió añadir una funcionalidad extra la cual mejora el sistema anterior añadiendo un botón para controlar el inicio y fin de la medición, y un LED indicador para señalar visualmente cuándo el sistema está midiendo.

El botón se conectó de la siguiente forma: una de sus patillas (la inferior izquierda) se colocó posterior a la conexión con los +5V y a la resistencia pull-up de 10 kΩ. En el otro lado del botón, la patilla izquierda se conectó al pin digital 3 y la derecha al GND. De este modo, cuando el botón no se pulsa, la resistencia de 10 kΩ mantiene el pin en estado HIGH, y al presionarlo, el circuito se cierra hacia GND, llevando el pin a LOW. Esta configuración se conoce como pull-up y permite al Arduino detectar con claridad cuándo el botón está siendo presionado, evitando lecturas erróneas por fluctuaciones o ruido eléctrico.

Además, se integró un LED rojo para confirmar visualmente la pulsación del botón. El LED se conectó con su ánodo al pin digital 9 y su cátodo al GND a través de una resistencia de 220 Ω, la cual limita la corriente para proteger el LED de posibles daños. De esta forma, el programa puede encender el LED cada vez que el botón sea presionado, funcionando como un indicador visual de que la entrada está siendo correctamente detectada.

![](https://github.com/urjc-docencia-sensores-actuadores/p4-encoder-manuelma14/blob/main/esquematicos/esquematico-funcionalidad-extra.png)

Respecto al código, el sensor óptico sigue detectando el paso de las ranuras del disco, generando un pulso cada vez que el haz de luz se interrumpe. Cada cuatro detecciones, siguen equivaliendo a una vuelta completa. En este nuevo código, el pin 2 se mantiene conectado al sensor, el pin 3 se usa para el botón y el pin 9 para el LED.

El programa funciona de la siguiente manera: cuando se presiona el botón, el LED se enciende, el contador de pulsos se reinicia, se guarda el tiempo de inicio y comienza la medición activando la variable "midiendo". La interrupción sigue activa todo el tiempo, pero solo cuenta pulsos si "midiendo" está en verdadero, lo que evita errores mientras no se está midiendo. Al soltar el botón, el LED se apaga, se guarda el tiempo de fin y se llama a la función `calculo_rpm()`, que calcula la velocidad de giro.

Esta función determina el tiempo total de medición en segundos, convierte los pulsos en vueltas dividiendo entre cuatro (ya que el disco tiene cuatro ranuras) y calcula las rpm dividiendo las vueltas entre el tiempo medido y multiplicando el resultado por 60, para convertirlo a minutos. Luego, muestra por el monitor serial los pulsos contados, el tiempo de medición y la velocidad promedio del disco en revoluciones por minuto. Además, para evitar rebotes eléctricos y asegurar lecturas más precisas, se mantiene un retardo de 5 ms dentro de la función `contarPulso()`. 

``` c++
const int pinBoton = 3; // Pin del botón de medición
const int pinLED = 9; // Pin del LED indicador
const int collector = 2; // Pin del sensor óptico (colector)
// Variables de estado y medición
int contador = 0; // Cuenta de pulsos del sensor
unsigned long ultimoTiempo = 0; // Para el antirrebote
unsigned long tiempoInicio = 0; // Momento en que se inicia la medición
unsigned long tiempoFin = 0; // Momento en que finaliza la medición
bool midiendo = false; // Controla si estamos en proceso de medición

void setup() {
  // Configuración de pines
  pinMode(pinBoton, INPUT); // Botón como entrada
  pinMode(pinLED, OUTPUT); // LED como salida
  pinMode(collector, INPUT); // Sensor como entrada
  // Inicialización comunicación serial
  Serial.begin(9600);
  Serial.println("Sistema de medición RPM iniciado");  
  // Configuración de la interrupción - UNA SOLA VEZ al inicio
  // La interrupción está siempre activa pero solo cuenta cuando midiendo = true
  attachInterrupt(digitalPinToInterrupt(collector), contarPulso, FALLING);
}

void loop() {
  int estadoBoton = digitalRead(pinBoton); // Lectura del estado del botón
  // DETECCIÓN: BOTÓN PRESIONADO (inicio medición)
  if (estadoBoton == LOW && !midiendo) {
    digitalWrite(pinLED, HIGH); // Encender LED indicador
    contador = 0; // Reiniciar contador de pulsos
    tiempoInicio = millis(); // Capturar tiempo de inicio
    midiendo = true; // Activar bandera de medición
    Serial.println("Midiendo RPM...");
  }
  // DETECCIÓN: BOTÓN LIBERADO (fin medición)
  if (estadoBoton == HIGH && midiendo) {
    digitalWrite(pinLED, LOW); // Apagar LED indicador
    tiempoFin = millis(); // Capturar tiempo de finalización
    calculo_rpm(tiempoInicio, tiempoFin, contador); // Calcular y mostrar RPM
    midiendo = false; // Desactivar bandera de medición
  }
}

void calculo_rpm(unsigned long inicio, unsigned long fin, int pulsos) {
  const float N = 4.0; // Número de ranuras   
  // Calcular duración de la medición en segundos
  float tiempoSegundos = (fin - inicio) / 1000.0;
  if (tiempoSegundos <= 0) tiempoSegundos = 0.001; // Evitar división por cero
  // Cálculos intermedios
  float vueltas = pulsos / N; // Convertir pulsos a vueltas completas
  float rpm = (vueltas / tiempoSegundos) * 60.0; // Calcular RPM
  // Mostrar resultados por puerto serial
  Serial.println("----- RESULTADO -----");
  Serial.print("Pulsos capturados: ");
  Serial.println(pulsos);
  Serial.print("Tiempo de medición: ");
  Serial.print(tiempoSegundos);
  Serial.println(" s");
  Serial.print("Velocidad promedio: ");
  Serial.print(rpm);
  Serial.println(" RPM");
  Serial.println("---------------------");
}
void contarPulso() {
  // Solo procesar pulsos si estamos en modo medición activo
  if (midiendo) {
    // Filtro antirrebote por software
    unsigned long tiempoActual = millis();
    if (tiempoActual - ultimoTiempo > 5) { // Misma estructura práctica 3
      contador++; // Incrementar contador de pulsos
      ultimoTiempo = tiempoActual; // Actualizar tiempo del último pulso válido
    }
  }
  // Si no estamos midiendo, la interrupción se ignora
}
```

## PARTICULARIDADES:

Durante la elaboración del código se observó que los resultados se imprimían dos veces en el monitor serial. Posteriormente se descubrió que esto ocurría porque la función `loop()` se ejecuta de manera continua y muy rápida, provocando que la condición de tiempo establecida se cumpliera dos veces en el mismo segundo. Como resultado, la función de cálculo se ejecutaba dos veces, generando una doble impresión de los datos.

Como funcionalidad extra, se implementó un sistema de control mediante un botón y un LED indicador de cuando este está pulsado, que permite iniciar y finalizar la medición manualmente. De esta forma, la impresión de resultados solo ocurre una vez al soltar el botón, evitando repeticiones y logrando un proceso de medición más preciso y controlado.


