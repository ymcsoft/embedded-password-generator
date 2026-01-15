//
// Created by Yuri Moiseyenko on 2026-01-12.
//
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "mock_display.h"

MockAdafruitDisplay mockDisplay;
// Assume your application code takes an Adafruit_SSD1306 reference or pointer

TEST(DisplayTest, InitializationSucceeds) {
    // Set expectations
    EXPECT_CALL(mockDisplay, begin(SSD1306_SWITCHCAPVCC, 0x3D))
        .WillOnce(Return(true));
    EXPECT_CALL(mockDisplay, display());

    // Call the function you want to test
    setupDisplay(mockDisplay); // Function in your_application_code.h
}

