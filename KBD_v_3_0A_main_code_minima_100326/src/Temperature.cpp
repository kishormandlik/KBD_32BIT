#include "Arduino.h"
#include "Ext_Var.h"


const bsp_io_port_pin_t  MISO_PIN = BSP_IO_PORT_01_PIN_10;
const bsp_io_port_pin_t  SCLK_PIN = BSP_IO_PORT_01_PIN_11;
const bsp_io_port_pin_t  CS1_PIN = BSP_IO_PORT_01_PIN_13;
const bsp_io_port_pin_t  CS2_PIN = BSP_IO_PORT_01_PIN_12;



//void Read_thermo();
//Ticker timer1(Read_thermo, 1500, 0);

float TEMP_DEG_RAW1 = 20, TEMP_DEG_RAW2 = 20;

byte spiread(void);
float Selection_Of_Thermocouple(bsp_io_port_pin_t ChipSelectionPin);

void READ_THERMOCOUPLE();
Ticker TEMP_READING(READ_THERMOCOUPLE, 2000, 0);

//void READ_THERMOCOUPLE2();
//Ticker TEMP_READING2(READ_THERMOCOUPLE2, 2500, 0);

//void Thermocouple_TEMP_Conversion();
//Ticker TEMP_Conversion(Thermocouple_TEMP_Conversion, 3000, 0);
//------------------------------------------------------------------------------------------------
bsp_io_level_t MISO_pin_state;

Tclass::Tclass()
{}

void Tclass :: SETUP()
{
  //  READ_THERMOCOUPLE();
  R_IOPORT_PinCfg(NULL, MISO_PIN, IOPORT_CFG_PORT_DIRECTION_INPUT);
  R_IOPORT_PinCfg(NULL, SCLK_PIN, IOPORT_CFG_PORT_DIRECTION_OUTPUT);
  R_IOPORT_PinCfg(NULL, CS1_PIN, IOPORT_CFG_PORT_DIRECTION_OUTPUT);
  R_IOPORT_PinCfg(NULL, CS2_PIN, IOPORT_CFG_PORT_DIRECTION_OUTPUT);

  TEMP_READING.start();
  //  TEMP_Conversion.start();
  // timer1.start(); // ticker start function to call infinite time


}

float Selection_Of_Thermocouple(bsp_io_port_pin_t ChipSelectionPin) //(uint8_t )
{
  uint16_t v;

  //  digitalWrite(ChipSelectionPin, LOW);
  R_IOPORT_PinWrite(NULL, ChipSelectionPin, BSP_IO_LEVEL_LOW);
  delayMicroseconds(10);

  v = spiread();
  v <<= 8;
  v |= spiread();

  //  digitalWrite(ChipSelectionPin, HIGH);
  R_IOPORT_PinWrite(NULL, ChipSelectionPin, BSP_IO_LEVEL_HIGH);

  if (v & 0x4)
  {
    // uh oh, no thermocouple attached!
    //    return NAN;
    return 0;

  }
  v >>= 3;

  return v * 0.25;


}


void Tclass :: Thermocouple_Update()
{
  TEMP_READING.update();
  //  timer1.update();
}

void READ_THERMOCOUPLE()
{
  TEMP_DEG_RAW1  = Selection_Of_Thermocouple(CS1_PIN);
  TEMP_DEG_RAW2  = Selection_Of_Thermocouple(CS2_PIN);

  Read_t1 = ! Read_t1;

  if (!TEMP_DEG_RAW1) temp_read1 = TEMP_DEG_RAW2;
  else               temp_read1 = TEMP_DEG_RAW1;
  // Serial.print("temp_read1 :");Serial.println(temp_read1);
}

byte spiread(void)
{
  int i;
  byte d = 0;

  for (i = 7; i >= 0; i--)
  {
    //    digitalWrite(SCLK, LOW);
    R_IOPORT_PinWrite(NULL, SCLK_PIN, BSP_IO_LEVEL_LOW);
    delayMicroseconds(10);
    if (R_IOPORT_PinRead(NULL, MISO_PIN, &MISO_pin_state) == FSP_SUCCESS && MISO_pin_state == BSP_IO_LEVEL_HIGH)
    {
      //    if (digitalRead(MISO))
      {
        // set the bit to 0 no matter what
        d |= (1 << i);
      }
    }
    //    digitalWrite(SCLK, HIGH);
    R_IOPORT_PinWrite(NULL, SCLK_PIN, BSP_IO_LEVEL_HIGH);
    delayMicroseconds(10);
  }
  return d;
}


//void Read_thermo()         // to read the function every 1500milli sec interval
//{
//  Read_t1 = ! Read_t1;
//}

void Pclass::Read_Thermo_P()  // function is use to read the temperature
{
  String uio = "";
  if (Read_t1 != Read_t2)
  {
    //    temp_read1 = thermocouple.readCelsius();

    //----------------------------2 point calibration--------------------------------------------------------------------
    thermo_Read = (((temp_read1 - Temp_Low1) * (Ref_High1 - Ref_Low1)) / (Tem_High1 - Temp_Low1)) + Ref_Low1; // two point cal values passed to the formulae

    //---------------------1 point calibration---------------------------------------------------------------------------
    Err_1_point = sett_lgc[2][0] - 50;                    // one point calibration
    thermo_T_Read = thermo_Read + Err_1_point;            // add or subtract the one point claibrated value

    //---------------------------------Probe error---------------------------------------------------------------
    if ( temp_read1 <= 0 ) // probe error finding condition
    {
      //----------------SSR off --------------------------------------------------------------------------------
      if (InProcessFlag == 1)     R_IOPORT_PinWrite(NULL, safteyRelay, BSP_IO_LEVEL_LOW);

      Probe_error = 0;                                            // If shows error check the thermocouple connected or not
      probe_buzz = ! probe_buzz;
      if (!probe_buzz) //-----------------------------------------with this if else we are displaying the error condition
      {
        str_tmp = uio + "Error";  // requires enableUTF8Print() for °C
        Mot.Buzz_call(200);                             // beeping for the error condition
      }
      else
      {
        str_tmp = uio + "     ";  // requires enableUTF8Print() for °C           // flipping the error and blank screen for error occurs
      }
    }
    else                     // if temperature is greater than the 99 then display condition is handle by this statement
    {
      if (InProcessFlag == 1)
        //          digitalWrite(safteyRelay, HIGH);
        R_IOPORT_PinWrite(NULL, safteyRelay, BSP_IO_LEVEL_HIGH);
      if (data_log == 1)         // Starts temp data collection after process starts
      {
        t_count++;
        if (t_count == 40)      //Add temp value in array for graph after every minute
        {
          //          static int val_p=0;
          t_count = 0;
          val_p++;                   // Array location for temp value
          temp_log[val_p] = thermo_T_Read;
        }
      }

      Probe_error = 1;
      if (int(thermo_T_Read) > 99) uio = ""; else uio = " "; //-----------for screen print handling of temp display
      str_tmp = uio + int(thermo_T_Read) + "°C";  // requires enableUTF8Print() for °C

    }
    //    Step_Count = 0;
    Read_t2 = Read_t1;
  }
}


Tclass Temp = Tclass();
