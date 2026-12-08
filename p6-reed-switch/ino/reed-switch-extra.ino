const int REED_SWITCH = 6; // Pin del reed switch

const int LED_ROJO = 11; // Pin del LED rojo
const int LED_VERDE = 9; // Pin del LED verde  
const int LED_AZUL = 10; // Pin del LED azul

const int BOTON_ROJO = 2; // Pin del botón rojo
const int BOTON_VERDE = 3; // Pin del botón verde
const int BOTON_AZUL = 4; // Pin del botón azul

// booleanos para funciones
bool bool_rojo = false;
bool bool_verde = false;
bool bool_azul = false;

int ultimo_boton = 0; // 1=rojo, 2=verde, 3=azul
unsigned long ultimo_tiempo = 0;
const unsigned long delay_establecido = 200;

bool reedActive = false;

void setLED(int pin, bool estado) {
  // LED RGB con ánodo común: LOW enciende, HIGH apaga 
  if (estado == true) { 
    digitalWrite(pin, LOW); // Encender 
  } 
  else { 
    digitalWrite(pin, HIGH); // Apagar 
  }
}

void setRGB(bool rojo, bool verde, bool azul) {
  setLED(LED_ROJO, rojo);
  setLED(LED_VERDE, verde);
  setLED(LED_AZUL, azul);
}

void turnOffAllLEDs() {
  setRGB(false, false, false);
}

void setup() {
  // pines de entrada
  pinMode(REED_SWITCH, INPUT);
  
  pinMode(BOTON_ROJO, INPUT);
  pinMode(BOTON_VERDE, INPUT);
  pinMode(BOTON_AZUL, INPUT);

  // pines de salida
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);

  turnOffAllLEDs(); // iniciar leds apagados
}

void readButtons() {
// interrupción por software
  if (millis() - ultimo_tiempo < delay_establecido) return;

  if (digitalRead(BOTON_ROJO)==LOW) { // como estamos conectados a 5V los botones se pulsan con LOW
    bool_rojo = !bool_rojo; // si era true pasa a false y viceversa, el botón enciende y apaga el led si se vuelve a pulsar!
    ultimo_boton = 1; // actualización
    ultimo_tiempo = millis(); // guardamos el tiempo
  }
  // misma estructura:
  if (digitalRead(BOTON_VERDE)==LOW) {
    bool_verde = !bool_verde;
    ultimo_boton = 2;
    ultimo_tiempo = millis();
  }

  if (digitalRead(BOTON_AZUL)==LOW) {
    bool_azul = !bool_azul;
    ultimo_boton = 3;
    ultimo_tiempo = millis();
  }
}

void updateLEDs() {
  bool reedestado = (digitalRead(REED_SWITCH) == LOW); // conectado a 5V

  if (reedestado){ // si se ha detectado el iman
    if (ultimo_boton == 1) { // mantiene todo e invierte el rojo
        setRGB(!bool_rojo, bool_verde, bool_azul);
    }
    else if (ultimo_boton == 2){ // mantiene todo e invierte el verde
        setRGB(bool_rojo, !bool_verde, bool_azul);
    } 
    else if (ultimo_boton == 3) { // mantiene todo e invierte el azul
        setRGB(bool_rojo, bool_verde, !bool_azul);
    }
    else{
        setRGB(true, true, true); // si nunca se pulsó ningún botón
    } 
  } 
  else { // se mantiene tal cual esta
  setRGB(bool_rojo, bool_verde, bool_azul);
  }
}

// función principal
void loop() {
  readButtons(); // lectura continua!
  updateLEDs();
  delay(20); // estabilidad
}
