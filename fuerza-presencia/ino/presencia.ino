// Pin digital donde está conectado el sensor de presencia HC-SR501
const int sensorPin = 7;   

void setup() {
  Serial.begin(9600);
  //definimos pin como input
  pinMode(sensorPin, INPUT);
}

void loop() {
  int valor = digitalRead(sensorPin); //variable en la que se guarda el valor

  //conidicional en el que en función del estado nos dice
  if (valor == HIGH) {
    Serial.println("Se detectó una presencia");
  } else {
    Serial.println("No hay presencia");
  }
  delay(500);
}

