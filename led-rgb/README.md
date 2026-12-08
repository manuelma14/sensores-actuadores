# PRÁCTICA 2: INTRODUCCIÓN A LA ELECTRÓNICA CON EL LED RGB

## AUTORES:
Manuel Martínez Arranz, Claudia Morales Rojas

## OBJETIVOS:
El objetivo principal de la práctica es comprender el funcionamiento de un LED RGB y determinar las resistencias adecuadas para cada uno de sus pines, teniendo en cuenta la caída de tensión asociada a cada color.

## RESUMEN:
Primero se seleccionaron los materiales: Los imprescindibles para la práctica (placa y protoboard), 4 cables con dos extremos para conectar todas las piezas, 3 resistencias calculadas en función de la caída de tensión de cada pin (asociado a un color) y un LED RGB.

Para el cálculo de resistencias se tuvo en cuenta la intensidad de corriente, que es de 40 mA, como el LED RGB contiene 3 LEDs, por la ley de corrientes de Kirchhoff, dividimos la corriente entre el total de desvíos para hallar la corriente que pasará por cada pin, 40/3 = 13 mA = 0,013 A. Tras leer las indicaciones del datasheet sobre la caída de tensión acorde a cada color, y mediante el uso de la ley de Ohm calcularemos las resistencias (buscaremos aproximarnos a las resistencias que tenemos disponibles) para cada LED. Para el rojo = 2 / 0,013 = 153,85 ≈ 150 ohmios y para el azul y verde = 2,9 / 0,013 = 223,07 ≈ 220 ohmios.

A continuación, se procedió al montaje del circuito. Se conectó un extremo del cable negro a la fuente de alimentación de 5V, tal como indicaba el datasheet del LED sobre el voltaje de funcionamiento recomendado. Luego, se conectó el LED RGB, colocando su pin del ánodo en la posición en serie con el extremo del cable negro, y los demás pines en filas separadas, de manera que en el circuito quedará en paralelo un pin con otro. Posteriormente, se añadieron las resistencias calculadas en serie con cada pin correspondiente. En serie a cada resistencia se insertaron los 3 cables, el asociado al pin “RED”  se conectó en el puerto D9, el asociado al pin “GREEN”  se conectó en el puerto D10 y el asociado al pin “BLUE”  se conectó en el puerto D11. Se puede ver con más claridad en el esquemático del circuito mostrado a continuación (obsérvese figura 1):

