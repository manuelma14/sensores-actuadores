const int pin_reed_switch = 2;
const int led_rojo = 10;

volatile bool cerca = false;

int contador = 0;

unsigned long ultimoTiempo = 0;
unsigned long segundos = 0;

void setup() { 
  //definimos el red_switch como input, y el led como output
  pinMode(pin_reed_switch, INPUT); 
  pinMode(led_rojo, OUTPUT);

  digitalWrite(led_rojo, LOW);//para que inicie apagado
  
  attachInterrupt(digitalPinToInterrupt(pin_reed_switch), interrupcionReedSwitch, FALLING); // explicado anteriormente en el resumen

  //para que se pueda interactuar con la consola
  Serial.begin(9600);
}

//función principal
void loop() {
  bool estado = digitalRead(pin_reed_switch); //variable que guarde el estado del reed_switch
  if(estado == LOW){ //si tiene cerca al imán que se encienda el led
    digitalWrite(led_rojo, HIGH);
    if(cerca==true && segundos!=0 && contador > 2){ //anti-rebote
      cerca = false;
      Serial.print("ÚLTIMA DETECCIÓN HACE ");
      Serial.print(segundos);
      Serial.println(" SEGUNDOS.");
    }
  }

  if(estado == HIGH){ //si no tiene cerca al imán que se apague el led
    digitalWrite(led_rojo, LOW);
  }
}

void interrupcionReedSwitch(){
  unsigned long tiempoActual = millis();
  if (tiempoActual - ultimoTiempo > 10) { //anti-rebote: 10ms
    segundos=(tiempoActual-ultimoTiempo)/1000;
    ultimoTiempo=tiempoActual;
    cerca = true;
    contador++; // evitar primera impresión cuando aún no hemos puesto el imán
  }
}
