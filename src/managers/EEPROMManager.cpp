#include "EEPROMManager.h"

const uint32_t EEPROMManager::MAGIC_NUMBER;
const size_t EEPROMManager::EEPROM_SIZE;
const size_t EEPROMManager::MAGIC_ADDRESS;
const size_t EEPROMManager::DATA_ADDRESS;

EEPROMManager::EEPROMManager() : initialized(false) {
}

bool EEPROMManager::begin() {
    if (!EEPROM.begin(EEPROM_SIZE)) {
        Serial.println("ERROR: Failed to initialize EEPROM");
        return false;
    }
    initialized = true;
    Serial.println("EEPROM initialized");
    return true;
}

bool EEPROMManager::saveCalibration(const uint16_t* middlePositions) {
    if (!initialized) {
        Serial.println("ERROR: EEPROM not initialized");
        return false;
    }

    Serial.println("Saving calibration to EEPROM...");

    EEPROM.put(MAGIC_ADDRESS, MAGIC_NUMBER);
    size_t address = DATA_ADDRESS;
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        EEPROM.put(address, middlePositions[i]);
        address += sizeof(uint16_t);
    }
    uint32_t checksum = calculateChecksum(middlePositions, Config::NUM_SERVOS);
    EEPROM.put(address, checksum);

    if (!EEPROM.commit()) {
        Serial.println("ERROR: Failed to commit EEPROM");
        return false;
    }

    Serial.println("Calibration saved to EEPROM successfully");
    return true;
}

bool EEPROMManager::loadCalibration(uint16_t* middlePositions) {
    if (!initialized) {
        Serial.println("ERROR: EEPROM not initialized");
        return false;
    }

    uint32_t magic;
    EEPROM.get(MAGIC_ADDRESS, magic);
    if (magic != MAGIC_NUMBER) {
        Serial.println("No valid calibration data found in EEPROM");
        return false;
    }

    size_t address = DATA_ADDRESS;
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        EEPROM.get(address, middlePositions[i]);
        address += sizeof(uint16_t);
    }

    uint32_t storedChecksum;
    EEPROM.get(address, storedChecksum);
    uint32_t calculatedChecksum = calculateChecksum(middlePositions, Config::NUM_SERVOS);

    if (storedChecksum != calculatedChecksum) {
        Serial.println("ERROR: EEPROM data corrupted (checksum mismatch)");
        return false;
    }

    Serial.println("Calibration loaded from EEPROM successfully");

    Serial.println("Loaded calibration values:");
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        Serial.print("  Servo ");
        Serial.print(i);
        Serial.print(" middle: ");
        Serial.println(middlePositions[i]);
    }

    return true;
}

bool EEPROMManager::hasValidCalibration() {
    if (!initialized) {
        return false;
    }

    uint32_t magic;
    EEPROM.get(MAGIC_ADDRESS, magic);
    return (magic == MAGIC_NUMBER);
}

void EEPROMManager::clearCalibration() {
    if (!initialized) {
        Serial.println("ERROR: EEPROM not initialized");
        return;
    }

    Serial.println("Clearing EEPROM calibration data...");

    uint32_t zero = 0;
    EEPROM.put(MAGIC_ADDRESS, zero);
    EEPROM.commit();

    Serial.println("EEPROM cleared");
}

uint32_t EEPROMManager::calculateChecksum(const uint16_t* data, size_t count) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < count; i++) {
        checksum += data[i];
        checksum = (checksum << 1) | (checksum >> 31); // Rotate left
    }
    return checksum;
}
