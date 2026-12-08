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

