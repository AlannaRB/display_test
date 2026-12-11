// LilyGO T-Display (ESP32): 1.14" ST7789 (135x240) on SPI.
// Press GPIO35 to count, BOOT (GPIO0) to reset the count.
#include <TFT_eSPI.h>

#define PIN_BUTTON_RESET 0
#define PIN_BUTTON_COUNT 35

TFT_eSPI tft;
int count = 0;

void draw() {
  tft.fillScreen(TFT_BLACK); //clear screen reset to black
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("T-Display", 12, 10, 4);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("GPIO35: count  BOOT: reset", 12, 44, 2);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.drawNumber(count, 12, 76, 7);
}

void setup() {
  pinMode(PIN_BUTTON_RESET, INPUT_PULLUP);
  pinMode(PIN_BUTTON_COUNT, INPUT);
  Serial.begin(115200);

  tft.init();
  tft.setRotation(3);
  draw();
  Serial.println("T-Display ready");
}

void loop() {
  if (digitalRead(PIN_BUTTON_COUNT) == LOW) {
    count++;
    draw();
    Serial.printf("count = %d\n", count);
    while (digitalRead(PIN_BUTTON_COUNT) == LOW) delay(10);
  }
  if (digitalRead(PIN_BUTTON_RESET) == LOW && count != 0) {
    count = 0;
    draw();
    while (digitalRead(PIN_BUTTON_RESET) == LOW) delay(10);
  }
  delay(10);
}
