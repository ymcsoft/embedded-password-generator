//
// Created by Yuri Moiseyenko on 2026-01-11.
//

#include "display.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32


Display::Display() {
    display = new Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
}

Display::Display(Adafruit_SSD1306* display) : display(display) {
}

Display::~Display() {
    delete display;
}

void Display::begin() {
    if(!display->begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        printf("SSD1306 allocation failed\n");
        for(;;) {}
    }
    display->clearDisplay();
    display->display();
}

void Display::clear() {
    display->clearDisplay();
}

void Display::printMessage(const char* message) {
    format();
    display->println(F(message));
}

void Display::printMessage(long message) {
    format();
    display->println(message);
}

void Display::show() {
    display->display();
}

void Display::format() {
    display->setTextSize(2); // Draw 2X-scale text
    display->setTextColor(SSD1306_WHITE);
    display->setCursor(0, 0);
}

void Display::showWarning(const char* message) const {
    // Clear the display
    display->clearDisplay();
    // Set text size and color
    display->setTextSize(1);
    display->setTextColor(SSD1306_WHITE);
    display->setCursor(0, 0);
    // Print warning message
    display->println(F("WARNING:"));
    display->println(F(message));
    // Update the display
    display->display();
}
