//
// Created by Yuri Moiseyenko on 2026-01-12.
//
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "mock_display.h"
#include "../../src/display.cpp"

using ::testing::Return;
using ::testing::_;

MockDisplay mockDisplay;

TEST(DisplayTest, InitializationSucceeds) {
    // Set expectations
    EXPECT_CALL(mockDisplay, begin(SSD1306_SWITCHCAPVCC, 0x3D))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(mockDisplay, display());

    // Call the function you want to test
    Display display(&mockDisplay);
    display.begin();
}

TEST(DisplayTest, PrintMessage) {
    const char* testMessage = "Hello, World!";

    // Set expectations
    EXPECT_CALL(mockDisplay, setTextSize(1));
    EXPECT_CALL(mockDisplay, setTextColor(SSD1306_WHITE));
    EXPECT_CALL(mockDisplay, setCursor(0, 0));
    EXPECT_CALL(mockDisplay, println(F(testMessage)));
    EXPECT_CALL(mockDisplay, display());

    // Call the function you want to test
    Display display(&mockDisplay);
    display.printMessage(testMessage);
    display.show();
}

TEST(DisplayTest, ShowWarningDisplaysMessage) {
    const char* warningMessage = "Test Warning!";

    // Set expectations
    EXPECT_CALL(mockDisplay, clearDisplay());
    EXPECT_CALL(mockDisplay, setTextSize(1));
    EXPECT_CALL(mockDisplay, setTextColor(SSD1306_WHITE));
    EXPECT_CALL(mockDisplay, setCursor(0, 0));
    EXPECT_CALL(mockDisplay, println(F(warningMessage)));
    EXPECT_CALL(mockDisplay, display());

    // Call the function you want to test
    Display display(&mockDisplay);
    display.showWarning(warningMessage);
}
