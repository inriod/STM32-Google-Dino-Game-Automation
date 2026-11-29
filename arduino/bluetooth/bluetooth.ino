// Bluetooth sender for testing the STM32 Dino project (Bluetooth mode)
// Board: Arduino Mega 2560 + HC-05 (paired with the STM32-side HC-05)
//
// Wiring:
//   Mega TX1 (pin 18) -> HC-05 RXD
//   Mega RX1 (pin 19) -> HC-05 TXD
//   Mega 5V           -> HC-05 VCC
//   Mega GND          -> HC-05 GND
//
// Usage: open the Serial Monitor (9600 baud),
// type H (jump) or L (duck) and press Enter.
// Sends commands to the STM32 over Bluetooth
// Type H (jump) or L (duck) in the Serial Monitor

void setup()
{
  Serial.begin(9600);      // Serial Monitor
  Serial1.begin(9600);     // Bluetooth module
  Serial.println("Type H (jump) or L (duck)");
}

void loop()
{
  // from Serial Monitor to STM32
  if (Serial.available() > 0)
  {
    char c = Serial.read();

    if (c == 'h' || c == 'H')
    {
      Serial1.write('H');
      Serial.println("sent H");
    }
    if (c == 'l' || c == 'L')
    {
      Serial1.write('L');
      Serial.println("sent L");
    }
  }

  // anything that comes back from the STM32
  if (Serial1.available() > 0)
  {
    Serial.write(Serial1.read());
  }
}