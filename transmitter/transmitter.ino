#include <Wire.h>
#include <U8g2lib.h>
#include <IRremote.hpp>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C oled(
  U8G2_R0, U8X8_PIN_NONE
);

#define IR_SEND_PIN 3

#define BUTTON_1 5
#define BUTTON_2 6
#define BUTTON_3 7  

void showScreen(const char *line1, const char *line2) {
  oled.firstPage();
  do {
    oled.setFont(u8g2_font_6x12_tf);
    oled.drawStr(0, 14, "UNDERWATER SENDER");
    oled.drawHLine(0, 18, 128);
    oled.drawStr(0, 36, line1);
    oled.drawStr(0, 52, line2);
  } while (oled.nextPage());
}

void setup() {
  Serial.begin(9600);

  pinMode(BUTTON_1, INPUT_PULLUP);
  pinMode(BUTTON_2, INPUT_PULLUP);
  pinMode(BUTTON_3, INPUT_PULLUP); 

  Wire.begin();
  oled.begin();

  showScreen("System Ready", "Press SOS button");
  Serial.println("Sender OLED ready");

  IrSender.begin(IR_SEND_PIN);
  Serial.println("IR Sender ready");
}

void loop() {

  if (digitalRead(BUTTON_1) == LOW) {
    showScreen("SOS 1", "Sending HELP...");
    IrSender.sendNEC(0x00, 0x10, 0);

    showScreen("SOS 1", "Signal sent");
    Serial.println("HELP NEEDED SENT");

    while (digitalRead(BUTTON_1) == LOW) delay(10);
    delay(200);
  }

  if (digitalRead(BUTTON_2) == LOW) {
    showScreen("SOS 2", "Sending MEDICAL...");
    IrSender.sendNEC(0x00, 0x20, 0);

    showScreen("SOS 2", "Signal sent");
    Serial.println("MEDICAL HELP SENT");

    while (digitalRead(BUTTON_2) == LOW) delay(10);
    delay(200);
  }

  if (digitalRead(BUTTON_3) == LOW) {
    showScreen("SOS 3", "Sending EMERGENCY...");
    IrSender.sendNEC(0x00, 0x30, 0);

    showScreen("SOS 3", "Signal sent");
    Serial.println("EMERGENCY SOS SENT");

    while (digitalRead(BUTTON_3) == LOW) delay(10);
    delay(200);
  }
}
