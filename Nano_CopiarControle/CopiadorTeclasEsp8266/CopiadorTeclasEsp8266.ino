#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

// Pino D5 no NodeMCU é o GPIO 14
const uint16_t PINO_RECEPTOR = 14; 

// Tamanho do buffer (importante para sinais longos de Ar Condicionado ou Sony)
const uint16_t TAMANHO_BUFFER = 1024;
const uint8_t TIMEOUT = 50; 

IRrecv irrecv(PINO_RECEPTOR, TAMANHO_BUFFER, TIMEOUT, true);
decode_results results;

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn(); // Inicia o receptor
  Serial.println("========================================");
  Serial.println("SCANNER IR PROFISSIONAL - ESP8266");
  Serial.println("Aguardando sinal no pino D5...");
  Serial.println("========================================");
}

void loop() {
  if (irrecv.decode(&results)) {
    // 1. Mostra o Protocolo (Ex: SONY, NEC, SAMSUNG)
    Serial.print("Protocolo: ");
    Serial.print(typeToString(results.decode_type));
    Serial.print(" | Bits: ");
    Serial.println(results.bits);

    // 2. Mostra o código em HEX (para usar no código de envio)
    Serial.print("Codigo (HEX): 0x");
    serialPrintUint64(results.value, HEX);
    Serial.println();

    // 3. Mostra Endereço e Comando separadamente (se o protocolo permitir)
    if (results.decode_type != UNKNOWN) {
      Serial.print("Endereco: 0x");
      Serial.print(results.address, HEX);
      Serial.print(" | Comando: 0x");
      Serial.println(results.command, HEX);
    }

    // 4. Se for UNKNOWN, mostra o código RAW (para copiar e colar)
    else {
      Serial.println("AVISO: Protocolo Desconhecido! Use o formato RAW:");
      Serial.print("uint16_t rawData[");
      Serial.print(results.rawlen - 1);
      Serial.print("] = {");
      for (uint16_t i = 1; i < results.rawlen; i++) {
        Serial.print(results.rawbuf[i] * kRawTick);
        if (i < results.rawlen - 1) Serial.print(", ");
      }
      Serial.println("};");
    }

    Serial.println("----------------------------------------");
    irrecv.resume(); // Recebe o próximo sinal
  }
}