![Figura 1](https://github.com/urjc-docencia-sensores-actuadores/p2-led-rgb-manuelma14/blob/main/esquematico.png)

Una vez quedó el circuito montado, se escribieron los programas para que cumpliesen el objetivo de cada apartado de la práctica.

El punto uno del primer apartado consistía en crear un código que gestionara el encendido y apagado de los 3 LEDs integrados dentro del LED RGB. Para que todos los LEDs iniciaran apagados, en la función setup() se configuraron todos como output y en estado HIGH. Esto debido a que al colocar el pin en 5V, ambos extremos del LED quedan al mismo potencial que la fuente, por lo que no hay diferencia de voltaje ni circulación de corriente, y el LED permanece apagado. En cambio, cuando el pin se pone en 0V, aparece una diferencia de potencial entre los 5V de la fuente y el 0V del pin, lo que permite el paso de corriente y enciende el LED (esto igual en el resto de puntos de la práctica).

Posteriormente, se crearon funciones, una de encendido, que pone el pin correspondiente a un color en estado LOW, y una de apagado que lo pone en HIGH. En la función loop() se irá haciendo llamamiento a estás funciones con el pin como argumento (para saber que color debe encenderse), con un delay entre cada una de medio segundo, para que se vayan encendiendo y apagando cada color indefinidamente (primero rojo, luego verde, y luego azul y comienza de nuevo). 
El código creado es el siguiente mostrado a continuación:

``` c++
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {
   // put your setup code here, to run once:
   pinMode(redPin, OUTPUT);
   pinMode(greenPin, OUTPUT);
   pinMode(bluePin, OUTPUT); // definimos como salida

   digitalWrite(redPin, HIGH); // como estan conectados a tierra para que esten apagados lo ponemos a high!!!
   digitalWrite(greenPin, HIGH);
   digitalWrite(bluePin, HIGH); // si quisiesemos que estuviese encendido al inicio usaríamos low
}

void encenderColor(int pin){
   digitalWrite(pin, LOW);
}

void apagarColor(int pin){
   digitalWrite(pin, HIGH);
}

void loop() {
   // rojo
   encenderColor(redPin);
   delay(500);
   apagarColor(redPin);
   delay(500);

   // verde
   encenderColor(greenPin);
   delay(500);
   apagarColor(greenPin);
   delay(500);

   // azul
   encenderColor(bluePin);
   delay(500);
   apagarColor(bluePin);
   delay(500);
}
```

El punto dos del primer apartado consistía en crear un código que gestionara el encendido y apagado de los 3 LEDs y además de otros 4 colores.
Para ello se hizo un código exactamente igual que el anterior, solo que encendiendo varios LED a la vez para que se creen distintos colores. El código creado es el siguiente mostrado a continuación:

``` c++
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {
   // put your setup code here, to run once:
   pinMode(redPin, OUTPUT);
   pinMode(greenPin, OUTPUT);
   pinMode(bluePin, OUTPUT); // definimos como salida

   digitalWrite(redPin, HIGH); // como estan conectados a tierra para que esten apagados lo ponemos a high!!!
   digitalWrite(greenPin, HIGH);
   digitalWrite(bluePin, HIGH); // si quisiesemos que estuviese encendido al inicio usaríamos low
}

void encenderColor(int pin){
   digitalWrite(pin, LOW);
}

void apagarColor(int pin){
   digitalWrite(pin, HIGH);
}

void loop() {
   // put your main code here, to run repeatedly:
   // rojo
   encenderColor(redPin);
   delay(500);
   apagarColor(redPin);
   delay(500);

   // color intermedio: amarillo
   encenderColor(redPin);
   encenderColor(greenPin);
   delay(500);
   apagarColor(redPin);
   apagarColor(greenPin);
   delay(500);

   // verde
   encenderColor(greenPin);
   delay(500);
   apagarColor(greenPin);
   delay(500);

   // cyan
   encenderColor(bluePin);
   encenderColor(greenPin);
   delay(500);
   apagarColor(bluePin);
   apagarColor(greenPin);
   delay(500);

   // azul
   encenderColor(bluePin);
   delay(500);
   apagarColor(bluePin);
   delay(500);

   // magenta
   encenderColor(bluePin);
   encenderColor(redPin);
   delay(500);
   apagarColor(bluePin);
   apagarColor(redPin);
   delay(500);
  
   // blanco
   encenderColor(bluePin);
   encenderColor(redPin);
   encenderColor(greenPin);
   delay(500);
   apagarColor(bluePin);
   apagarColor(redPin);
   apagarColor(greenPin);
   delay(500);
}
```

El segundo apartado consiste en desarrollar un programa que, mediante el uso del puerto serie del Arduino, permita la interacción usuario-interfaz a través del teclado y un menú de opciones. De esta forma, el usuario puede elegir diferentes acciones, como encender o apagar un LED, y además, modificar su intensidad como funcionalidad adicional.

La comunicación entre el usuario y el sistema se establece a través del puerto serial, configurado en la función setup(). El resto del programa conserva la estructura básica del apartado anterior, incorporando únicamente las nuevas funcionalidades necesarias para la interacción.

Se implementó una función denominada saludo(), encargada de mostrar en la consola un mensaje inicial con las instrucciones y opciones disponibles. Esta función se ejecuta una vez al inicio del programa, dentro de setup(), para solicitar una entrada inicial del usuario y establecer la comunicación serial, y posteriormente se vuelve a invocar en el loop() cada vez que finaliza una operación, de modo que el menú se mantenga siempre accesible.

Dentro de la función loop() se gestionan las entradas del usuario. Cuando el programa detecta que hay datos disponibles en el puerto serie (Serial.available() > 0), lee la instrucción introducida y la compara mediante una serie de condicionales. Según la opción seleccionada, se ejecutan las funciones correspondientes para encender, apagar o ajustar la intensidad de los colores del LED RGB.

Además, se añadió una funcionalidad extra que permite regular la intensidad de cada color (rojo, verde y azul) utilizando la función analogWrite(). Para ello, tras seleccionar la opción deseada, el usuario debe introducir un valor comprendido entre 0 y 255, que se aplica directamente como nivel de brillo del LED.

Por último, se incluyó una opción para apagar todos los LEDs simultáneamente. El programa se mantiene en ejecución continua, mostrando nuevamente el menú tras cada interacción, al tratarse de una función loop. El código creado es el siguiente mostrado a continuación:

``` c++
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
String input;
String intensity;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT); // definimos como salida

  digitalWrite(redPin, HIGH); // como estan conectados a tierra para que esten apagados lo ponemos a high!!!
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, HIGH); // si quisiesemos que estuviese encendido al inicio usaríamos low

  // CONFIGURACIÓN DE LA COMUNICACIÓN SERIAL
  Serial.begin(9600);
  saludo();
}

void saludo(){
  Serial.print("Que desea hacer, introduzca solo la instrucción después de los (:) \n");
  Serial.print("1. Encender el LED rojo: r1 \n");
  Serial.print("2. Apagar el LED rojo: r0 \n");
  Serial.print("3. Encender el LED azul: b1 \n");
  Serial.print("4. Apagar el LED azul: b0 \n");
  Serial.print("5. Encender el LED verde: g1 \n");
  Serial.print("6. Apagar el LED verde: g0 \n");
  Serial.print("7. Ajustar la intensidad del LED rojo: red \n");
  Serial.print("8. Ajustar la intensidad del LED azul: blue \n");
  Serial.print("9. Ajustar la intensidad del LED verde: green \n");
  Serial.print("10. Apagar todos los LEDs: off \n");
}

void encenderColor(int pin){
  digitalWrite(pin, LOW);
}

void apagarColor(int pin){
  digitalWrite(pin, HIGH);
}

void loop() {
  if(Serial.available()>0){
    input = Serial.readStringUntil('\n');
    Serial.print("Ha seleccionado la opción: " + input + "\n");
    // podríamos usar un switch? sí, pero es lo mismo con ifs
    if(input=="r1"){
      encenderColor(redPin);
    }
    else if(input=="r0"){
      apagarColor(redPin);
    }
    else if(input=="b1"){
      encenderColor(bluePin);
    }
    else if(input=="b0"){
      apagarColor(bluePin);
    }
   else if(input=="g1"){
     encenderColor(greenPin);
    }
    else if(input=="g0"){
      apagarColor(greenPin);
    }
    // FUNCIONALIDAD EXTRA:
    else if(input=="red"){
      Serial.print("Seleccione una intensidad para el LED rojo(0-255): \n");
      while (Serial.available() == 0) {}  // esperar hasta que el usuario escriba algo, si vuelve a enviar saludo() directamente
      intensity = Serial.readStringUntil('\n');
      analogWrite(redPin, intensity.toInt()); // función toInt() propia de Arduino, si no usaríamos stoi
      Serial.print("Intensidad de " + intensity + " aplicada al LED rojo \n");
    }
    else if(input=="blue"){
      Serial.print("Seleccione una intensidad para el LED azul (0-255): \n");
      while (Serial.available() == 0) {}
      intensity = Serial.readStringUntil('\n');
      analogWrite(bluePin, intensity.toInt());
      Serial.print("Intensidad de " + intensity + " aplicada al LED azul \n");
    }
    else if(input=="green"){
      Serial.print("Seleccione una intensidad para el LED verde (0-255): \n");
      while (Serial.available() == 0) {}
      intensity = Serial.readStringUntil('\n');
      analogWrite(greenPin, intensity.toInt());
      Serial.print("Intensidad de " + intensity + " aplicada al LED verde \n");
    }
    else if(input=="off"){
      apagarColor(redPin);
      apagarColor(bluePin);
      apagarColor(greenPin);
    }
    else{
      Serial.print("Introduzca una de las opciones preseleccionadas \n");  
    }
    delay(1000);
    Serial.print("\n--------------------------\n\n");
    saludo();
  }
}
```

## PARTICULARIDADES:
Una particularidad destacable de esta práctica es el uso de un LED RGB de ánodo común, cuya configuración difiere de la de un LED convencional. En este tipo de LED, las tres patillas de color (rojo, verde y azul) comparten una conexión común al voltaje positivo de 5V, mientras que cada color se controla desde un pin digital independiente. Debido a esta disposición, para apagar un color es necesario colocar su pin en estado HIGH, y para encenderlo, establecerlo en LOW. Esto debido a que al colocar el pin en 5V, ambos extremos del LED quedan al mismo potencial que la fuente, por lo que no hay diferencia de voltaje ni circulación de corriente, y el LED permanece apagado, y lo opuesto para encenderlo. Por este motivo, en el programa los pines se inicializan en estado HIGH, asegurando que todos los LEDs permanezcan apagados al inicio de la ejecución. Además, una ventaja de este tipo de LED es que se pueden encender varios colores simultáneamente, lo que permite combinar los tres canales (rojo, verde y azul) y mediante la modulación de su intensidad, crear una amplia gama de colores.

Como funcionalidad adicional, en el segundo apartado se incluyó una opción que permite modificar la intensidad de los tres colores del LED, lo que posibilita reproducir una mayor variedad de colores. Además, se incluyó una función "off" que apaga todos los LEDs de manera simultánea.
