// Libs for screen
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C

#define BUTTON_PIN 1

// Delay on the waiting screen for a refresh
#define WAITING_SCREEN_DELAY 150

// Delay between testing each pin
#define TESTING_DELAY 500

#include "Keystone.h"
#include "DisplayHelper.h"

KeystoneMap mapTX[] = {
  // logical, physical, isAnalog
  { 1, 2, false },
  { 2, 3, false },
  { 3, 4, false },
  { 4, 6, false },
  { 5, 7, false },
  { 6, 5, false },
  { 7, 9, false },
  { 8, 8, false }
};

KeystoneMap mapRX[] = {
  // logical, physical, isAnalog
  { 1, 10, false },
  { 2, 11, false },
  { 3, 12, false },
  { 4, A0, true },
  { 5, A1, true },
  { 6, A6, true },
  { 7, A3, true },
  { 8, A2, true }
};

KeystoneTX tx(mapTX, sizeof(mapTX) / sizeof(mapTX[0]));
KeystoneRX rx(mapRX, sizeof(mapRX) / sizeof(mapRX[0]));

// Create screen object
// -1 is reset pin, which we do not have or need
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DisplayHelper displayHelper(&display, &tx, &rx);

bool isTesting = false;
bool isResults = false;
// Logical pin
int currentPin = 0;
// TX -> RX Pins
int wiringResults[8][8];

void setup() {
  display.begin(SCREEN_ADDRESS, true);

  display.clearDisplay();

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  tx.setup();
  rx.setup();

  // Initialize all to 0
  for (int tx = 0; tx < 8; tx++) {
    for (int rx = 0; rx < 8; rx++) {
      wiringResults[tx][rx] = 0;
    }
  }
}

void drawMainDisplayElements() {
  displayHelper.drawTextStatus();
  displayHelper.drawTXStatus();
  displayHelper.drawRXStatus();
}


void loop() {
  display.clearDisplay();

  if (isResults) {
    // Display results
    display.setCursor(0, 0);
    
    for (int txPin = 0; txPin < 8; txPin++) {
      display.print(String(txPin + 1) + " -> ");
      for (int rxPin = 0; rxPin < 8; rxPin++) {
        if (wiringResults[txPin][rxPin] == 0) continue;
        display.print(String(rxPin + 1) + " ");
      }
      display.print("\n");
    }
  } else {
    drawMainDisplayElements();
  }

  if (!isTesting) {
    // Check if btn is pressed
    if (digitalRead(BUTTON_PIN) == LOW) {
      isResults = false;
      isTesting = true;
      currentPin = 1;
    }

    if (!isResults) {
      displayHelper.drawStatus("Waiting");
    }

    display.display();
    delay(WAITING_SCREEN_DELAY);
    return;
  }

  displayHelper.drawStatus("Testing (# " + String(currentPin) + ")");

  // Test the pin
  tx.write(currentPin, HIGH);
  // Let signal settle, as chatgpt has suggested
  delay(5);
  drawMainDisplayElements();

  // Read all other pins
  for (int i = 0; i < 8; i++) {
    uint8_t status = rx.read(i + 1);
    // current pin is logical
    wiringResults[currentPin - 1][i] = status;
  }

  tx.write(currentPin, LOW);
  drawMainDisplayElements();
  
  if (currentPin == 8) {
    isTesting = false;
    isResults = true;
  }

  currentPin++;
  display.display();
  delay(TESTING_DELAY);
}
