# pwm-led
PRÁCTICA 1 - INTRODUCCIÓN ARDUINO

## AUTORES:
Manuel Martínez Arranz, Claudia Morales Rojas

## OBJETIVOS:
El objetivo principal es aprender el funcionamiento básico de arduino en general, aunque profundizaremos en LEDs (funciones básicas para controlarlo: analogWrite, digitalWrite, delay…), resistencias, protoboard y de la propia placa. 

## RESUMEN:
Primero se seleccionaron los materiales: placa, protoboard (que será nuestro ‘circuito’), dos cables con dos extremos, una resistencia de 220 ohmios y un LED.

A continuación, se conectó un extremo del cable negro al ground de la placa, y el otro extremo a la protoboard. Se conectó en serie a este cable la resistencia, y seguido a esta, el LED, y seguido del LED, un extremo del cable rojo (de manera que todo queda como un circuito en serie). El otro extremo del cable rojo se insertó en el puerto D9 (‘digital’) de manera que queda un circuito cerrado. Se puede ver con más claridad en el esquemático del circuito mostrado a continuación (observese figura 1):

![Figura 1](https://github.com/urjc-docencia-sensores-actuadores/p1-introduccion-arduino-manuelma14/blob/main/Figura1.png)

Una vez quedó el circuito montado, se escribió el programa para que cumpliese el objetivo de la práctica. Se usó dos bucles de tipo for para que fuesen incrementando o disminuyendo de uno en uno el valor de la intensidad, con un delay entre cada salto de 25 ms. Este código se encuentra dentro de la función ‘void loop’, por lo que se repetirá el proceso de encendido-apagado de manera infinita. El código creado es el siguiente mostrado a continuación:
```
const int ledPin = 9; // se define el número del pin
void setup() {
  pinMode(ledPin, OUTPUT); // se define el pin como output (salida)
}
void loop() {
  for(int i=250; i>=0; i--){
    analogWrite(ledPin, i);
    delay(25);
  }
  for(int i=0; i<=250; i++){
    analogWrite(ledPin, i);
    delay(25);
  }
}
```
## PARTICULARIDADES:
La particularidad que hemos encontrado es que se debe tener cuidado a la hora de conectar el LED a la corriente y al pin, ya que la longitud de sus patillas determina cuál es el ánodo y cuál es el cátodo.
Otra de las particularidades destacables es la incapacidad para apagar o pausar el código de la placa, por lo que se debe tener cuidado de no sobrecargar el programa o los elementos conectados en la protoboard.
