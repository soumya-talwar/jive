#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite img = TFT_eSprite(&tft);
String availableText = "READY TO DANCE";
int scrollSpeed = 3;
int textYPosition = 57;
int textWidth = 0;
int xPos = 0;

void setup() {
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(7);
  textWidth = tft.textWidth(availableText);
  img.createSprite(tft.width(), 56); 
  img.setTextSize(7);
  img.setTextColor(TFT_WHITE);
  xPos = tft.width(); 
}

void loop() {
  img.fillSprite(TFT_BLACK);
  img.drawString(availableText, xPos, 0);
  img.pushSprite(0, textYPosition);
  xPos -= scrollSpeed;
  if (xPos < -textWidth) {
    xPos = tft.width();
  }
  delay(10);
}