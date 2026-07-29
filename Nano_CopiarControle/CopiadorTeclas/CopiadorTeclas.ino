#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t PINO_RECEPTOR = 14; // D5 no NodeMCU
IRrecv irrecv(PINO_RECEPTOR);
decode_results results;

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn(); // Inicia o receptor
  Serial.println("Pronto para capturar sinal SONY no D5...");
}

void loop() {
  if (irrecv.decode(&results)) {
    // Exibe o código em HEX e o protocolo
    serialPrintUint64(results.value, HEX);
    Serial.print(" | Bits: ");
    Serial.println(results.bits);
    
    irrecv.resume(); // Prepara para o próximo sinal
  }
}