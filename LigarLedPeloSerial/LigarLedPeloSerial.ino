int ledPin = 9; //Será a porta de saida, conecte o positivo do led nesse pino com um resistor e o negativo em qualquer GND
int numero = -5;



  void setup(){
    pinMode(ledPin,OUTPUT);
    Serial.begin(9600);

}

void loop() {
  
  if (Serial.available()>0){
    numero = Serial.read();
   
    
  }
if (numero> 0) {
  if (numero == '1'){
    digitalWrite(ledPin,HIGH);
    Serial.println("ligado");
    delay(2000);
    
  }
  else if (numero == '0') {
    digitalWrite(ledPin,LOW);
    Serial.println("desligado");
    delay(2000);
    
  }
}
}
