#ifndef EEPROM_MANAGER_H
#define EEPROM_MANAGER_H

#include <Arduino.h>
#include <EEPROM.h>
#include "../config/Config.h"

class EEPROMManager {
public:
    EEPROMManager();

    bool begin();
    bool saveCalibration(const uint16_t* middlePositions);
    bool loadCalibration(uint16_t* middlePositions);
    bool hasValidCalibration();
    void clearCalibration();

private:
    static const uint32_t MAGIC_NUMBER = 0xCAFEBABE;
    static const size_t EEPROM_SIZE = 256;
    static const size_t MAGIC_ADDRESS = 0;
    static const size_t DATA_ADDRESS = sizeof(MAGIC_NUMBER);

    bool initialized;

    uint32_t calculateChecksum(const uint16_t* data, size_t count);
};

#endif
