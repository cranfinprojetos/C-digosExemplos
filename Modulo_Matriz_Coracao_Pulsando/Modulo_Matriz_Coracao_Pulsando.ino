// É preciso instalar a biblioteca LedControl, disponível no gerenciador de bibliotecas do Arduino
#include "LedControl.h"

byte c1[8] = {B00000000,B01100110,B11111111,B11111111,B01111110,B00111100,B00011000,B00000000};
byte c2[8] = {B00000000,B00000000,B01100110,B01111110,B00111100,B00011000,B00000000,B00000000};
byte c3[8] = {B00000000,B00000000,B00000000,B00100100,B00011000,B00000000,B00000000,B00000000};

LedControl lc = LedControl(12,11,10,1);

void setup() {
  lc.shutdown(0,false);
  lc.setIntensity(0,15);
  lc.clearDisplay(0);
}

void escrita(){
  for(int i = 0; i < 8; i++){
    lc.setRow(0, i, c1[i]);
  }
  delay(300);
  for(int i = 0; i < 8; i++){
    lc.setRow(0, i, c2[i]);
  }
  delay(100);
  for(int i = 0; i < 8; i++){
    lc.setRow(0, i, c3[i]);
  }
  delay(100);
  for(int i = 0; i < 8; i++){
    lc.setRow(0, i, c2[i]);
  }
  delay(100);
}

void loop() { 
  escrita();
}
