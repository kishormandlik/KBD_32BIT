/*
 * EEPROM Clear
 *
 * Sets all of the bytes of the EEPROM to 0.
 * Please see eeprom_iteration for a more in depth
 * look at how to traverse the EEPROM.
 *
 * This example code is in the public domain.
 */

#include <EEPROM.h>
#include <Wire.h>    
//#define disk1 0x50    //Address of 24LC256 eeprom chip

enum 
{
  milk_1 = 79, milk_2 = 95, milk_3 = 111, milk_4 = 127, milk_5 = 143, milk_6 = 159, milk_7 = 175, milk_8 = 191, milk_9 = 207, milk_10 = 223,
  food_1 = 239, food_2 = 257, food_3 = 273, food_4 = 289, food_5 = 305, food_6 = 321, food_7 = 337, food_8 = 353, food_9 = 369, food_10 = 385,
  feed_1 = 401, feed_2 = 417, feed_3 = 433, feed_4 = 449, feed_5 = 465, feed_6 = 481, feed_7 = 497, feed_8 = 513, feed_9 = 529, feed_10 = 545,
  soil_1 = 561, soil_2 = 577, soil_3 = 593, soil_4 = 609, soil_5 = 625, soil_6 = 641, soil_7 = 657, soil_8 = 673, soil_9 = 689, soil_10 = 705,
  brewary_1 = 721, brewary_2 = 737, brewary_3 = 753, brewary_4 = 769, brewary_5 = 785, brewary_6 = 801, brewary_7 = 817, brewary_8 = 833, brewary_9 = 849, brewary_10 = 865,
  water_1 = 881, water_2 = 897, water_3 = 913, water_4 = 929, water_5 = 945, water_6 = 961, water_7 = 977, water_8 = 993, water_9 = 1026, water_10 = 1042 
};


//int preset_mem_locatn[6][2] = {{21, 37}, {53, 69}, {85, 101},       // preset memory location's  
//                               {117, 133}, {149, 165}, {181, 197}
//};

/*
  int preset_mem_locatn[6][10] = {
  { 961, 977, 993, 1009, 65, 81, 97, 113, 129, 145 },    // milk and each sample have 10 presets and each preset contain 8 set values
  { 161, 177, 193, 209, 225, 241, 257, 273, 289, 305 },  // food
  { 321, 337, 353, 369, 385, 401, 417, 433, 449, 465 },  // feed
  { 481, 497, 513, 529, 545, 561, 577, 593, 609, 625 },  // soil
  { 641, 657, 673, 689, 705, 721, 737, 753, 769, 785 },  // brewary
  { 801, 817, 833, 849, 865, 881, 897, 913, 929, 945 }   // water
  };
*/

int preset_mem_locatn[6][10] = {
  { milk_1, milk_2, milk_3, milk_4, milk_5, milk_6, milk_7, milk_8, milk_9,   milk_10 },    // milk and each sample have 10 presets and each preset contain 8 set values
  { food_1, food_2, food_3, food_4, food_5, food_6, food_7, food_8, food_9,   food_10 },  // food
  { feed_1, feed_2, feed_3, feed_4, feed_5, feed_6, feed_7, feed_8, feed_9,   feed_10 },  // feed
  { soil_1, soil_2, soil_3, soil_4, soil_5, soil_6, soil_7, soil_8, soil_9,   soil_10 },  // soil
  { brewary_1, brewary_2, brewary_3, brewary_4, brewary_5, brewary_6, brewary_7, brewary_8, brewary_9, brewary_10 }, // brewary
  { water_1 , water_2 , water_3 , water_4 , water_5 , water_6 , water_7 , water_8 , water_9 , water_10 }   // water
};

int preset_lgc[6][8][2] = {{{250,0},{30,0,},{300,0},{10,0},{350,0},{40,0},{420,0},{60,0}},//milk  // this are the preset values we are writing initialy 
                            {{250,0},{30,0,},{300,0},{30,0},{350,0},{10,0},{420,0},{40,0}},   //food          // this are the tested preset by our laboratory person
                            {{200,0},{40,0,},{250,0},{40,0},{350,0},{30,0},{420,0},{90,0}},//feed
                            {{200,0},{20,0,},{300,0},{20,0},{420,0},{60,0},{0,0},{0,0}},//soil
                            {{200,0},{30,0,},{250,0},{20,0},{300,0},{20,0},{420,0},{30,0}},//brewery
                            {{300,0},{30,0,},{350,0},{30,0},{420,0},{60,0},{0,0},{0,0}}//water
                            };

int Cal_addr = 5, power = 0; 
int Ref_High1 = 420,  Ref_Low1 = 100;  // 222  // 440        // initially we storing the caliobation values
int Tem_High1 = 420, Temp_Low1 = 100;  // 200  // 400
int Kp = 45, Ki = 5, Kd = 44;                               // PID constants we are storing in the memory

