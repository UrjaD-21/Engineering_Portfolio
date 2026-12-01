#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// Include your image header files
#include "frame1.h"
#include "frame2.h"
#include "frame3.h"

// Pin definitions for ESP32-S3 SuperMini
#define TFT_CS     6
#define TFT_RST    4 
#define TFT_DC     5
#define TFT_MOSI   9  
#define TFT_SCLK   7  
#define TFT_BL     10 // Backlight PWM pin connected to BLK/LED on display

// Button Pins
#define BACK_BUTTON_PIN 3  // Pin 3 button for Back / Nav
#define MENU_BUTTON_PIN 8  // Button for Menu (Long Press) & Select (Short Press)

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

// State variables
int currentChoice = 0;       // Currently displayed image (0 to 2)
int menuIndex = 0;           // Highlighted item when inside the menu
int lastMenuIndex = 0;       
bool inMenu = false;         
bool screenNeedsUpdate = true;
bool menuNeedsPartialUpdate = false;

// Backlight brightness levels (0 to 255)
int brightnessLevels[4] = {64, 128, 192, 255}; // 25%, 50%, 75%, 100%
int currentBrightnessIdx = 3;                  // Default to 100% (index 3)

// Long press timing variables for Menu Button
unsigned long menuButtonPressTime = 0;
bool menuButtonWasPressed = false;
const unsigned long LONG_PRESS_TIME = 800; 

// Menu items (4 total now)
const char* menuItems[4] = {
  "1. View Frame 1",
  "2. View Frame 2",
  "3. View Frame 3",
  "4. Backlight: 100%"
};

void updateBacklightBrightness() {
  int dutyCycle = brightnessLevels[currentBrightnessIdx];
  ledcWrite(TFT_BL, dutyCycle);
}

void drawFullMenuScreen() {
  tft.fillScreen(ST7735_BLACK);
  
  tft.setTextSize(1);
  tft.setTextColor(ST7735_CYAN);
  tft.setCursor(10, 10);
  tft.print("--- MAIN MENU ---");

  for (int i = 0; i < 4; i++) {
    drawMenuItem(i, (i == menuIndex));
  }

  tft.setTextColor(0x4208); // Dark gray
  tft.setCursor(10, 110);
  tft.print("Pin 3: Nav | Pin 8: Select");
}

void drawMenuItem(int index, bool isSelected) {
  int yPos = 30 + (index * 18);
  
  tft.fillRect(15, yPos, 130, 14, isSelected ? ST7735_WHITE : ST7735_BLACK);

  tft.setCursor(15, yPos);
  if (isSelected) {
    tft.setTextColor(ST7735_BLACK, ST7735_WHITE); 
  } else {
    tft.setTextColor(ST7735_WHITE, ST7735_BLACK);
  }

  // Dynamically display current brightness percentage on option 4
  if (index == 3) {
    char buf[25];
    int pct = (currentBrightnessIdx + 1) * 25;
    sprintf(buf, "4. Backlight: %d%%", pct);
    tft.print(buf);
  } else {
    tft.print(menuItems[index]);
  }
}

void drawImageViewer() {
  tft.fillScreen(ST7735_BLACK);

  switch (currentChoice) {
    case 0:
      tft.drawRGBBitmap(0, 0, frame1_map, 160, 128);
      break;
    case 1:
      tft.drawRGBBitmap(0, 0, frame2_map, 160, 128);
      break;
    case 2:
      tft.drawRGBBitmap(0, 0, frame3_map, 160, 128);
      break;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(BACK_BUTTON_PIN, INPUT_PULLUP);
  pinMode(MENU_BUTTON_PIN, INPUT_PULLUP);

  // Initialize Backlight PWM (5 kHz frequency, 8-bit resolution)
  pinMode(TFT_BL, OUTPUT);
  ledcAttach(TFT_BL, 5000, 8);
  updateBacklightBrightness(); // Set initial brightness

  // Initialize display with BLACKTAB
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1); // Landscape view (160x128)
  
  tft.fillScreen(ST7735_BLACK);
}

void loop() {
  // 1. Handle Pin 3 Button (Back / Navigation)
  if (digitalRead(BACK_BUTTON_PIN) == LOW) {
    delay(50); // Debounce
    while (digitalRead(BACK_BUTTON_PIN) == LOW); // Wait for release

    if (inMenu) {
      lastMenuIndex = menuIndex;
      menuIndex = (menuIndex + 1) % 4; // Wrap through 4 options
      menuNeedsPartialUpdate = true;
    } else {
      currentChoice = (currentChoice - 1 + 3) % 3;
      screenNeedsUpdate = true;
    }
  }

  // 2. Handle Menu Button (Pin 8): Long Press for Menu, Short Click for Select
  bool menuButtonState = digitalRead(MENU_BUTTON_PIN);
  
  if (menuButtonState == LOW && !menuButtonWasPressed) {
    menuButtonPressTime = millis();
    menuButtonWasPressed = true;
    delay(50);
  } 
  else if (menuButtonState == HIGH && menuButtonWasPressed) {
    unsigned long pressDuration = millis() - menuButtonPressTime;
    menuButtonWasPressed = false;

    if (pressDuration >= LONG_PRESS_TIME) {
      inMenu = !inMenu;
      lastMenuIndex = menuIndex;
      screenNeedsUpdate = true; 
    } 
    else {
      if (inMenu) {
        if (menuIndex == 3) {
          // If Backlight option is selected, cycle brightness 25% -> 50% -> 75% -> 100%
          currentBrightnessIdx = (currentBrightnessIdx + 1) % 4;
          updateBacklightBrightness();
          menuNeedsPartialUpdate = true; // Refresh the menu text line
        } else {
          // Otherwise, select the corresponding image frame
          currentChoice = menuIndex;
          inMenu = false; 
          screenNeedsUpdate = true; 
        }
      } else {
        currentChoice = (currentChoice + 1) % 3;
        screenNeedsUpdate = true;
      }
    }
  }

  // 3. Render Updates Efficiently
  if (screenNeedsUpdate) {
    if (inMenu) {
      drawFullMenuScreen();
    } else {
      drawImageViewer();
    }
    screenNeedsUpdate = false;
    menuNeedsPartialUpdate = false;
  } 
  else if (inMenu && menuNeedsPartialUpdate) {
    drawMenuItem(lastMenuIndex, false);
    drawMenuItem(menuIndex, true);
    menuNeedsPartialUpdate = false;
  }
}