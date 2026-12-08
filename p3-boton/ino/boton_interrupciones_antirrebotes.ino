const byte botonPin = 2;
volatile bool pulsado = false;
int contador = 0;
unsigned long ultimoTiempo = 0;
void setup(){
 Serial.begin(9600);
 pinMode(botonPin, INPUT);
 attachInterrupt(digitalPinToInterrupt(botonPin), interrupcionBoton, FALLING);
}
void loop(){
 if(digitalRead(botonPin)==LOW){
   //llamamos a interrupción
   if(pulsado){ //considera el true
     contador++;
     Serial.println(contador);
     pulsado = false; // Reset estado del boton
   }
 }
}
// Funcion llamada por la interrupcion software
void interrupcionBoton() {
 unsigned long tiempoActual = millis();
 if (tiempoActual - ultimoTiempo > 5) { // Anti-rebote: 5ms
   pulsado = true;
   ultimoTiempo = tiempoActual;
 }
}
