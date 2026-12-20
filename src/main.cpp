// #include <Arduino.h>
// #include <Wire.h>
// #include <U8g2lib.h>

// constexpr int SDA_PIN = 6;
// constexpr int SCL_PIN = 7;
// bool showText = true;

// // Standard 0.96" OLED (SSD1306). Note order: (rotation, reset, SCL, SDA)
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN);

// // If you have a 1.3" OLED and see a 2px static strip on the edge,
// // comment out the line above and uncomment this SH1106 line instead:
// // U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN);

// void setup() {
//   Serial.begin(115200);
//   Wire.begin(SDA_PIN, SCL_PIN);
//   u8g2.begin();

//   u8g2.clearBuffer();
//   u8g2.drawFrame(0, 0, 128, 64);        // Border checks full 128x64 alignment
//   u8g2.setFont(u8g2_font_ncenB10_tr);
//   u8g2.drawStr(14, 28, "Tamagotchi");
//   u8g2.setFont(u8g2_font_6x10_tr);
//   u8g2.drawStr(18, 48, "OLED 128x64 OK!");
//   u8g2.sendBuffer();
// }

// void loop() {
//   // flashing txt
//   u8g2.clearBuffer();
//   if(showText){
//     u8g2.drawFrame(0, 0, 128, 64);        
//     u8g2.setFont(u8g2_font_ncenB10_tr);
//     u8g2.drawStr(14, 28, "Tamagotchi");
//     u8g2.setFont(u8g2_font_6x10_tr);
//     u8g2.drawStr(18, 48, "OLED 128x64 OK!");
//   } 
//   u8g2.sendBuffer();
//   showText = !showText;
//   delay(1000); 
// }

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

constexpr int SDA_PIN = 6;
constexpr int SCL_PIN = 7;
constexpr unsigned long DEBOUNCE_MS = 40;

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN);
// Swap to U8G2_SH1106_128X64_NONAME_F_HW_I2C if your screen uses the SH1106 driver

struct Button {
  int pin;
  const char* label;
  int lastReading;
  int stableState;
  unsigned long lastChangeMs;
  unsigned long count;
};

Button buttons[3] = {
  {0, "A (Left)",   HIGH, HIGH, 0, 0},
  {1, "B (Select)", HIGH, HIGH, 0, 0},
  {3, "C (Right)",  HIGH, HIGH, 0, 0}
};

const char* lastPressed = "Press A, B, or C";

void drawStatus() {
  u8g2.clearBuffer();
  u8g2.drawFrame(0, 0, 128, 64);

  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(7, 16, "BUTTONS + OLED TEST");
  u8g2.drawHLine(4, 20, 120);

  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(8, 36, lastPressed);

  char buf[32];
  snprintf(buf, sizeof(buf), "A:%lu  B:%lu  C:%lu",
           buttons[0].count, buttons[1].count, buttons[2].count);
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(8, 54, buf);

  u8g2.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  for (int i = 0; i < 3; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
  }

  Wire.begin(SDA_PIN, SCL_PIN);
  u8g2.begin();
  drawStatus();

  Serial.println("Buttons + OLED test ready.");
}

void loop() {
  unsigned long now = millis();

  for (int i = 0; i < 3; i++) {
    int reading = digitalRead(buttons[i].pin);

    if (reading != buttons[i].lastReading) {
      buttons[i].lastChangeMs = now;
      buttons[i].lastReading = reading;
    }

    if ((now - buttons[i].lastChangeMs) > DEBOUNCE_MS && reading != buttons[i].stableState) {
      buttons[i].stableState = reading;

      // Active-LOW: transition to LOW means button was just pressed
      if (buttons[i].stableState == LOW) {
        buttons[i].count++;
        lastPressed = buttons[i].label;

        Serial.print("Pressed ");
        Serial.print(buttons[i].label);
        Serial.print(" | Count: ");
        Serial.println(buttons[i].count);

        drawStatus();
      }
    }
  }
}