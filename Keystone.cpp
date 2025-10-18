#include <Arduino.h>
#include "Keystone.h"

// This file implements the methods defined in Keystone.h

// Keystone
Keystone::Keystone(KeystoneMap* mappings, size_t count) {
  maps = mappings;
  mapCount = count;
}

KeystoneMap* Keystone::getLogicalData(uint8_t logicalPin) {
  for (size_t i = 0; i < mapCount; i++) {
    if (maps[i].logical == logicalPin) {
      return &maps[i];
    }
  }
  return nullptr;
}

uint8_t Keystone::read(uint8_t logical) {
  KeystoneMap* map = getLogicalData(logical);
  if (!map) return 0;

  if (map->isAnalog) {
    return analogRead(map->physicalPin) > ANALOG_THRESHOLD;
  }
  
  return digitalRead(map->physicalPin) == HIGH;
}

// Keystone RX
void KeystoneRX::setup() {
  for (size_t i = 0; i < mapCount; i++) {
    KeystoneMap* map = &maps[i];
    if (!map->isAnalog) {
      pinMode(map->physicalPin, INPUT);
    }
  }
}

// Keystone TX
void KeystoneTX::setup() {
  for (size_t i = 0; i < mapCount; i++) {
    KeystoneMap* map = &maps[i];
    if (!map->isAnalog) {
      pinMode(map->physicalPin, OUTPUT);
      digitalWrite(map->physicalPin, LOW);
    }
  }
}

void KeystoneTX::write(uint8_t logical, uint8_t value) {
  KeystoneMap* map = getLogicalData(logical);

  if (!map || map->isAnalog) {
    return;
  }

  digitalWrite(map->physicalPin, value);
}