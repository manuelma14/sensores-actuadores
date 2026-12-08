const int ledPin = 9; // se define el número del pin

void setup() {
  pinMode(ledPin, OUTPUT); // se define el pin como output (salida)

}

void loop() {
  for(int i=250; i>=0; i--){
    analogWrite(ledPin, i);
    delay(25);
  }
  for(int i=0; i<=250; i++){
    analogWrite(ledPin, i);
    delay(25);
  }
}
