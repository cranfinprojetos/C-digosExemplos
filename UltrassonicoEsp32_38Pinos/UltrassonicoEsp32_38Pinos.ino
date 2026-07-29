// --- Definições de Pinos do Sensor ---
const int trigPin = 33;       
const int echoPin = 32;      

// --- Variáveis de Cálculo ---
long duration;
float distanceCm;
const float SOUND_VELOCITY = 0.034;

// Timer para evitar leituras rápidas demais (eco fantasma)
unsigned long tempoUltimoSensor = 0; 

void setup() {
  Serial.begin(115200);
  
  // Configuração dos pinos do sensor
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT); 
}

void loop() {
  // Executa a leitura apenas a cada 50ms
  if (millis() - tempoUltimoSensor >= 50) {
    tempoUltimoSensor = millis();

    // 1. Envia o pulso (Trigger)
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // 2. Mede o tempo de resposta (Echo)
    // Timeout de 10000 microsegundos (cerca de 1,7 metros)
    duration = pulseIn(echoPin, HIGH, 10000); 
    
    // 3. Calcula a distância
    if (duration == 0) {
      distanceCm = 999; // Se falhar ou estiver fora do alcance
    } else {
      distanceCm = (duration * SOUND_VELOCITY / 2);
    }

    // 4. Exibe o resultado
    Serial.print("Distancia: ");
    Serial.print(distanceCm);
    Serial.println(" cm");
    delay(100);
  }

  // Pequeno delay para estabilidade do sistema
  delay(10); 
}