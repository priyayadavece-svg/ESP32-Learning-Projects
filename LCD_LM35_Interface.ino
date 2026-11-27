#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address (most LCDs use 0x27)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// LM35 pin
const int lm35Pin = 34;

void setup()
{
  Serial.begin(115200);

  // Start LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print(" LM35 SENSOR ");
  lcd.setCursor(0,1);
  lcd.print(" Initializing");
  delay(2000);

  lcd.clear();
}

void loop()
{
  int adcValue = analogRead(lm35Pin);

  // Convert ADC to voltage
  float voltage = adcValue * (3.3 / 4095.0);

  // LM35 formula
  float temperatureC = voltage * 100.0;

  // Display on LCD
  lcd.setCursor(0,0);
  lcd.print("Temp: ");
  lcd.print(temperatureC,1);  // 1 decimal
  lcd.print((char)223);       // degree symbol
  lcd.print("C   ");

  // Optional: show ADC value
  lcd.setCursor(0,1);
  lcd.print("ADC: ");
  lcd.print(adcValue);
  lcd.print("    ");

  delay(1000);
}
