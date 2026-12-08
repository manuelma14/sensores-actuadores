# PRÁCTICA 6: REED SWITCH

## AUTORES:
Manuel Martínez Arranz, Claudia Morales Rojas

## OBJETIVOS:
El objetivo de la práctica es **comprender el funcionamiento del reed switch como interruptor magnético y utilizarlo para detectar el estado de una puerta (abierta o cerrada)**. Para ello, se diseña un circuito que permita leer su estado mediante la placa y se incorpora un LED como indicador visual (si está encendido, hay un imán cerca del reed switch). 

## RESUMEN:
En esta práctica se construyó un sistema básico de alarma empleando un reed switch. Este componente contiene **dos láminas ferromagnéticas** que permanecen unidas cuando un imán está próximo y se separan al alejarlo, generando así un **cambio en el estado del circuito**. Además, se añadió un LED al circuito para mostrar el estado del sensor. Cuando el **imán se encuentra cerca del reed switch**, el circuito permanece cerrado y el **LED refleja** dicha situación **encendiendose**; cuando el imán se retira, el circuito se abre y el LED se apaga.

Primero se reunieron los elementos necesarios: la placa, el protoboard, cables, resistencias y el reed switch. Para poder leer el estado del interruptor desde la placa se utilizó una resistencia pull-up de 10 KΩ, asegurando una detección correcta tanto cuando el circuito está cerrado como cuando se interrumpe.

**El reed switch se conectó de la siguiente manera**: una de sus patillas se unió directamente a GND, mientras que la otra se conectó al *pin digital 2* y simultáneamente a una *resistencia pull-up de 10 kΩ*, cuyo extremo opuesto se conectó a +5V. Se empleó el pin 2 específicamente porque es uno de los pines que permiten el uso de interrupciones externas, lo que facilita detectar con mayor precisión los cambios de estado del reed switch sin necesidad de una lectura constante en el programa. Gracias a la resistencia pull-up, cuando el reed switch está abierto el pin se mantiene en estado HIGH, y cuando el imán cierra el contacto, el circuito se deriva a GND, llevando el pin a LOW.

Por otra parte, se integró un **LED rojo como indicador del estado del sensor**. El ánodo del LED se conectó al *pin digital 9*, mientras que el cátodo se conectó a una *resistencia de 220 Ω*, cuyo extremo final se llevó a GND.

