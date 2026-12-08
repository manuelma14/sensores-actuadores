// Pin digital donde está conectado DO del FC-28
const int sensorPin = 7;   

void setup() {
  Serial.begin(9600);
  pinMode(sensorPin, INPUT);
}

void loop() {
  int valor = digitalRead(sensorPin);
  if (valor == LOW) {
    Serial.println("Humedad suficiente (por encima del umbral).");
  } else {
    Serial.println("Suelo seco (por debajo del umbral).");
  }
  delay(500);
}
