#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- CONFIGURAÇÕES OLED ----------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
#define I2C_SDA 13
#define I2C_SCL 4
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---------- PINOS BOTÕES ----------
#define BTN_UP     0   
#define BTN_DOWN   15  
#define BTN_SELECT 12  

int menuIndex = 0;
unsigned long ultimoClique = 0;
const int debounceDelay = 200; // Tempo entre cliques

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA, I2C_SCL);

  if(!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("Erro no Display!");
    for(;;);
  }

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);

  desenharMenu();
  Serial.println("Sistema de Teste Pronto");
}

void loop() {
  // Monitor Serial para depuração (Abra o Serial Monitor!)
  // Se aparecer 0 sem você apertar nada, o pino está com ruído.
  static unsigned long timerSerial = 0;
  if (millis() - timerSerial > 500) {
    Serial.printf("UP(0): %d | DOWN(15): %d | SEL(12): %d\n", 
                  digitalRead(BTN_UP), digitalRead(BTN_DOWN), digitalRead(BTN_SELECT));
    timerSerial = millis();
  }

  verificarBotoes();
}

void desenharMenu() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  
  display.setCursor(30, 0);
  display.println("TESTE BOTOES");
  display.drawFastHLine(0, 10, 128, WHITE);
  
  for(int i = 0; i < 3; i++) {
    display.setCursor(10, 25 + (i * 15));
    if(menuIndex == i) display.print("> ");
    else display.print("  ");
    
    if(i == 0) display.println("OPCAO 1");
    if(i == 1) display.println("OPCAO 2");
    if(i == 2) display.println("OPCAO 3");
  }
  display.display();
}

void verificarBotoes() {
  if (millis() - ultimoClique < debounceDelay) return;

  // Botão DOWN (15)
  if (digitalRead(BTN_DOWN) == LOW) {
    menuIndex++;
    if (menuIndex > 2) menuIndex = 0;
    ultimoClique = millis();
    desenharMenu();
    Serial.println("Botao DOWN apertado");
  }

  // Botão UP (0)
  else if (digitalRead(BTN_UP) == LOW) {
    menuIndex--;
    if (menuIndex < 0) menuIndex = 2;
    ultimoClique = millis();
    desenharMenu();
    Serial.println("Botao UP apertado");
  }

  // Botão SELECT (12)
  else if (digitalRead(BTN_SELECT) == LOW) {
    ultimoClique = millis();
    Serial.println("Botao SELECT apertado");
    display.clearDisplay();
    display.setCursor(20, 30);
    display.print("SELECIONADO: ");
    display.print(menuIndex + 1);
    display.display();
    delay(1000);
    desenharMenu();
  }
}