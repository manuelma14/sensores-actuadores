const int collector = 2; // debemos usar el pin 2 debido a la especificación
int estado_collector = 0; // mide el estado del colector

void setup() { 
  //definimos el collector como input
  pinMode(collector, INPUT); 
  
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  //Serial.println("Comenzamos"); 
}

// función principal
void loop() {
  estado_collector = digitalRead(collector); // lectura del colector
  Serial.println(estado_collector); // impresión del estado en númerico
    if(estado_collector == LOW){
      Serial.println("Pasa la luz");
    }
    else if(estado_collector == HIGH){
      Serial.println("Luz interrumpida");
    }
    delay(300);
}
