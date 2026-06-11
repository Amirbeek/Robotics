#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
String receivingString = "";

void setup() {
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    char rbyte = Serial.read();

    if (rbyte == '\r') return;   // ignore carriage return

    if (rbyte == '\n') {
      Serial.print("Received: ");
      Serial.println(receivingString);

      lcd.setCursor(0, 1);
      lcd.print("                "); // clear row
      lcd.setCursor(0, 1);
      lcd.print(receivingString.substring(0, 16));

      receivingString = "";
    } 
    else {
      receivingString += rbyte;
    }
  }
}