void setup() 
{
  Serial.begin(9600);
  Wire.begin();  

  for (unsigned int i = 0 ; i < EEPROM.length() ; i++) {      /// first we clear the memory 
    EEPROM.write(i, 0);
  }
  EEPROM.write(30, 0);
  EEPROM.put(68,2); 
  EEPROM.put(34,20); //initial temp 20
  
  EEPROM.write(1, 50);                         // writing the basic values of settings variables
  EEPROM.write(2, 9);
  EEPROM.write(3, 1);
  EEPROM.write(4, 15);
  
  EEPROM.put(Cal_addr + 0, Temp_Low1);         // two point calibration values we are writing initially
  EEPROM.put(Cal_addr + 4, Ref_Low1);
  EEPROM.put(Cal_addr + 8, Tem_High1);
  EEPROM.put(Cal_addr + 12,Ref_High1);

  EEPROM.put(Cal_addr + 16, Kp);                // pid constants
  EEPROM.put(Cal_addr + 20, Ki);
  EEPROM.put(Cal_addr + 24, Kd);
  delay(100);
  
  for (int x = 0; x < 6; x++)       // this loop is for the writing the presets of different samples as we have 6 samples
  {
    for (int y = 0; y < 10; y++)       // each sample have 10 different presets
    {
      int size_mem = 0;
      for (int z = 0; z < 8; z++)    // and each preset contains 8 ramps
      {
//        EEPROM.put(preset_mem_locatn[x][y] + size_mem, preset_lgc[x][z][y]);
        if(y < 2)
        writeEEPROM(preset_mem_locatn[x][y] + size_mem, preset_lgc[x][z][y]);/// writing the tested values to the perticular mem location with given set values
        else
        writeEEPROM(preset_mem_locatn[x][y] + size_mem, 0);  // the input is not given that is why we have written the 0 values in ramps
        size_mem += 2;
      }
    }
  }


}

void loop() 
{

//  Serial.println("loop");

  if(!power)  //this is nothing but the loop to check the written values over the serial
  {
    delay(5000);
    for (int x = 0; x < 6; x++)
    {
      for (int y = 0; y < 10; y++)
      {
        int size_mem = 0;
        for (int z = 0; z < 8; z++)
        {
  //        EEPROM.get(preset_mem_locatn[x][y] + size_mem, preset_lgc[x][z][y]);
         Serial.print(readEEPROM(preset_mem_locatn[x][y] + size_mem)); Serial.print("  ");
          size_mem += 2;
        }
       Serial.println(y);
      }
     Serial.println("");
     Serial.println("");
    }
    power = 1;
  }
}


// Corrected functions for AT24CM02 (block select handled automatically)
int writeEEPROM(unsigned int eeaddress, int data) {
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

int readEEPROM(unsigned int eeaddress) {
  int deviceaddress = (eeaddress >= 0x8000) ? 0x51 : 0x50;
  if (eeaddress >= 0x8000) eeaddress -= 0x8000;

  Wire.beginTransmission(deviceaddress);
  Wire.write((byte)(eeaddress >> 8));   // MSB
  Wire.write((byte)(eeaddress & 0xFF)); // LSB
  Wire.endTransmission();
  Wire.requestFrom(deviceaddress, 2);
  int data = (Wire.read() << 8) | Wire.read();
  return data;
} 


//int writeEEPROM(int deviceaddress, unsigned int eeaddress, int data ) // function is use to written the values over the memory locations
//{
//  int dat[2];
//  dat[0] = data/10;
//  dat[1] = data%10;
//  for(int i=0;i<2;i++)
//  {
//    Wire.beginTransmission(deviceaddress);
//    Wire.write((int)(eeaddress + i >> 8));   // MSB
//    Wire.write((int)(eeaddress + i & 0xFF)); // LSB
//    Wire.write(dat[i]);
//    Wire.endTransmission();
//    delay(25);//-----------------11/05/2022 -- changed from 5 to 100
//  }
//  
//}
// 
//int readEEPROM(int deviceaddress, unsigned int eeaddress ) // function is use to read the values from the momery locations
//{
//  int rdata[2];
//  rdata[0] = 0xFF; rdata[1] = 0xFF;
//  for(int i=0;i<2;i++)
//  {
//    Wire.beginTransmission(deviceaddress);
//    Wire.write((int)(eeaddress + i >> 8));   // MSB
//    Wire.write((int)(eeaddress + i & 0xFF)); // LSB
//    Wire.endTransmission();
//   
//    Wire.requestFrom(deviceaddress,1);
//    if (Wire.available()) rdata[i] = Wire.read();
//  }
//  int r_data = (rdata[0] * 10) + rdata[1]; 
//  return r_data;
//}
