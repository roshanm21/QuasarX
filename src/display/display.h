#pragma once     // prevents double-inclusion

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>    // 0.96"
// #include <Adafruit_SH110X.h>  // 1.3"
// Expose the display object so other modules can draw on it
// extern Adafruit_SH1106G display;
extern Adafruit_SSD1306 display;

// Function declarations (what you can call from elsewhere)
void initDisplay();
void showBootSplash();
void showClock(int hour, int minute);
void showMessage(const char* msg);