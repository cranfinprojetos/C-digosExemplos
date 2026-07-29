// --- PINOS TESTE (MESMOS DO SEU PROJETO) ---
const int pinoTrigger = 8;
const int pinoEcho = 9;

void setup() {
  // Inicializa a Serial em 115200 (mesma velocidade que você usa)
  Serial.begin(9600);
  
  // Configuração dos pinos
  pinMode(pinoTrigger, OUTPUT);
  pinMode(pinoEcho, INPUT);
  
  Serial.println("--- Iniciando Teste do Sensor Ultrassonico ---");
  Serial.println("Verifique se o VCC esta no 5V (VIN) e o GND esta conectado.");
}

void loop() {
  // 1. Gera o pulso de gatilho (Trigger)
  digitalWrite(pinoTrigger, LOW);
  delayMicroseconds(2);
  digitalWrite(pinoTrigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinoTrigger, LOW);

  // 2. Mede o tempo de resposta (Echo)
  // Adicionamos um timeout de 30000 microssegundos para evitar que o código trave
  long duracao = pulseIn(pinoEcho, HIGH, 30000);

  // 3. Cálculo da distância (Mesma fórmula do seu código)
  // Velocidade do som (0.034 cm/us) dividida por 2 (ida e volta)
  long distancia = duracao * 0.034 / 2;

  // 4. Exibição dos resultados
  if (distancia == 0) {
    Serial.println("Erro: Leitura 0! Verifique fiação ou alimentação (5V).");
  } else {
    Serial.print("Distancia: ");
    Serial.print(distancia);
    Serial.println(" cm");
  }

  delay(200); // Espera curta para facilitar a leitura no monitor
}