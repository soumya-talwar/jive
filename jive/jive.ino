#include <TFT_eSPI.h>
#include <SPI.h>

#define STATE_BUTTON 0
#define POWER_BUTTON 14

bool isAvailable = true;
bool displayOn = true;

bool lastStateButton = HIGH;
bool lastPowerButton = HIGH;

unsigned long lastStateDebounce = 0;
unsigned long lastPowerDebounce = 0;

const unsigned long debounceDelay = 50;

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite img = TFT_eSprite(&tft);

String currentText = isAvailable
  ? "ASK ME TO DANCE"
  : "ASK ME LATER";
int scrollSpeed = 3;
int textYPosition = 57;
int textWidth = 0;
int xPos = 0;

void setup() {
  pinMode(STATE_BUTTON, INPUT_PULLUP);
  pinMode(POWER_BUTTON, INPUT_PULLUP);
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(TFT_PINK);
  tft.setTextSize(7);
  textWidth = tft.textWidth(currentText);
  img.createSprite(tft.width(), 56); 
  img.setTextSize(7);
  img.setTextColor(TFT_BLACK);
  xPos = tft.width(); 
}

void handleButtons() {
  bool stateReading = digitalRead(STATE_BUTTON);
  bool powerReading = digitalRead(POWER_BUTTON);
  if (stateReading != lastStateButton) {
    lastStateDebounce = millis();
  }
  if ((millis() - lastStateDebounce) > debounceDelay) {
    static bool stateButtonPressed = false;
    if (stateReading == LOW && !stateButtonPressed) {
      stateButtonPressed = true;
      isAvailable = !isAvailable;
      xPos = tft.width();
    }
    if (stateReading == HIGH) {
      stateButtonPressed = false;
    }
  }
  lastStateButton = stateReading;

  if (powerReading != lastPowerButton) {
    lastPowerDebounce = millis();
  }
  if ((millis() - lastPowerDebounce) > debounceDelay) {
    static bool powerButtonPressed = false;
    if (powerReading == LOW && !powerButtonPressed) {
      powerButtonPressed = true;
      displayOn = !displayOn;
      if (displayOn) {
        digitalWrite(38, HIGH);
      } else {
        digitalWrite(38, LOW);
      }
    }
    if (powerReading == HIGH) {
      powerButtonPressed = false;
    }
  }
  lastPowerButton = powerReading;
}

void loop() {
  handleButtons();
  if (!displayOn) {
    delay(10);
    return;
  }
  currentText = isAvailable
  ? "ASK ME TO DANCE"
  : "ASK ME LATER";
  img.fillSprite(TFT_PINK);
  img.drawString(currentText, xPos, 0);
  img.pushSprite(0, textYPosition);
  xPos -= scrollSpeed;
  if (xPos < -textWidth) {
    xPos = tft.width();
  }
  delay(10);
}
