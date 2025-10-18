#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include "DisplayHelper.h"
#include "Keystone.h"

DisplayHelper::DisplayHelper(Adafruit_SH1106G* disp, KeystoneTX* _tx, KeystoneRX* _rx) {
  display = disp;
  tx = _tx;
  rx = _rx;
}

void DisplayHelper::drawTextStatus() {
  display->setTextColor(COLOUR_WHITE);
  display->setTextSize(1);

  for (int i = 0; i < 8; i++) {
    display->setCursor(
      DISPLAY_TEXT_OFFSET_X,
      (DISPLAY_CIRCLE_OFFSET_Y) + i * (DISPLAY_CIRCLE_SIZE * 2)
    );
    display->print(String(i + 1));
  } 
}

void DisplayHelper::drawCircleStatus(Keystone* keystone, String label, int offsetX) {
  display->setTextColor(COLOUR_WHITE);
  display->setTextSize(1);
  
  display->setCursor(offsetX - 5, 0);
  display->print(label);

  for (int i = 0; i < 8; i++) {
    // read logical pin
    uint8_t pinStatus = keystone->read(i + 1);

    int y = (DISPLAY_CIRCLE_OFFSET_Y + DISPLAY_CIRCLE_SIZE) + i * (DISPLAY_CIRCLE_SIZE * 2);

    if (pinStatus == HIGH) {
      display->fillCircle(
        offsetX, y,
        DISPLAY_CIRCLE_SIZE,
        COLOUR_WHITE
      );
    } else {
      display->drawCircle(
        offsetX, y,
        DISPLAY_CIRCLE_SIZE,
        COLOUR_WHITE
      );
    }
  }
}

void DisplayHelper::drawTXStatus() {
  drawCircleStatus(tx, "TX", DISPLAY_TX_OFFSET_X);
}

void DisplayHelper::drawRXStatus() {
  drawCircleStatus(rx, "RX", DISPLAY_RX_OFFSET_X);
}

void DisplayHelper::drawStatus(String text) {
  display->setTextColor(COLOUR_WHITE);
  display->setTextSize(1);

  display->setCursor(
    DISPLAY_STATUS_X,
    DISPLAY_STATUS_Y
  );

  display->print(text);
}
