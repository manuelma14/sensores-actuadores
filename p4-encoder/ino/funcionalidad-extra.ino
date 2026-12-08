const int pinBoton = 3; // Pin del botón de medición
const int pinLED = 9; // Pin del LED indicador
const int collector = 2; // Pin del sensor óptico (colector)
// Variables de estado y medición
int contador = 0; // Cuenta de pulsos del sensor
unsigned long ultimoTiempo = 0; // Para el antirrebote
unsigned long tiempoInicio = 0; // Momento en que se inicia la medición
unsigned long tiempoFin = 0; // Momento en que finaliza la medición
bool midiendo = false; // Controla si estamos en proceso de medición

void setup() {
  // Configuración de pines
  pinMode(pinBoton, INPUT); // Botón como entrada
  pinMode(pinLED, OUTPUT); // LED como salida
  pinMode(collector, INPUT); // Sensor como entrada
  // Inicialización comunicación serial
  Serial.begin(9600);
  Serial.println("Sistema de medición RPM iniciado");  
  // Configuración de la interrupción - UNA SOLA VEZ al inicio
  // La interrupción está siempre activa pero solo cuenta cuando midiendo = true
  attachInterrupt(digitalPinToInterrupt(collector), contarPulso, FALLING);
}

void loop() {
  int estadoBoton = digitalRead(pinBoton); // Lectura del estado del botón
  // DETECCIÓN: BOTÓN PRESIONADO (inicio medición)
  if (estadoBoton == LOW && !midiendo) {
    digitalWrite(pinLED, HIGH); // Encender LED indicador
    contador = 0; // Reiniciar contador de pulsos
    tiempoInicio = millis(); // Capturar tiempo de inicio
    midiendo = true; // Activar bandera de medición
    Serial.println("Midiendo RPM...");
  }
  // DETECCIÓN: BOTÓN LIBERADO (fin medición)
  if (estadoBoton == HIGH && midiendo) {
    digitalWrite(pinLED, LOW); // Apagar LED indicador
    tiempoFin = millis(); // Capturar tiempo de finalización
    calculo_rpm(tiempoInicio, tiempoFin, contador); // Calcular y mostrar RPM
    midiendo = false; // Desactivar bandera de medición
  }
}

void calculo_rpm(unsigned long inicio, unsigned long fin, int pulsos) {
  const float N = 4.0; // Número de ranuras   
  // Calcular duración de la medición en segundos
  float tiempoSegundos = (fin - inicio) / 1000.0;
  if (tiempoSegundos <= 0) tiempoSegundos = 0.001; // Evitar división por cero
  // Cálculos intermedios
  float vueltas = pulsos / N; // Convertir pulsos a vueltas completas
  float rpm = (vueltas / tiempoSegundos) * 60.0; // Calcular RPM
  // Mostrar resultados por puerto serial
  Serial.println("----- RESULTADO -----");
  Serial.print("Pulsos capturados: ");
  Serial.println(pulsos);
  Serial.print("Tiempo de medición: ");
  Serial.print(tiempoSegundos);
  Serial.println(" s");
  Serial.print("Velocidad promedio: ");
  Serial.print(rpm);
  Serial.println(" RPM");
  Serial.println("---------------------");
}
void contarPulso() {
  // Solo procesar pulsos si estamos en modo medición activo
  if (midiendo) {
    // Filtro antirrebote por software
    unsigned long tiempoActual = millis();
    if (tiempoActual - ultimoTiempo > 5) { // Misma estructura práctica 3
      contador++; // Incrementar contador de pulsos
      ultimoTiempo = tiempoActual; // Actualizar tiempo del último pulso válido
    }
  }
  // Si no estamos midiendo, la interrupción se ignora
}
