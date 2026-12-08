// definición de los pines:
const int pinSensor = A2; // entrada analógica: innecesaria
const int ledRojo = 4;
const int ledVerde = 3;
const int ledAzul = 2;
// umbrales de humedad:
const int UMBRAL_SECO  = 700; 
const int UMBRAL_MEDIO = 450; // medio: será el color amarillo

void setup() {
  // comunicación serial:
  Serial.begin(9600);
  // LED de SALIDA:
  pinMode(ledRojo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAzul, OUTPUT);
  // Apagar RGB (ánodo común):
  digitalWrite(ledRojo, HIGH);
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledAzul, HIGH);
}

void loop() {
  int valor = analogRead(pinSensor);
  Serial.print("Nivel de humedad (0=mojado, 1023=seco): ");
  Serial.println(valor);

  if (valor > UMBRAL_SECO) { // ESTADO: muy seco!, necesita riego
    digitalWrite(ledRojo, LOW); // encendemos el rojo
    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledAzul, HIGH);
    Serial.println("Estado: muy seco!, necesita riego.");
  } 
  else if (valor > UMBRAL_MEDIO) { // ESTADO: intermedio!, vigilar el riego
    digitalWrite(ledRojo, LOW);
    digitalWrite(ledVerde, LOW); // encedemos el amarillo!
    digitalWrite(ledAzul, HIGH);
    Serial.println("Estado: intermedio!, vigilar el riego");
  } 
  else { // ESTADO: humedo!, no necesita riego
    digitalWrite(ledRojo, HIGH);
    digitalWrite(ledVerde, LOW); // encendemos el verde!
    digitalWrite(ledAzul, HIGH);
    Serial.println("Estado: humedo!, no necesita riego");
  }
  delay(700);
}
