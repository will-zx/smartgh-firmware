#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <Arduino.h>
#include "config.h"

void initLcd();
void updateLcd(float temp, float humidity, float soilMoisture, float vpd, float etc);

// LCD 16x2: dua barisnya digeser (marquee) karena teks sensor & status lebih
// panjang dari 16 kolom. controlTask cuma menyerahkan teksnya, supaya geseran
// bisa bergerak lebih cepat dari periode kontrol 2 s.
void lcdScrollStart();
void lcdScrollSetStatus(const char* status);

#endif
