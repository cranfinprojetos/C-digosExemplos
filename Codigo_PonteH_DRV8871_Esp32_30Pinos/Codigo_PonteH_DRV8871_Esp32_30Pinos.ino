// --- Nova Configuração de Pinos PWM ---
//const int IN1 = 5; // Motor Esquerdo A
//const int IN2 = 9; // Motor Esquerdo B
const int IN1 = 11; // Motor Esquerdo A
const int IN2 = 10; // Motor Esquerdo B
const int IN3 = 3; // Motor Direito A
const int IN4 = 6; // Motor Direito B

// Velocidade baixa para teste (0 a 255)
// Para um N20 de 40 RPM, 120 já deve ser suficiente para vencer a inércia
int vel = 200; 

void setup() {
  Serial.begin(115200);
  
  pinMode(IN1, OUTPUT); 
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); 
  pinMode(IN4, OUTPUT);

  pararMotores();
  Serial.println("ENGREBOTS - MODO PWM (N20 40RPM)");
}

void loop() {
  Serial.println("Avante Suave...");
  moverFrente();
  delay(2000);

  pararMotores();
  delay(500);

  Serial.println("Recuo Suave...");
  moverTras();
  delay(2000);

  pararMotores();
  delay(1000);
}

// --- Funções com PWM (Soft Movement) ---

void moverFrente() {
  // Motor Esquerdo
  analogWrite(IN1, vel);
  digitalWrite(IN2, LOW);
  
  // Motor Direito
  analogWrite(IN3, vel);
  digitalWrite(IN4, LOW);
}

void moverTras() {
  // Motor Esquerdo
  digitalWrite(IN1, LOW);
  analogWrite(IN2, vel);
  
  // Motor Direito
  digitalWrite(IN3, LOW);
  analogWrite(IN4, vel);
}

void pararMotores() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, LOW);
}