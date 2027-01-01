#include "display.h"
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C
#define SDA_PIN 9
#define SCL_PIN 8

// Actual definition of the display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);        // 0.96"
// Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);     // 1.3"

void initDisplay() {
  Wire.begin(SDA_PIN, SCL_PIN);
display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);   // 0.96"
// display.begin(SCREEN_ADDRESS, true);                // 1.3"
  display.clearDisplay();
  display.display();
}

void showBootSplash() {
  // ... your boot splash code here
}

void showClock(int hour, int minute) {
  display.clearDisplay();
  display.setTextSize(3);
display.setTextColor(SSD1306_WHITE);   // 0.96"
// display.setTextColor(SH110X_WHITE); // 1.3"

// Same for SSD1306_BLACK → SH110X_BLACK if you use it
  display.setCursor(20, 20);
  display.printf("%02d:%02d", hour, minute);
  display.display();
}

void showMessage(const char* msg) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(msg);
  display.display();
}