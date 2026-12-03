
#include <TFT_eSPI.h>
#include <LittleFS.h>
#include <SPI.h>
#include "esp_sleep.h"

#define STATE_BUTTON 0
#define POWER_BUTTON 14

bool isAvailable = true;

bool lastStateButton = HIGH;
bool lastPowerButton = HIGH;

unsigned long lastStateDebounce = 0;
unsigned long lastPowerDebounce = 0;

const unsigned long debounceDelay = 50;

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite img = TFT_eSprite(&tft);
TFT_eSprite marquee = TFT_eSprite(&tft);

String currentText = "";

int scrollSpeed = 8;
int textYPosition = 0;

int textWidth = 0;
int repeatWidth = 0;
int xPos = 0;

const int textGap = 50;

void goToSleep() {
  while (digitalRead(POWER_BUTTON) == LOW) {
    delay(10);
  }
  tft.writecommand(TFT_DISPOFF);
  tft.writecommand(TFT_SLPIN);
  esp_sleep_enable_ext0_wakeup(
    (gpio_num_t)POWER_BUTTON, 0
  );
  delay(100);
  esp_deep_sleep_start();
}

void buildMarquee() {
  currentText = isAvailable
    ? "let's dance !!!"
    : "ask later :(";
  int fontHeight = marquee.fontHeight();
  textWidth = marquee.textWidth(currentText);
  repeatWidth = textWidth + textGap;
  marquee.deleteSprite();
  tft.setAttribute(PSRAM_ENABLE, true);
  marquee.setColorDepth(16);
  void* buffer = marquee.createSprite(
    repeatWidth,
    tft.height()
  );
  if (buffer == nullptr) {
    Serial.println("Marquee allocation failed!");
    Serial.print("Free PSRAM: ");
    Serial.println(ESP.getFreePsram());
    while (true) {
      delay(1000);
    }
  }
  uint16_t bgColor = isAvailable
    ? TFT_MAGENTA
    : TFT_BLACK;

  uint16_t textColor = isAvailable
    ? TFT_PINK
    : TFT_PINK;

  marquee.fillSprite(bgColor);
  marquee.setTextColor(textColor);
  textYPosition =
    (tft.height() - fontHeight) / 2 + 10;
  marquee.drawString(
    currentText,
    0,
    textYPosition
  );
  xPos = tft.width();
  Serial.println("Marquee built!");
  Serial.print("Marquee dimensions: ");
  Serial.print(repeatWidth);
  Serial.print(" x ");
  Serial.println(tft.height());
  Serial.print("Free PSRAM remaining: ");
  Serial.println(ESP.getFreePsram());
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
      buildMarquee();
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
      goToSleep();
    }
    if (powerReading == HIGH) {
      powerButtonPressed = false;
    }
  }
  lastPowerButton = powerReading;
}

void setup() {
  pinMode(STATE_BUTTON, INPUT_PULLUP);
  pinMode(POWER_BUTTON, INPUT_PULLUP);
  pinMode(15, OUTPUT);
  digitalWrite(15, HIGH);
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1);
  Serial.println();
  Serial.println("Starting Jive display...");
  Serial.print("PSRAM found: ");
  Serial.println(ESP.getPsramSize());
  Serial.print("Free PSRAM: ");
  Serial.println(ESP.getFreePsram());
  if (ESP.getPsramSize() == 0) {
    Serial.println("ERROR: PSRAM not detected!");
    while (true) {
      delay(1000);
    }
  }
  if (!LittleFS.begin(false)) {
    Serial.println("LittleFS mount failed!");
    while (true) {
      delay(1000);
    }
  }
  Serial.println("LittleFS mounted!");
  marquee.loadFont("googlesans150", LittleFS);
  Serial.print("Font height: ");
  Serial.println(marquee.fontHeight());
  Serial.print("Text width: ");
  Serial.println(marquee.textWidth("let's dance !!!"));
  tft.setAttribute(PSRAM_ENABLE, true);
  img.setColorDepth(16);
  void* screenBuffer = img.createSprite(
    tft.width(),
    tft.height()
  );
  if (screenBuffer == nullptr) {
    Serial.println("Screen sprite allocation failed!");
    while (true) {
      delay(1000);
    }
  }
  buildMarquee();
}

void loop() {
  static unsigned long lastFrame = 0;
  if (millis() - lastFrame < 16) {
    return;
  }
  lastFrame = millis();
  handleButtons();
  uint16_t bgColor = isAvailable
    ? TFT_MAGENTA
    : TFT_BLACK;
  img.fillSprite(bgColor);
  marquee.pushToSprite(
    &img,
    xPos,
    0
  );
  marquee.pushToSprite(
    &img,
    xPos + repeatWidth,
    0
  );
  img.pushSprite(0, 0);
  xPos -= scrollSpeed;
  if (xPos <= -repeatWidth) {
    xPos += repeatWidth;
  }
}

