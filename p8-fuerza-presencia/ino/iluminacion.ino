// Pin digital donde está conectado el sensor de presencia HC-SR501
const int sensorPin = 7; 
// entrada analógica: innecesaria
const int pinSensor = A0; 
// pin del led 
const int pin_led = 10;

void setup() {
  Serial.begin(9600);
  // definimos pin como input
  pinMode(sensorPin, INPUT);
  // definimos led como output
  pinMode(pin_led, OUTPUT);
  // para que comience apagado el led
  digitalWrite(pin_led, LOW);
}

void loop() {
  bool estado_led = false;
  int valor = analogRead(pinSensor); // variable en la que se guarda el estado
  if (valor > 100) { // ESTADO: presionado (así no detecta animales)
    Serial.println("PRESIONADO");
    for(int i=0; i<30; i++){
      int valor = digitalRead(sensorPin);
      Serial.println(valor);
      if(digitalRead(sensorPin)==HIGH){
        desvanecer();
      }
    delay(1000);
    }
  } 
  else { // ESTADO: sin presionar
    Serial.println("SIN PRESIONAR");
    estado_led = false;  // Permite volver a activar en la próxima detección
  }
}
void desvanecer(){
  for(int i = 255; i >= 0; i--){
    analogWrite(pin_led, i);
    delay(10);
  }
}