![](https://github.com/urjc-docencia-sensores-actuadores/p6-reed-switch-manuelma14/blob/main/esquematicos/inicial.png)

A continuación, se programó la **lectura del reed switch** y la **actualización del LED** en función de su estado, verificándose el correcto funcionamiento del sistema completo. El pin digital 2 se configuró para usar una **interrupción externa** mediante `attachInterrupt()`, de modo que cada vez que el reed switch cambia de estado (de high a low) se ejecuta inmediatamente la función `interrupcionReedSwitch()`. Esta función implementa un **anti-rebote software** al comprobar que hayan pasado al menos 10 ms desde la última activación, evitando lecturas múltiples provocadas por los rebotes del contacto mecánico. Además, se utiliza `millis()` para calcular el tiempo transcurrido desde la última detección del imán, almacenando los segundos en la variable segundos y mostrando esta información por consola. De esta manera, el sistema no solo indica visualmente mediante el **LED rojo** si el imán está presente o ausente, sino que también permite registrar cuándo ocurrió la última activación, lo que podría ser útil, por ejemplo, en un **sistema de alarma doméstico** para saber si alguien más abrió la puerta o si coincide con la última vez que la abrió la misma persona.

``` c++
const int pin_reed_switch = 2;
const int led_rojo = 10;

volatile bool cerca = false;

int contador = 0;

unsigned long ultimoTiempo = 0;
unsigned long segundos = 0;

void setup() { 
  //definimos el red_switch como input, y el led como output
  pinMode(pin_reed_switch, INPUT); 
  pinMode(led_rojo, OUTPUT);

  digitalWrite(led_rojo, LOW);//para que inicie apagado
  
  attachInterrupt(digitalPinToInterrupt(pin_reed_switch), interrupcionReedSwitch, FALLING); // explicado anteriormente en el resumen

  //para que se pueda interactuar con la consola
  Serial.begin(9600);
}

//función principal
void loop() {
  bool estado = digitalRead(pin_reed_switch); //variable que guarde el estado del reed_switch
  if(estado == LOW){ //si tiene cerca al imán que se encienda el led
    digitalWrite(led_rojo, HIGH);
    if(cerca==true && segundos!=0 && contador > 2){ //anti-rebote
      cerca = false;
      Serial.print("ÚLTIMA DETECCIÓN HACE ");
      Serial.print(segundos);
      Serial.println(" SEGUNDOS.");
    }
  }

  if(estado == HIGH){ //si no tiene cerca al imán que se apague el led
    digitalWrite(led_rojo, LOW);
  }
}

void interrupcionReedSwitch(){
  unsigned long tiempoActual = millis();
  if (tiempoActual - ultimoTiempo > 10) { //anti-rebote: 10ms
    segundos=(tiempoActual-ultimoTiempo)/1000;
    ultimoTiempo=tiempoActual;
    cerca = true;
    contador++; // evitar primera impresión cuando aún no hemos puesto el imán
  }
}
```

Como **funcionalidad extra**, además de *incluir un antirrebote por software*, se añadieron **3 botones** con sus respectivas **resistencias pull-up conectadas a 5V**. Cada botón se conectó así: la *patilla de la resistencia pull-up de 10 kΩ* se conecta a *5V*, la *patilla izquierda del botón* se une a esa resistencia. En el otro lado del botón, la *patilla izquierda del botón* también se conecta a los **pines 2, 3 y 4** respectivamente, para poder leerlos, y la *patilla derecha del botón* se conecta a *GND*.

El **reed switch** se mantiene conectado de la misma manera, pero ahora al **pin 6**.

El **LED rojo se reemplazó por un LED RGB**. Se configuraron las resistencias así: el **LED rojo con una resistencia de 150 Ω**, y el **verde y azul con resistencias de 220 Ω**. Cada resistencia se conecta a los **pines 9, 10 y 11** respectivamente. La otra patilla del LED RGB se conecta a **5V**, para que el *LED reciba la tensión positiva y se pueda controlar cada color mediante los pines configurados como salida*.

![](https://github.com/urjc-docencia-sensores-actuadores/p6-reed-switch-manuelma14/blob/main/esquematicos/extra.png)

En esta funcionalidad extra se pretende demostrar que el **reed switch** es un simple *“botón” activado por imán*, y que puede interactuar con un **LED RGB** controlado por tres botones independientes. Cada botón alterna el estado de su color correspondiente mediante variables booleanas (`bool_rojo`, `bool_verde`, `bool_azul`) y actualiza la variable `ultimo_boton` para registrar cuál fue el último botón pulsado. La lectura de los botones se realiza en la función `readButtons()`, que incluye un **anti-rebote por software** mediante la verificación de un *delay* mínimo de 200 ms (`delay_establecido`) entre pulsaciones consecutivas, asegurando que no se registren múltiples activaciones por rebotes mecánicos. La función `updateLEDs()` se encarga de leer el estado del reed switch (`digitalRead(REED_SWITCH)`) y, si el imán está presente, invierte únicamente el color correspondiente al último botón pulsado usando la función `setRGB()`, la cual a su vez llama a `setLED()` para encender (`LOW`) o apagar (`HIGH`) cada pin del LED RGB con ánodo común, mientras que los demás colores mantienen su estado almacenado en los booleanos. Además, se implementan funciones auxiliares como `turnOffAllLEDs()` para inicializar los LEDs apagados al inicio del programa y `setLED()` para abstraer la lógica de encendido/apagado de cada color. De esta manera, el sistema permite **superposición de colores y mezclas visuales de colores**, de modo que, por ejemplo, si se pulsó primero el botón rojo y luego el azul, al acercar el imán al reed switch se invertirá el azul sobre el rojo ya activo, creando combinaciones de colores.
El código creado es el siguiente mostrado a continuación:

``` c++
const int REED_SWITCH = 6; // Pin del reed switch

const int LED_ROJO = 11; // Pin del LED rojo
const int LED_VERDE = 9; // Pin del LED verde  
const int LED_AZUL = 10; // Pin del LED azul

const int BOTON_ROJO = 2; // Pin del botón rojo
const int BOTON_VERDE = 3; // Pin del botón verde
const int BOTON_AZUL = 4; // Pin del botón azul

// booleanos para funciones
bool bool_rojo = false;
bool bool_verde = false;
bool bool_azul = false;

int ultimo_boton = 0; // 1=rojo, 2=verde, 3=azul
unsigned long ultimo_tiempo = 0;
const unsigned long delay_establecido = 200;

bool reedActive = false;

void setLED(int pin, bool estado) {
  // LED RGB con ánodo común: LOW enciende, HIGH apaga 
  if (estado == true) { 
    digitalWrite(pin, LOW); // Encender 
  } 
  else { 
    digitalWrite(pin, HIGH); // Apagar 
  }
}

void setRGB(bool rojo, bool verde, bool azul) {
  setLED(LED_ROJO, rojo);
  setLED(LED_VERDE, verde);
  setLED(LED_AZUL, azul);
}

void turnOffAllLEDs() {
  setRGB(false, false, false);
}

void setup() {
  // pines de entrada
  pinMode(REED_SWITCH, INPUT);
  
  pinMode(BOTON_ROJO, INPUT);
  pinMode(BOTON_VERDE, INPUT);
  pinMode(BOTON_AZUL, INPUT);

  // pines de salida
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);

  turnOffAllLEDs(); // iniciar leds apagados
}

void readButtons() {
// interrupción por software
  if (millis() - ultimo_tiempo < delay_establecido) return;

  if (digitalRead(BOTON_ROJO)==LOW) { // como estamos conectados a 5V los botones se pulsan con LOW
    bool_rojo = !bool_rojo; // si era true pasa a false y viceversa, el botón enciende y apaga el led si se vuelve a pulsar!
    ultimo_boton = 1; // actualización
    ultimo_tiempo = millis(); // guardamos el tiempo
  }
  // misma estructura:
  if (digitalRead(BOTON_VERDE)==LOW) {
    bool_verde = !bool_verde;
    ultimo_boton = 2;
    ultimo_tiempo = millis();
  }

  if (digitalRead(BOTON_AZUL)==LOW) {
    bool_azul = !bool_azul;
    ultimo_boton = 3;
    ultimo_tiempo = millis();
  }
}

void updateLEDs() {
  bool reedestado = (digitalRead(REED_SWITCH) == LOW); // conectado a 5V

  if (reedestado){ // si se ha detectado el iman
    if (ultimo_boton == 1) { // mantiene todo e invierte el rojo
        setRGB(!bool_rojo, bool_verde, bool_azul);
    }
    else if (ultimo_boton == 2){ // mantiene todo e invierte el verde
        setRGB(bool_rojo, !bool_verde, bool_azul);
    } 
    else if (ultimo_boton == 3) { // mantiene todo e invierte el azul
        setRGB(bool_rojo, bool_verde, !bool_azul);
    }
    else{
        setRGB(true, true, true); // si nunca se pulsó ningún botón
    } 
  } 
  else { // se mantiene tal cual esta
  setRGB(bool_rojo, bool_verde, bool_azul);
  }
}

// función principal
void loop() {
  readButtons(); // lectura continua!
  updateLEDs();
  delay(20); // estabilidad
}
```

## PARTICULARIDADES:
Como **particularidades**, se observó que el **reed switch se rompía con gran facilidad**. Esto ocurre porque es un **componente mecánico muy pequeño**, con láminas ferromagnéticas muy finas y que al doblar las patillas para conectarlo, podían romperlo. 

También se notó que **si se conectaba al pin 9 no se podía hacer el antirrebote por software** mediante `attachInterrupt()` (explicado previamente en la práctica 3, pero es importante recordarlo).

Por último, se observó que **el reed switch funciona igual que un botón**. Esto es porque, **al cerrar el circuito con el imán**, se comporta como si presionaras un botón: **permite que la corriente pase mientras está cerrado y la interrumpe cuando se abre**, por eso se puede leer su estado de la misma forma que un botón en la placa.

Como funcionalidad extra se integró un **antirebote por sofware** con un timer que cada vez que detecta un imán te avisa de la última vez que se detectó uno. Posterior, se creó otra funcionalidad extra: se añadieron **tres botones, cada uno controla un color del LED RGB**. El último botón que se presiona queda registrado, de manera que al pasar un **imán por el interruptor reed switch**, se **enciende o apaga el color correspondiente** al último botón pulsado.
