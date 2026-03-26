#ifndef OV7670_H
#define OV7670_H

#include <Arduino.h>

class OV7670 {
public:
    static void writeRegister(uint8_t reg, uint8_t value);
    static uint8_t readRegister(uint8_t reg);
};

#endif
