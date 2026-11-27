// LM35 Temperature Sensor with ESP32
// Shows temperature in Serial Monitor

const int lm35Pin = 34;   // Analog pin

void setup() 
{
  Serial.begin(115200);
  delay(1000);
  Serial.println("LM35 Temperature Sensor Ready...");
}

void loop() 
{
  int adcValue = analogRead(lm35Pin);

  // Convert ADC value to voltage
  float voltage = adcValue * (3.3 / 4095.0);

  // LM35: 10mV per °C  => multiply by 100
  float temperatureC = voltage * 100.0;

  Serial.print("ADC Value: ");
  Serial.print(adcValue);

  Serial.print("   Voltage: ");
  Serial.print(voltage);

  Serial.print(" V   Temperature: ");
  Serial.print(temperatureC);
  Serial.println(" °C");

  delay(1000);
}
