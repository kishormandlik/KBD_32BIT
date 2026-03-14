#include "Arduino.h"
#include "Ext_Var.h"

Zclass::Zclass()
{}

void Zclass :: SETUP()
{

}

// Corrected functions for AT24CM02 (block select handled automatically)
int Pclass :: writeEEPROM(unsigned int eeaddress, int data) {
  int deviceaddress = (eeaddress >= 0x8000) ? 0x51 : 0x50;
  if (eeaddress >= 0x8000) eeaddress -= 0x8000;

  Wire.beginTransmission(deviceaddress);
  Wire.write((byte)(eeaddress >> 8));   // MSB
  Wire.write((byte)(eeaddress & 0xFF)); // LSB
  Wire.write((byte)(data >> 8));        // High byte
  Wire.write((byte)(data & 0xFF));      // Low byte
  Wire.endTransmission();
  delay(10); // Increased write cycle delay for reliability
  return 0;
}

int Pclass :: readEEPROM(unsigned int eeaddress) {
  int deviceaddress = (eeaddress >= 0x8000) ? 0x51 : 0x50;
  if (eeaddress >= 0x8000) eeaddress -= 0x8000;

  Wire.beginTransmission(deviceaddress);
  Wire.write((byte)(eeaddress >> 8));   // MSB
  Wire.write((byte)(eeaddress & 0xFF)); // LSB
  Wire.endTransmission();
//  delay(10);
  Wire.requestFrom(deviceaddress, 2);
  int data = (Wire.read() << 8) | Wire.read();
  return data;
}

void Pclass :: EEPROM_ClearFast()  // 64 byte write at once
{
  byte buffer[64];
  memset(buffer, 0, 64);

  for (int addr = 1100; addr < 2124; addr += 64)  //512 addresses
  {
    Wire.beginTransmission(0x50);
    Wire.write((addr >> 8) & 0xFF);
    Wire.write(addr & 0xFF);

    Wire.write(buffer, 64);   // Write 64 bytes at once
    Wire.endTransmission();

    delay(5);  // one EEPROM cycle only
  }
}

void Pclass :: EEPROM_ClearFast_Preset()  // 64 byte write at once
{
  byte buffer[64];
  memset(buffer, 0, 64);

  for (int addr = 2100; addr < 3124; addr += 64)  //512 addresses
  {
    Wire.beginTransmission(0x50);
    Wire.write((addr >> 8) & 0xFF);
    Wire.write(addr & 0xFF);

    Wire.write(buffer, 64);   // Write 64 bytes at once
    Wire.endTransmission();

    delay(5);  // one EEPROM cycle only
  }
}

Zclass memory = Zclass();
