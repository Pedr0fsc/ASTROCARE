#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Configurações do display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

// Intervalo de atualização em milissegundos
unsigned long updateInterval = 1000;  // 1 segundo
unsigned long lastUpdate = 0;

// Funções para randomização de sensores
float randomTemperature() {
  return random(360, 380) / 10.0;
}  // 36.0°C a 38.0°C
int randomBPM() {
  return random(60, 101);
}  // 60 a 100 bpm
int randomSpO2() {
  return random(95, 101);
}  // 95 a 100%

void setup() {
  Serial.begin(9600);

  // Inicializa display
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("Falha ao inicializar SSD1306"));
    for (;;)
      ;
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastUpdate >= updateInterval) {
    lastUpdate = currentMillis;

    // Gera valores randomizados
    float temp = randomTemperature();
    int bpm = randomBPM();
    int spo2 = randomSpO2();
    String movimento = "Nao";

    // Cabeçalho
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(35, 0);
    display.println("ASTROCARE");

    // Linha divisora
    display.drawLine(0, 10, SCREEN_WIDTH, 10, SSD1306_WHITE);

    // Valores dos sensores
    display.setCursor(0, 15);
    display.print("TEMP: ");
    display.print(temp, 1);
    display.println(" C");

    display.setCursor(0, 25);
    display.print("BPM: ");
    display.println(bpm);

    display.setCursor(0, 35);
    display.print("SpO2: ");
    display.print(spo2);
    display.println(" %");

    display.setCursor(0, 45);
    display.print("Movimento: ");
    display.println(movimento);

    // Atualiza display
    display.display();
  }
}
