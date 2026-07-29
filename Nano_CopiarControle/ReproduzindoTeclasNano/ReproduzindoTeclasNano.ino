// Livre compartilhamento e uso não comercial.
// Código desenvolvido em 22/04/2026 por Davi Vieira da Silva
// Instagram para mais projetos: ccranfin

#include <Arduino.h>
#define IR_SEND_PIN 3 
#include <IRremote.hpp>

// Dados do protocolo SONY (Padrão para Start/Stop de competição)
const uint8_t endereco = 0x97;
const uint8_t comandos[] = {0x25, 0x26, 0x27};

void setup() {
  Serial.begin(115200);
  
  // Garante que o pino IR comece em nível baixo
  pinMode(IR_SEND_PIN, OUTPUT);
  digitalWrite(IR_SEND_PIN, LOW);

  // Inicializa o transmissor no pino 3 (D3 no Nano / RX no NodeMCU)
  IrSender.begin(IR_SEND_PIN); 
  
  Serial.println("========================================");
  Serial.println("SISTEMA IR SONY - SOMENTE SERIAL");
  Serial.println("Envie '1', '2' ou '3' no terminal");
  Serial.println("========================================");
}

// Função centralizada para envio do sinal
void dispararIR(int indice) {
  Serial.print(">> Comando detectado. Disparando 0x");
  Serial.println(comandos[indice], HEX);

  // Estabilização do pino antes do envio
  digitalWrite(IR_SEND_PIN, LOW);
  delay(100); 

  // Envio Sony: 1 original + 2 repetições (padrão de segurança)
  IrSender.sendSony(endereco, comandos[indice], 2, 15);
  
  // Delay de segurança pós-envio
  delay(200); 
  
  // Feedback visual no LED da placa
  digitalWrite(LED_BUILTIN, HIGH);
  delay(100);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.println("Sinal enviado com sucesso!");
}

void loop() {
  // Controle exclusivo via Serial Monitor
  if (Serial.available() > 0) {
    char entrada = Serial.read();
    
    // Limpa o buffer para evitar disparos acidentais por caracteres extras (\n ou \r)
    while(Serial.available() > 0) Serial.read(); 

    if (entrada == '1') {
      dispararIR(0);
    } 
    else if (entrada == '2') {
      dispararIR(1);
    } 
    else if (entrada == '3') {
      dispararIR(2);
    }
  }
}