//
// Created by Yuri Moiseyenko on 2025-12-30.
//
#include <Arduino.h>
#include <ESP32RotaryEncoder.h>
#include "SD.h"
#include "SPI.h"
#include "random_generator.h"
#include "display.h"
#include "file_util.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels

#define READ_PIN 10

Display display;

const uint8_t DI_ENCODER_A   = 3;
const uint8_t DI_ENCODER_B   = 0;
const int8_t  DI_ENCODER_SW  = 1;
const int8_t  DO_ENCODER_VCC = -1;
int switchEnterEsc=0;
long lastEncodedValue = 15;
int myRotaryValue=0;
unsigned long lasttime;
long rotaryValue;
RotaryEncoder rotaryEncoder( DI_ENCODER_A, DI_ENCODER_B, DI_ENCODER_SW, DO_ENCODER_VCC );


int sck = 4;
int miso = 5;
int mosi = 6;
int cs = 7;

char* str = nullptr;

void buttonRotate(long rotaryValue);
void buttonDown(long duration);
bool initSD();


void setup() {
  // Initialize program settings
  Serial.begin(9600);
  delay(1500);// pause for 1.5 sec to initialize serial interface
  // ESP32-C3 Super Mini is configured with the following I2C pins
  //    SDA (8)
  //    SCL (9)
  //Wire.begin(8,9);
  display.begin();
  display.show();
  printf("display initialized\n");
  delay(2000); // Pause for 2 seconds
  // Clear the buffer
  display.clear();
  display.show();
  rotaryEncoder.setEncoderType( EncoderType::HAS_PULLUP );
	rotaryEncoder.setBoundaries( -32, 32, false );
	rotaryEncoder.onTurned( &buttonRotate );
	rotaryEncoder.onPressed( &buttonDown );
  rotaryEncoder.setEncoderValue(0);
	rotaryEncoder.begin();
  printf("rotary encoder initialized\n");
  if (initSD()) {;
    printf("SD initialization failed\n");
  } else {
    printf("SD initialized successfully\n");
  }
  pinMode(READ_PIN, INPUT);
}

void loop() {
  //nothing here all handled by interrupts
}

void showPassword() {
  str = readFile(SD, "/password.txt", str);
  if(str != nullptr) {
    printf("%s\n", str);
    display.clear();
    display.printMessage(str);
    display.show();
  }
}

bool initSD() {
  SPI.begin(sck, miso, mosi, cs);
  if (!SD.begin(cs)) {
    printf("Card Mount Failed\n");
    return true;
  }
  uint8_t cardType = SD.cardType();

  if (cardType == CARD_NONE) {
    printf("No SD card attached!\n");
    return true;
  }
  else {
    printf("SD card initialized. ");
    printf("SD Card Type: ");
    if (cardType == CARD_MMC) {
      printf("MMC\n");
    } else if (cardType == CARD_SD) {
      printf("SDSC\n");
    } else if (cardType == CARD_SDHC) {
      printf("SDHC\n");
    } else {
      printf("UNKNOWN\n");
    }

    uint64_t cardSize = SD.cardSize() / (1024 * 1024);
    printf("SD Card Size: %lluMB\n", cardSize);
    showPassword();
  }
  return false;
}

void buttonRotate(long rotaryValue) {
  lastEncodedValue = max(15L + rotaryValue, 6L);
  printf("value set to %ld\n", lastEncodedValue);
  display.clear();
  display.printMessage(lastEncodedValue);
  display.show();
}

void buttonDown(long duration) {
  printf("Button down");
  if (digitalRead(READ_PIN) == HIGH) {
    showPassword();
  } else {
    const char* password = generateRandomString(lastEncodedValue, true, true, true, true);
    display.clear();
    display.printMessage(password);
    display.show();
    writeFile(SD, "/password.txt", password);
  }
}