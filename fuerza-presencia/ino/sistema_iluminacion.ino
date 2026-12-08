// Pin digital donde está conectado el sensor de presencia HC-SR501
const int sensorPin = 7; 
// entrada analógica: innecesaria
const int pinSensor = A0; 
//pin del led 
const int pin_led = 10;
//variable en la que se vaya guardando el último tiempo 
unsigned long ultimoTiempo=0;
unsigned long ultimoTiempo_presencia=0;
const int tiempoMantener = 30000; // 30 segundos
const int tiempoMantener_led = 2000; // 2 segundos
unsigned long tiempoActual = millis();


void setup() {
  Serial.begin(9600);

  //definimos pin como input
  pinMode(sensorPin, INPUT);
  //definimos led como output
  pinMode(pin_led, OUTPUT);

  //para que comience apagado el led
  digitalWrite(pin_led, LOW);
}

void loop() {
  int valor = analogRead(pinSensor); // variable en la que se guarda el estado

  if (valor > 0) { // ESTADO: presionado (así no detecta animales)
    sensor_presencia();
    ultimoTiempo=tiempoActual;
  } 
  else { // ESTADO: sin presionar
    if (tiempoActual - ultimoTiempo <= tiempoMantener) { //han pasado menos de 30 segundos desde la detección, que siga funcionando el sensor de presencia
      sensor_presencia();
    }
    else{
      digitalWrite(pin_led, LOW);
    }
  }

  delay(50);
}

void sensor_presencia(){ //función en la que se ve la detección del sensor de presencia
  int valor = digitalRead(sensorPin); //variable en la que se guarda el valor

  if (valor == HIGH) {
    digitalWrite(pin_led, HIGH);
    Serial.println("Se detectó una presencia");
    ultimoTiempo_presencia=tiempoActual;
  } 
  else { //no detecta presencia
    if (tiempoActual - ultimoTiempo_presencia <= tiempoMantener_led) { //han pasado menos de 2 segundos desde la detección, que siga encendido el led
      sensor_presencia();
    }
    else{
      digitalWrite(pin_led, LOW);
    }
    Serial.println("No hay presencia");
  }
}


