const byte botonpin1 = 2;
const byte botonpin2 = 3;
const int greenPin = 11;
const int bluePin = 10;
volatile bool pulsado1 = false; //para gestionar si se ha pulsado o no el botón 1
volatile bool pulsado2 = false; //lo mismo pero con el dos
int contador1 = 0; //incrementa con cada vez que se pulse el botón 1
int contador2 = 0; //lo mismo pero con el dos
bool fijoAzul = false; //variable para saber si ha pulsado 2 veces seguidas
bool fijoVerde = false;
unsigned long ultimoTiempo1 = 0; //desde la pulsación
unsigned long ultimoTiempo2 = 0;

void setup() { 
  //definimos los botones como input
  pinMode(botonpin1, INPUT); 
  pinMode(botonpin2, INPUT);

  //definimos las interrupciones
  attachInterrupt(digitalPinToInterrupt(botonpin1), interrupcionBoton1, FALLING); //se dispara cuando la señal del pin cambia de high a low
  attachInterrupt(digitalPinToInterrupt(botonpin2), interrupcionBoton2, FALLING);
  
  //y el led rgb como output (que serán controlados por los botones)
  pinMode(greenPin, OUTPUT);
  digitalWrite(greenPin, HIGH); //para que inicien todos apagados
  pinMode(bluePin, OUTPUT); 
  digitalWrite(bluePin, HIGH); 
  
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  Serial.println("Para encender el LED azul pulse el botón 1, para encender el LED verde, el botón 2 \nPara mantener fijo un color pulse dos veces consecutivas el mismo botón"); 
}

//funciones para encender o apagar cada LED
void encenderColor(int pin){
   digitalWrite(pin, LOW);
}
void apagarColor(int pin){
   digitalWrite(pin, HIGH);
}

//función principal
void loop() {
  //para que se pueda saber en que estado se encuentra cada botón
  bool estado1 = digitalRead(botonpin1); //para saber en que estado anterior se encontraba y comparar
  bool estado2 = digitalRead(botonpin2);
  
  //para el botón1
  //si se ha pulsado el botón
    if(pulsado1){//lo mismo que decir pulsado == true 
      pulsado1=false;//marca que ya fue pulsado (para que cuente una única vez por pulsación)
      contador1++; 
      contador2=0;
      
      // activamos o desactivamos modo fijo en la 2da y 3ra pulsación
      if (contador1 == 2){
        fijoAzul = true;
        Serial.println("LED Azul modo fijo ACTIVADO");
      } 
      else if (contador1 == 3){
        fijoAzul = false;
        Serial.println("LED Azul modo fijo DESACTIVADO");
        contador1 = 0; //reinicia secuencia
      }

      if (!fijoAzul){ //encendido temporal
        encenderColor(bluePin); 
      }
      else{ //encendido fijo
        encenderColor(bluePin);          
      }
    }
    
    //apagado temporal al soltar
    if (estado1==LOW && !fijoAzul){
      encenderColor(bluePin);
    }
    else if (!fijoAzul){
      apagarColor(bluePin);
    }
 
  //lo mismo para el botón 2 
    if(pulsado2){ 
      pulsado2=false;
      contador2++; 
      contador1=0;
      
      if (contador2 == 2){
        fijoVerde = true;
        Serial.println("LED Verde modo fijo ACTIVADO");
      } 
      else if (contador2 == 3){
        fijoVerde = false;
        Serial.println("LED Verde modo fijo DESACTIVADO");
        contador2 = 0; 
      }

      if (!fijoVerde){
        encenderColor(greenPin); 
      }
      else{
        encenderColor(greenPin);            
      }
    }
    
    if (estado2==LOW && !fijoVerde){
      encenderColor(greenPin);
    }
    else if (!fijoVerde){
      apagarColor(greenPin);
    }
}

//funciones interrupción que se ejecutan automáticamente cuando se detecta un flanco FALLING en el botón
void interrupcionBoton1(){
  unsigned long tiempoActual1 = millis(); //guardamos el tiempo desde que se encendió el arduino
  if (tiempoActual1 - ultimoTiempo1 > 5) { //antirrebote 5ms, evita que se cuenten múltiples pulsaciones por el rebote del botón 
   pulsado1 = true;
   ultimoTiempo1 = tiempoActual1; //guardamos este tiempo como la última pulsación registrada
 }
}
void interrupcionBoton2(){ //lo mismo
 unsigned long tiempoActual2 = millis();
 if (tiempoActual2 - ultimoTiempo2 > 5) { 
   pulsado2 = true;
   ultimoTiempo2 = tiempoActual2;
 }
}
