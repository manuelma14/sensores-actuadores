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

void setup() { 
  //definimos los botones como input
  pinMode(botonpin1, INPUT); 
  pinMode(botonpin2, INPUT);

  //inicializamos pulsado1 y pulsado2 según el estado inicial de los pines (para que no se imprima 1 1 sin pulsar al principio)
  pulsado1 = (digitalRead(botonpin1) == HIGH);
  pulsado2 = (digitalRead(botonpin2) == HIGH);
  
  //y el led rgb como output (que serán controlados por los botones)
  pinMode(greenPin, OUTPUT);
  digitalWrite(greenPin, HIGH);//para que inicien todos apagados
  pinMode(bluePin, OUTPUT); 
  digitalWrite(bluePin, HIGH); 
  
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  Serial.println("Para encender el LED azul pulse el botón 1, para encender el LED verde, el botón 2 \nPara mantener fijo un color pulse dos veces consecutivas el mismo botón"); 
}

//funciones para encender o apagar cada LED (se enciende y apaga así porque es de ánodo común)
void encenderColor(int pin){
   digitalWrite(pin, LOW);
}
void apagarColor(int pin){
   digitalWrite(pin, HIGH);
}

//función principal
void loop() {
  //para que se pueda saber en que estado se encuentra cada botón
  bool estado1 = digitalRead(botonpin1); //para saber en que estado se encuentra
  bool estado2 = digitalRead(botonpin2);
  
  //para el botón1
  //si se ha pulsado el botón
  if(estado1 == LOW){
    if(!pulsado1){//lo mismo que decir pulsado == false 
      pulsado1=true;//marca que ya fue pulsado (para que cuente una única vez por pulsación)

      //para saber si se tiene que fijar o no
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
        contador1 = 0; // reinicia secuencia
      }

      //si no está fijo, que se encienda mientras se pulse
      if(!fijoAzul){
        encenderColor(bluePin);
      }
      else{
        encenderColor(bluePin); // se mantiene encendido fijo
      }
    }
  }
  if(estado1 == HIGH && pulsado1){ //se soltó el botón
    pulsado1 = false; //marca que ya no está pulsado
    //si no está fijo,apagar al soltar
    if(!fijoAzul){
        apagarColor(bluePin);
     }
  }
  
 
  //lo mismo para el botón 2 
   if(estado2 == LOW){
    if(!pulsado2){ 
      pulsado2=true;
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
  }
  
  if(estado2 == HIGH && pulsado2){ //se soltó el botón
    pulsado2 = false; //marca que ya no está pulsado
    if(!fijoVerde){
        apagarColor(greenPin);
     }
  }

  delay(50); //pequeño antirrebote
}
