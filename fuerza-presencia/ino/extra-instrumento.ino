const int sensorPin = A0;   // Sensor de fuerza
const int buzzerPin = 9;    // Buzzer
int valores[5];             // Para guardar las 5 lecturas

void setup() {
  Serial.begin(9600);
  Serial.println("Escribe OK y presiona Enter cuando estés listo para aplicar presión...");

  // Esperar hasta que el usuario escriba algo
  while (Serial.available() == 0) {
    // Espera activa
  }
  String entrada = Serial.readStringUntil('\n');
  Serial.println("¡Listo! Comenzando la lectura de valores...");
  delay(1000);
  // Leer 5 valores del sensor
  for (int i = 0; i < 5; i++) {
    valores[i] = analogRead(sensorPin);

    Serial.print("Valor ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.println(valores[i]);

    delay(1000); // Pequeña pausa antes de la siguiente lectura
  }

  Serial.println("Todos los valores guardados. Reproduciendo melodía...");
}

void loop() {
  // Reproducir melodía basada en los valores
  for (int i = 0; i < 5; i++) {
    tone(buzzerPin, valores[i]);
    delay(350);
  }

  delay(1000); // Pausa antes de repetir
}
