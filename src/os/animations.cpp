

void showBootSplash() {
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  
  int centerX = 64;
  int centerY = 48;
  
  // Expanding signal rings — quasar emitting
  for (int r = 0; r <= 20; r += 2) {
    display.clearDisplay();
    
    // "QuasarX" centered at top
    // 7 chars × 12px = 84px, centered: (128-84)/2 = 22
    display.setCursor(22, 4);
    display.print("QuasarX");
    
    // Expanding rings from signal source
    display.drawCircle(centerX, centerY, r, SH110X_WHITE);
    if (r >= 6)  display.drawCircle(centerX, centerY, r - 6, SH110X_WHITE);
    if (r >= 12) display.drawCircle(centerX, centerY, r - 12, SH110X_WHITE);
    
    // Core signal source
    display.fillCircle(centerX, centerY, 2, SH110X_WHITE);
    
    display.display();
    delay(50);
  }
  
  delay(600);  // hold final frame
  
  // Fade out by drawing black over expanding area
  display.clearDisplay();
  display.display();
}