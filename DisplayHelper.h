#ifndef DISPLAY_HELPER_H
#define DISPLAY_HELPER_H

#define COLOUR_WHITE SH110X_WHITE

// Offset for the text of each pin 
#define DISPLAY_TEXT_OFFSET_X 0
// Offset for the TX circles
#define DISPLAY_TX_OFFSET_X 20
// Offset for the RX circles
#define DISPLAY_RX_OFFSET_X 35

// Where the status text is located
#define DISPLAY_STATUS_X 50
#define DISPLAY_STATUS_Y 10


// Size of each circle
#define DISPLAY_CIRCLE_SIZE 3
// How much each row of circles is offset from the top
#define DISPLAY_CIRCLE_OFFSET_Y 9

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include "Keystone.h"

class DisplayHelper {
  private:
    Adafruit_SH1106G* display;
    KeystoneTX* tx;
    KeystoneRX* rx;
    void drawCircleStatus(Keystone* keystone, String label, int offsetX);

  public:
    DisplayHelper(Adafruit_SH1106G* disp, KeystoneTX* _tx, KeystoneRX* _rx);

    void drawTextStatus();
    void drawTXStatus();
    void drawRXStatus();

    void drawStatus(String text);
};

#endif