// #include <Arduino.h>

// // put function declarations here:
// int myFunction(int, int);

// void setup() {
//   // put your setup code here, to run once:
//   int result = myFunction(2, 3);
//   GPIO
// }

// void loop() {
//   // put your main code here, to run repeatedly:
// }

// // put function definitions here:
// int myFunction(int x, int y) {
//   return x + y;
// }


// #include <Arduino.h>

// constexpr int LED_PIN = 8; // SuperMini onboard blue LED (active-LOW)
// unsigned long tick = 0;

// void setup() {
//   pinMode(LED_PIN, OUTPUT);
//   digitalWrite(LED_PIN, HIGH); // Start OFF

//   Serial.begin(115200);
//   delay(1000); // Brief pause so native USB CDC can reconnect
//   Serial.println("ESP32-C3 SuperMini smoke test ready.");
// }

// void loop() {
//   digitalWrite(LED_PIN, LOW); // LED ON
//   Serial.print("Tick ");
//   Serial.print(++tick);
//   Serial.println(" - LED ON");
//   delay(500);

//   digitalWrite(LED_PIN, HIGH); // LED OFF
//   Serial.println("LED OFF");
//   delay(500);
// }

// #include <Arduino.h>
// #include <Wire.h>

// constexpr int SDA_PIN = 6;
// constexpr int SCL_PIN = 7;

// void setup() {
//   Serial.begin(115200);
//   delay(1000);
//   Wire.begin(SDA_PIN, SCL_PIN);
//   Serial.println("Scanning I2C bus on SDA=6, SCL=7...");
// }

// void loop() {
//   int found = 0;
//   for (uint8_t addr = 1; addr < 127; addr++) {
//     Wire.beginTransmission(addr);
//     if (Wire.endTransmission() == 0) {
//       Serial.print("Found I2C device at 0x");
//       if (addr < 16) Serial.print("0");
//       Serial.println(addr, HEX);
//       found++;
//     }
//   }
//   if (found == 0) {
//     Serial.println("No I2C devices found.");
//   }
//   delay(2000);
// }

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

constexpr int SDA_PIN = 6;
constexpr int SCL_PIN = 7;
bool showText = true;

// Standard 0.96" OLED (SSD1306). Note order: (rotation, reset, SCL, SDA)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN);

// If you have a 1.3" OLED and see a 2px static strip on the edge,
// comment out the line above and uncomment this SH1106 line instead:
// U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN);

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  u8g2.begin();

  u8g2.clearBuffer();
  u8g2.drawFrame(0, 0, 128, 64);        // Border checks full 128x64 alignment
  u8g2.setFont(u8g2_font_ncenB10_tr);
  u8g2.drawStr(14, 28, "Tamagotchi");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(18, 48, "OLED 128x64 OK!");
  u8g2.sendBuffer();
}

void loop() {
  // flashing txt
  u8g2.clearBuffer();
  if(showText){
    u8g2.drawFrame(0, 0, 128, 64);        
    u8g2.setFont(u8g2_font_ncenB10_tr);
    u8g2.drawStr(14, 28, "Tamagotchi");
    u8g2.setFont(u8g2_font_6x10_tr);
    u8g2.drawStr(18, 48, "OLED 128x64 OK!");
  } 
  u8g2.sendBuffer();
  showText = !showText;
  delay(1000); 
}