//
// Created by Yuri Moiseyenko on 2026-01-11.
//

#ifndef EMBEDDED_PASSWORD_GENERATOR_DISPLAY_H
#define EMBEDDED_PASSWORD_GENERATOR_DISPLAY_H
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_GFX.h>


class Display {
	public:
        Display();
		virtual ~Display();
        void begin();
        void clear();
        void printMessage(const char* message);
		void printMessage(long message);
        void show();
	private:
        // Add private members for display handling
		Adafruit_SSD1306* display;
};


#endif //EMBEDDED_PASSWORD_GENERATOR_DISPLAY_H