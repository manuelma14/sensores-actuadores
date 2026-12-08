
const int collector = 2; //pin del collector
int contador = 0; //cada vez que pasa por una ranura
unsigned long ultimoTiempo = 0;
unsigned long t = 10000; //cada 10 segundos
bool yaCalculado = false;//variable para que no se meta dos veces en el calculo

void setup() { 
  //definimos el collector como input
  pinMode(collector, INPUT); 
  //para que se pueda interactuar con la consola
  Serial.begin(9600);
  //Serial.println("Comenzamos"); 
  attachInterrupt(digitalPinToInterrupt(collector), contarPulso, FALLING);
}

//función principal
void loop() {
  unsigned long tiempo=millis(); //que se guarde el tiempo que lleva el programa funcionando 
  //!yaCalculado --> para que no se imprima dos veces (porque el loop se repite cada tan poco siempre que se ejecuta 2 veces en un mismo tiempo
  //tiempo>=t --> por si el loop pasa de 9999 a 10001 y no se ajecuta en exactamente 10000
  if (!yaCalculado && tiempo>=t) { //si han pasado 10 segundos y aún no ha entrado al loop 
    calculo_rpm();
    yaCalculado = true;//ya se ejecutó
  }
}

void calculo_rpm(){
  const float N = 4.0;  //número de ranuras del disco
  float rpm = (contador / N) * (60.0 / 10.0);  // rpm = (vueltas / tiempo_minutos) que calcule el rpm 
  Serial.print("Pulsos: ");
  Serial.println(contador);
  Serial.print("Velocidad: ");
  Serial.print(rpm);
  Serial.println(" rpm");
}

void contarPulso(){ //función que desprecie todo lo que no son pulsos (antirrebote)
  unsigned long tiempoActual = millis(); 
 if (tiempoActual - ultimoTiempo > 5) { // Anti-rebote: 5ms
   contador++;
   ultimoTiempo = tiempoActual;
 }
}
