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
		Display(Adafruit_SSD1306* display);
		virtual ~Display();
        virtual void begin();
        virtual void clear();
        virtual void printMessage(const char* message);
		virtual void printMessage(long message);
        virtual void show();
        virtual void showWarning(const char* message) const;
	private:
        void format();
        // Add private members for display handling
		Adafruit_SSD1306* display;
};
 


#endif //EMBEDDED_PASSWORD_GENERATOR_DISPLAY_H