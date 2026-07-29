#include <Wire.h>

// Endereço I2C do chip (confirmado pelo seu hardware)
#define APDS9960_ADDR    0x39  

// Registradores de Configuração internos do chip
#define APDS9960_ENABLE  0x80
#define APDS9960_ATIME   0x81
#define APDS9960_CONTROL 0x8F

// Registradores de leitura das cores
#define APDS9960_CDATAL  0x94 // Luz Ambiente (Clear)
#define APDS9960_RDATAL  0x96 // Vermelho
#define APDS9960_GDATAL  0x98 // Verde
#define APDS9960_BDATAL  0x9A // Azul

// Organização dos estados de cor usando uma enumeração (Enum)
enum TipoCor { ESCURO, VERMELHO, VERDE, AZUL, INDEFINIDO };

// Pinos do LED RGB (Constantes para segurança de escopo)
const int PIN_RED   = 9;   
const int PIN_GREEN = 10; 
const int PIN_BLUE  = 11;  

// Controle de tempo não-bloqueante (Otimização de fluxo)
const unsigned long INTERVALO_LEITURA = 150; // Tempo entre leituras em ms
unsigned long tempoAnterior = 0;

// ====================================================================
// VARIÁVEL GLOBAL DO SISTEMA
// ====================================================================
TipoCor corAtual = ESCURO; // Mantém salva a última cor lida pelo sensor

// Funções auxiliares para transmissão de dados I2C
void escreverRegistrador(byte reg, byte val) {
  Wire.beginTransmission(APDS9960_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

uint16_t lerRegistrador16(byte reg) {
  uint16_t valor = 0;
  Wire.beginTransmission(APDS9960_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return 0; // Evita travamento se o barramento falhar
  
  if (Wire.requestFrom(APDS9960_ADDR, 2) == 2) {
    byte baixo = Wire.read();
    byte alto = Wire.read();
    valor = (alto << 8) | baixo; 
  }
  return valor;
}

void inicializarSensor() {
  // Configurações internas do sensor (Tempo de Integração e Ganho)
  escreverRegistrador(APDS9960_ATIME, 0xC0); 
  escreverRegistrador(APDS9960_CONTROL, 0x01); // Ganho de 4x para melhor resposta adaptativa

  // Ativa o Chip (Power ON + Sensor de Luz habilitado)
  escreverRegistrador(APDS9960_ENABLE, 0x03);
}

// Gerencia a atuação física nos pinos do LED RGB
void atualizarLED(TipoCor cor) {
  switch (cor) {
    case VERMELHO:
      analogWrite(PIN_RED, 255); analogWrite(PIN_GREEN, 0);   analogWrite(PIN_BLUE, 0);
      break;
    case VERDE:
      analogWrite(PIN_RED, 0);   analogWrite(PIN_GREEN, 255); analogWrite(PIN_BLUE, 0);
      break;
    case AZUL:
      analogWrite(PIN_RED, 0);   analogWrite(PIN_GREEN, 0);   analogWrite(PIN_BLUE, 255);
      break;
    case ESCURO:
    case INDEFINIDO:
    default:
      analogWrite(PIN_RED, 0);   analogWrite(PIN_GREEN, 0);   analogWrite(PIN_BLUE, 0);
      break;
  }
}

// Realiza a leitura e processamento matemático de dados
TipoCor processarSensorCor() {
  uint16_t ambient_light = lerRegistrador16(APDS9960_CDATAL);
  uint16_t red_light     = lerRegistrador16(APDS9960_RDATAL);
  uint16_t green_light   = lerRegistrador16(APDS9960_GDATAL);
  uint16_t blue_light    = lerRegistrador16(APDS9960_BDATAL);

  if (ambient_light < 30) {
    Serial.print(F("Ambiente: ")); Serial.print(ambient_light);
    Serial.println(F(" -> Escuro / Sem objeto"));
    return ESCURO;
  }

  // MATEMÁTICA INTEIRA: Multiplicação em escala por 10 substitui floats (Velocidade máxima de clock)
  uint32_t R_c = (uint32_t)red_light   * 10;
  uint32_t G_c = (uint32_t)green_light * 9;  // Equivalente ao ganho antigo de 0.9
  uint32_t B_c = (uint32_t)blue_light  * 14; // Equivalente ao ganho antigo de 1.4

  // Exibição de diagnósticos otimizada com a macro F()
  Serial.print(F("R_c: ")); Serial.print(R_c);
  Serial.print(F(" | G_c: ")); Serial.print(G_c);
  Serial.print(F(" | B_c: ")); Serial.print(B_c);
  Serial.print(F(" -> COR: "));

  // Margem de Histerese para evitar oscilações rápidas (Flickering) nas bordas físicas das cores
  const uint32_t MARGEM = 20; 

  if (R_c > G_c + MARGEM && R_c > B_c + MARGEM) {
    Serial.println(F("VERMELHO"));
    return VERMELHO;
  } 
  else if (G_c > R_c + MARGEM && G_c > B_c + MARGEM) {
    Serial.println(F("VERDE"));
    return VERDE;
  } 
  else if (B_c > R_c + MARGEM && B_c > G_c + MARGEM) {
    Serial.println(F("AZUL"));
    return AZUL;
  }

  Serial.println(F("Indefinido"));
  return INDEFINIDO;
}

void setup() {
  Serial.begin(9600);
  Wire.begin(); 
  
  pinMode(PIN_RED, OUTPUT); 
  pinMode(PIN_GREEN, OUTPUT); 
  pinMode(PIN_BLUE, OUTPUT); 
  
  Serial.println(F("---------------------------------------"));
  Serial.println(F(" APDS-9960 Firmware Otimizado Engine   "));
  Serial.println(F("---------------------------------------"));
  
  inicializarSensor();
  delay(200); // Janela segura de inicialização de hardware
}

void loop() {
  unsigned long tempoAtual = millis();

  // Bloco periódico temporizado (Não bloqueia o fluxo global)
  if (tempoAtual - tempoAnterior >= INTERVALO_LEITURA) {
    tempoAnterior = tempoAtual;

    // Atualiza a variável global do sistema com a cor processada
    corAtual = processarSensorCor();
    
    // Atualiza o estado físico do LED RGB
    atualizarLED(corAtual);
  }

  // ====================================================================
  // ESPAÇO LIVRE PARA CONTROLE E TOMADA DE DECISÃO
  // ====================================================================
  // O processador passa por aqui milhares de vezes por segundo. Você pode 
  // ler a variável global 'corAtual' a qualquer momento para agir:

  /*
  if (corAtual == VERDE) {
    // Executar curva para a direita ou desvio estratégico rápido
  } 
  else if (corAtual == VERMELHO) {
    // Comando imediato para travar ou inverter os motores
  }
  */
}