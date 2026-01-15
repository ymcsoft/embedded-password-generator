//
// Created by Yuri Moiseyenko on 2026-01-12.
//

#ifndef EMBEDDED_PASSWORD_GENERATOR_MOCK_DISPLAY_H
#define EMBEDDED_PASSWORD_GENERATOR_MOCK_DISPLAY_H
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// Define a mock class that inherits from the real Adafruit_SSD1306
class MockAdafruitDisplay : public Adafruit_SSD1306 {
public:
    // Expose constructors needed by your application
    MockAdafruitDisplay() : Adafruit_SSD1306(128, 64, &Wire, -1) {}

    // Mock key methods used in your application
    MOCK_METHOD(bool, begin, (uint8_t switchvcc, uint8_t i2caddr), (override));
    MOCK_METHOD(void, clearDisplay, (), (override));
    MOCK_METHOD(void, display, (), (override));
    MOCK_METHOD(void, setTextSize, (uint8_t s), (override));
    MOCK_METHOD(void, setTextColor, (uint16_t c), (override));
    MOCK_METHOD(size_t, print, (const char* str), (override));
    // Add all other functions your code calls
};

#endif //EMBEDDED_PASSWORD_GENERATOR_MOCK_DISPLAY_H