const int pinSensor = A2;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int valor = analogRead(pinSensor);
  Serial.println(valor);
  delay(300);   // para no saturar el monitor serie
}
