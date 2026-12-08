const byte botonPin = 2;   
volatile bool pulsado = false;
int contador = 0;

void setup() {
  Serial.begin(9600);
  pinMode(botonPin, INPUT);
  attachInterrupt(digitalPinToInterrupt(botonPin), interrupcionBoton, FALLING);
}

void loop() {
  if (pulsado) {
    contador++;
    Serial.println(contador);
    pulsado = false;  // Reset estado del boton
  }
}

// Función llamada por la interrupción
void interrupcionBoton() {
  pulsado = true;
}
