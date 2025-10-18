// This ensures it cannot be included multiple times into a file
#ifndef KEYSTONE_H
#define KEYSTONE_H

#include <Arduino.h>

// when reading analog pins if the value is above this threshold it's considered active
#define ANALOG_THRESHOLD 512

struct KeystoneMap {
  // Pin on the keystone
  uint8_t logical;
  // Pin on the arduino
  uint8_t physicalPin;
  // If the pin is analog (RX only)
  bool isAnalog;
};

class Keystone {
  protected:
    // Pointer to array
    KeystoneMap *maps;
    // Entries in maps array
    size_t mapCount;

    // Returns the data about a logical pin
    KeystoneMap* getLogicalData(uint8_t logicalPin);
  
  public:
    Keystone(KeystoneMap *mappings, size_t count);
    
    uint8_t read(uint8_t logical);
};


class KeystoneRX : public Keystone {
  public:
    using Keystone::Keystone; // inherit constructor

    void setup();
};

class KeystoneTX : public Keystone {
  public:
    using Keystone::Keystone; // inherit constructor

    void setup();
    void write(uint8_t logical, uint8_t value);
};

#endif