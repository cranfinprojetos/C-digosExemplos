int pushbutton = 9; // declara o push button na porta 2
int led = 13; // declara led na porta 7
bool estadoled = 0; // variavel de controle
int vela = 6;
void setup()
{
  pinMode(pushbutton, INPUT_PULLUP); // define o pino do botao como entrada 
  pinMode(led, OUTPUT);// define LED como saida 
  pinMode (vela,OUTPUT);
  digitalWrite(led,HIGH);
}
 
void loop()
{
  if(digitalRead(pushbutton) == LOW) // Se o botão for pressionado
  {
    estadoled = !estadoled; // troca o estado do LED
    digitalWrite(led, estadoled);
    while(digitalRead(pushbutton) == LOW);
    delay(100);       
  }    
}
