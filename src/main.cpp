//
// Created by Yuri Moiseyenko on 2025-12-30.
//
#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <ESP32RotaryEncoder.h>
#include <math.h>
#include "random_generator.h"
#include "FS.h"
#include "SD.h"
#include "SPI.h"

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

const char* str = "Push button to start";

void buttonRotate(long rotaryValue);
void buttonDown(long duration);
char* readFile(fs::FS &fs, const char *path);
void writeFile(fs::FS &fs, const char *path, const char *message);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  delay(1500);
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
  display.display();
  rotaryEncoder.setEncoderType( EncoderType::HAS_PULLUP );
	rotaryEncoder.setBoundaries( -32, 32, false );
	rotaryEncoder.onTurned( &buttonRotate );
	rotaryEncoder.onPressed( &buttonDown );
  rotaryEncoder.setEncoderValue(0);
	rotaryEncoder.begin();
  printf("rotary encoder initialized\n");
  SPI.begin(sck, miso, mosi, cs);
  if (!SD.begin(cs)) {
    printf("Card Mount Failed\n");
    return;
  }
  uint8_t cardType = SD.cardType();

  if (cardType == CARD_NONE) {
    printf("No SD card attached!\n");
    return;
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
    str = readFile(SD, "/password.txt");
    if(str != nullptr) {
      printf("%s\n", str);
      display.println(F(str));
      display.display();
    }
  }

}

void loop() {
  //nothing here all handled by interrupts
}

void buttonRotate(long rotaryValue) {
  lastEncodedValue = max(15L + rotaryValue, 6L);
  printf("value set to %ld\n", lastEncodedValue);
  display.clearDisplay();
  display.setTextSize(1); // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(lastEncodedValue);
  display.display();
}

void buttonDown(long duration) {
  printf("Button down");
  str = generateRandomString(lastEncodedValue, true, true, true, true);
  display.clearDisplay();
  display.setTextSize(1); // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(true);
  display.setCursor(0, 0);
  display.println(F(str));
  display.display();
  writeFile(SD, "/password.txt", str);
  printf(readFile(SD, "/password.txt"));
}

char* readFile(fs::FS &fs, const char *path) {
  printf("Reading file: %s\n", path);

  File file = fs.open(path);
  if (!file) {
    printf("Failed to open file for reading\n");
    return nullptr;
  }

  printf("Read from file: ");
  // convert stream to char* for display
  // Get the file size (Stream::available() also works for total size at start)
  size_t fileSize = file.size();

  // Dynamically allocate memory for the file content PLUS a null terminator
  char* buffer = (char*)malloc(fileSize + 1);

  if (!buffer) {
    printf("Memory allocation failed (malloc)\n");
    file.close();
    return nullptr;
  }

  // Read the entire file into the buffer
  size_t bytesRead = file.read((uint8_t*)buffer, fileSize);

  if (bytesRead != fileSize) {
    printf("Error reading file into buffer\n");
    free(buffer); // Free memory if read fails
    file.close();
    return nullptr;
  }

  // Add the terminating null character to make it a valid C-style string
  buffer[fileSize] = '\0';
  file.close();

  return buffer;
}

void writeFile(fs::FS &fs, const char *path, const char *message) {
  printf("Writing file: %s\n", path);

  File file = fs.open(path, FILE_WRITE);
  if (!file) {
    printf("Failed to open file for writing\n");
    return;
  }
  if (file.print(message)) {
    printf("File written: %s\n", message);
  } else {
    printf("Write failed\n");
  }
  file.close();
}
