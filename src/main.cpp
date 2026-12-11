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

bool sdInitialized = false;

void buttonRotate(long rotaryValue);
void buttonDown(long duration);
bool initSD();
void showPassword();

void setup() {
  // Initialize program settings
  Serial.begin(9600);
  delay(1500);// pause for 1.5 sec to initialize serial interface
  printf("Starting ESP32-C3\n");
  // ESP32-C3 Super Mini is configured with the following I2C pins
  //    SDA (8)
  //    SCL (9)
  //Wire.begin(8,9);
  display.begin();
  display.printMessage("Welcome");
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
  sdInitialized = initSD();
  if (sdInitialized) {
    printf("SD initialized successfully\n");
    showPassword();
  } else {
    printf("SD initialization failed\n");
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
    display.showWarning("Card Mount Failed");
    return false;
  }
  uint8_t cardType = SD.cardType();

  if (cardType == CARD_NONE) {
    display.showWarning("No SD card attached!");
    return false;
  }
  else {
    printf("SD card initialized. ");
    printf("SD Card Type: ");
    switch (cardType)
    {
    case CARD_MMC:
      printf("MMC\n");
      break;
    case CARD_SD:
      printf("SDSC\n");
      break;
    case CARD_SDHC:
      printf("SDHC\n");
      break;
    default:
      printf("UNKNOWN\n");
      break;
    }

    uint64_t cardSize = SD.cardSize() / (1024 * 1024);
    printf("SD Card Size: %lluMB\n", cardSize);
  }
  return true;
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
    if(sdInitialized) {
      showPassword();
    } else {
      display.showWarning("SD not present");
    }
  } else {
    const char* password = generateRandomString(lastEncodedValue, true, true, true, true);
    display.clear();
    display.printMessage(password);
    display.show();
    if(sdInitialized) {
      writeFile(SD, "/password.txt", password);
    } else if((sdInitialized = initSD()) == true){
      writeFile(SD, "/password.txt", password);
    } else {
      printf("Unable to write password to a file: SD is not present.\n");
    }
  }
}