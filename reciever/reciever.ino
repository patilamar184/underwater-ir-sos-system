#include <Wire.h>
#include <U8g2lib.h>
#include <IRremote.hpp>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C oled(
  U8G2_R0, U8X8_PIN_NONE
);

#define IR_RECEIVE_PIN 2

void showScreen(const char *line1, const char *line2) {
  oled.firstPage();
  do {
    oled.setFont(u8g2_font_6x12_tf);
    oled.drawStr(0, 14, "UNDERWATER RECEIVER");
    oled.drawHLine(0, 18, 128);
    oled.drawStr(0, 36, line1);
    oled.drawStr(0, 52, line2);
  } while (oled.nextPage());
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  oled.begin();

  showScreen("Receiver Ready", "Waiting for SOS");
  Serial.println("Receiver OLED ready");

  IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);
  Serial.println("IR Receiver ready");
}

void loop() {
  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.protocol == NEC) {
      uint16_t address = IrReceiver.decodedIRData.address;
      uint8_t command = IrReceiver.decodedIRData.command;

      if (address == 0x00 && command == 0x10) {
        Serial.println("SOS 1: HELP NEEDED");
        showScreen("SOS 1 RECEIVED!", "HELP NEEDED");
      }
      else if (address == 0x00 && command == 0x20) {
        Serial.println("SOS 2: MEDICAL HELP");
        showScreen("SOS 2 RECEIVED!", "MEDICAL HELP");
      }
      else if (address == 0x00 && command == 0x30) {
        Serial.println("SOS 3: EMERGENCY");
        showScreen("SOS 3 RECEIVED!", "EMERGENCY");
      }
      else {
        Serial.print("Unknown command: ");
        Serial.print(command, HEX);
        Serial.print(" Address: ");
        Serial.println(address, HEX);
      }
    }
    IrReceiver.resume();
  }
}
