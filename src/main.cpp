// #include <Arduino.h>
// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>

// #define SCREEN_WIDTH 128
// #define SCREEN_HEIGHT 64
// #define OLED_RESET -1
// #define SCREEN_ADDRESS 0x3C  // Change to 0x3D if your scanner found 0x3D

// #define SDA_PIN 8
// #define SCL_PIN 9

// Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// void setup() {
//   Serial.begin(115200);
//   Wire.begin(SDA_PIN, SCL_PIN);

//   if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
//     Serial.println("OLED init failed on 3.3V");
//     while (true) {
//       delay(100);
//     }
//   }

//   display.clearDisplay();
//   display.setTextSize(1.6);
//   display.setTextColor(SSD1306_WHITE);
//   display.setCursor(24, 22);
//   display.println("Happy New Year");
//     display.setTextSize(2);
//   display.println("  2027");
//   display.display();  // Sends the text to the OLED screen
// }

// void loop() {
//   delay(1000);
// }

#include "display/display.h"
#include "core/ota.h"

void setup() {
  Serial.begin(115200);
  initDisplay();
  showBootSplash();

}

void loop() {
  int h, m, s;
  
  showClock(h, m);
  delay(1000);
}