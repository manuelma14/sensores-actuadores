	 	 	 	
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
void setup() {
 // put your setup code here, to run once:
 pinMode(redPin, OUTPUT);
 pinMode(greenPin, OUTPUT);
 pinMode(bluePin, OUTPUT); // definimos como salida
 digitalWrite(redPin, HIGH); // como estan conectados a tierra para que esten apagados lo ponemos a high!!!
 digitalWrite(greenPin, HIGH);
 digitalWrite(bluePin, HIGH); // si quisiesemos que estuviese encendido al inicio usaríamos low
}
void encenderColor(int pin){
 digitalWrite(pin, LOW);
}
void apagarColor(int pin){
 digitalWrite(pin, HIGH);
}
void loop() {
 // put your main code here, to run repeatedly:
 // rojo
 encenderColor(redPin);
 delay(500);
 apagarColor(redPin);
 delay(500);
 // color intermedio: amarillo
 encenderColor(redPin);
 encenderColor(greenPin);
 delay(500);
 apagarColor(redPin);
 apagarColor(greenPin);
 delay(500);
 // verde
 encenderColor(greenPin);
 delay(500);
 apagarColor(greenPin);
 delay(500);
 // cyan
 encenderColor(bluePin);
 encenderColor(greenPin);
 delay(500);
 apagarColor(bluePin);
 apagarColor(greenPin);
 delay(500);
 // azul
 encenderColor(bluePin);
 delay(500);
 apagarColor(bluePin);
 delay(500);
 // magenta
 encenderColor(bluePin);
 encenderColor(redPin);
 delay(500);
 apagarColor(bluePin);
 apagarColor(redPin);
 delay(500);



 // blanco
 encenderColor(bluePin);
 encenderColor(redPin);
 encenderColor(greenPin);
 delay(500);
 apagarColor(bluePin);
 apagarColor(redPin);
 apagarColor(greenPin);
 delay(500);
}
