// --- Definição dos Pinos (Mantidos conforme solicitado) ---
const int IN1 = 33; // Motor Esquerdo - Input 1
const int IN2 = 32; // Motor Esquerdo - Input 2
const int IN3 = 25; // Motor Direito - Input 1
const int IN4 = 27; // Motor Direito - Input 2

// --- Ajustes de Intensidade ---
int velAtaque = 180;  // DRV8871 lida bem com correntes maiores
int velBusca = 120;   

void setup() {
  Serial.begin(115200);
  
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  pararMotores();
  Serial.println("DRIVER DRV8871 PRONTO - MODO COMBATE");
}

void loop() {
  // 1. Busca (Giro)
  Serial.println("Buscando...");
  girarEsquerda(velBusca);
  delay(800); 

  // 2. Ataque
  Serial.println("ATAQUE!");
  moverFrente(velAtaque);
  delay(1500);

  // 3. Força Bruta (PWM alto)
  moverFrente(250); 
  delay(1000);

  // 4. Recuo
  moverTras(velBusca);
  delay(600);

  pararMotores();
  delay(1000);
}

// --- FUNÇÕES DE MOVIMENTAÇÃO (Lógica DRV8871) ---

void moverFrente(int vel) {
  // IN1 = PWM, IN2 = LOW (Forward conforme Tabela 1) 
  analogWrite(IN1, vel); 
  digitalWrite(IN2, LOW);
  
  analogWrite(IN3, vel); 
  digitalWrite(IN4, LOW);
}

void moverTras(int vel) {
  // IN1 = LOW, IN2 = PWM (Reverse conforme Tabela 1) 
  digitalWrite(IN1, LOW);
  analogWrite(IN2, vel);
  
  digitalWrite(IN3, LOW);
  analogWrite(IN4, vel);
}

void girarEsquerda(int vel) {
  // Motor Esquerdo para trás, Direito para frente
  digitalWrite(IN1, LOW);
  analogWrite(IN2, vel);
  
  analogWrite(IN3, vel); 
  digitalWrite(IN4, LOW);
}

void girarDireita(int vel) {
  // Motor Esquerdo para frente, Direito para trás
  analogWrite(IN1, vel); 
  digitalWrite(IN2, LOW);
  
  digitalWrite(IN3, LOW);
  analogWrite(IN4, vel);
}

void pararMotores() {
  // IN1 = 0, IN2 = 0 entra em modo Coast/Sleep 
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, LOW);
}