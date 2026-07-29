#define MOT_ESQ_1 5 
#define MOT_ESQ_2 6 
#define MOT_DIR_1 9 
#define MOT_DIR_2 10

int vel = 200; // Velocidade de 0 a 255

void setup() {
  pinMode(MOT_ESQ_1, OUTPUT);
  pinMode(MOT_ESQ_2, OUTPUT);
  pinMode(MOT_DIR_1, OUTPUT);
  pinMode(MOT_DIR_2, OUTPUT);
}

void loop() {
  // Exemplo de estratégia de sumô
  //procurar(); 
  frente();
delay(2000);
parar();
delay(100);
  tras();
  delay(2000);
}

// --- FUNÇÕES DE MOVIMENTO ---

void frente() {
  // Para ir para frente: um pino PWM e o outro obrigatoriamente 0
  analogWrite(MOT_ESQ_1, vel);
  digitalWrite(MOT_ESQ_2, LOW);
  analogWrite(MOT_DIR_1, vel);
  digitalWrite(MOT_DIR_2, LOW);
}

void tras() {
  digitalWrite(MOT_ESQ_1, LOW);
  analogWrite(MOT_ESQ_2, vel);
  digitalWrite(MOT_DIR_1, LOW);
  analogWrite(MOT_DIR_2, vel);
}

void esquerda() {
  // Gira no próprio eixo: esquerda para trás, direita para frente
  digitalWrite(MOT_ESQ_1, LOW);
  analogWrite(MOT_ESQ_2, vel);
  analogWrite(MOT_DIR_1, vel);
  digitalWrite(MOT_DIR_2, LOW);
}

void direita() {
  // Gira no próprio eixo: esquerda para frente, direita para trás
  analogWrite(MOT_ESQ_1, vel);
  digitalWrite(MOT_ESQ_2, LOW);
  digitalWrite(MOT_DIR_1, LOW);
  analogWrite(MOT_DIR_2, vel);
}

void parar() {
  digitalWrite(MOT_ESQ_1, LOW);
  digitalWrite(MOT_ESQ_2, LOW);
  digitalWrite(MOT_DIR_1, LOW);
  digitalWrite(MOT_DIR_2, LOW);
}

void procurar() {
  // No sumô, a busca geralmente é um giro constante
  direita();
}