//
// Created by Yuri Moiseyenko on 2025-12-30.
//
#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <ESP32RotaryEncoder.h>
#include "random_generator.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels

#define UPPER_PIN 0
#define LOWER_PIN 1
#define DIGIT_PIN 6
#define SPECIAL_PIN 7



#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const uint8_t DI_ENCODER_A   = 3;
const uint8_t DI_ENCODER_B   = 4;
const int8_t  DI_ENCODER_SW  = 5;
const int8_t  DO_ENCODER_VCC = -1;
static const char *ESP32_C3 = "ESP32-C3";
int switchEnterEsc=0;
long lastEncodedValue = 15;
int myRotaryValue=0;
unsigned long lasttime;
long rotaryValue;
RotaryEncoder rotaryEncoder( DI_ENCODER_A, DI_ENCODER_B, DI_ENCODER_SW, DO_ENCODER_VCC );


const char* str = "Push button to start";

void buttonRotate(long rotaryValue);
void buttonDown(long duration);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  delay(1500);
  if (ESP.getChipModel() == ESP32_C3) {
    printf("Chip Model: %s\n", ESP.getChipModel());
    pinMode(8, OUTPUT);
    digitalWrite(8, HIGH); // Turn on onboard LED
  }
  printf("%s\n", str);
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    printf("SSD1306 allocation failed\n");
    for(;;) {
      printf("SSD1306 allocation failed, halting.\n");
      delay(100);
    } // Don't proceed, loop forever
  }
  display.display();
  printf("display initialized\n");
  delay(2000); // Pause for 2 seconds
  // Clear the buffer
  display.clearDisplay();
  display.println(F(str));
  display.display();
  rotaryEncoder.setEncoderType( EncoderType::HAS_PULLUP );
  rotaryEncoder.setBoundaries( -32, 32, false );
  rotaryEncoder.onTurned( &buttonRotate );
  rotaryEncoder.onPressed( &buttonDown );
  rotaryEncoder.setEncoderValue(0);
  rotaryEncoder.begin();
  printf("rotary encoder initialized\n");
  //initialize switches
  pinMode(UPPER_PIN, INPUT_PULLUP);
  pinMode(LOWER_PIN, INPUT_PULLUP);
  pinMode(DIGIT_PIN, INPUT_PULLUP);
  pinMode(SPECIAL_PIN, INPUT_PULLUP);
  printf("Switches initialized\n");
}

uint8_t value = LOW;

void loop() {
  //nothing to do here, everything is interrupt driven
}

void setEncodedValue(long rotaryValue) {
  lastEncodedValue = max(15L + rotaryValue, 6L);
  printf("value set to %ld\n", lastEncodedValue);
}

void buttonRotate(long rotaryValue) {
  setEncodedValue(rotaryValue);
  display.clearDisplay();
  display.setTextSize(1); // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(lastEncodedValue);
  display.display();
}

void buttonDown(long duration) {
  printf("Button down");
  str = generateRandomString(lastEncodedValue, digitalRead(UPPER_PIN), digitalRead(LOWER_PIN), digitalRead(DIGIT_PIN), digitalRead(SPECIAL_PIN));
  printf("Password: %s\n", str);
  display.clearDisplay();
  display.setTextSize(1); // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.setTextWrap(true);
  display.println(F(str));
  display.display();
}
