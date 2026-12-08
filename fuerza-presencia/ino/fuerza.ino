// definición de los pines:
const int pinSensor = A0; // entrada analógica: innecesaria
// umbrales de fuerza:
const int UMBRAL_FUERTE  = 700; 
const int UMBRAL_SUAVE = 450;

void setup() {
  // comunicación serial:
  Serial.begin(9600);
}

void loop() {
  int valor = analogRead(pinSensor); // variable en la que se guarda el estado

  if (valor > UMBRAL_FUERTE) { // ESTADO: presionado fuerte
    Serial.println("Estado: presionado fuerte.");
  } 
  else if (valor > UMBRAL_SUAVE) { // ESTADO: presionado suave
    Serial.println("Estado: presionado suave.");
  } 
  else { // ESTADO: sin presionar
    Serial.println("Estado: sin presionar.");
  }
  delay(700);
}
