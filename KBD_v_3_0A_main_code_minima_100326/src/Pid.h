#ifndef Pid_h
#define Pid_h

//#define ZCD_PIN 20    ----not use in code 110625
//const bsp_io_port_pin_t  ZCD_PIN = BSP_IO_PORT_0X_PIN_0X;


class Pclass
{
  public :
    Pclass();
    void SETUP();
    void PID_Set();
    void Temp_Read1();
    void pid_interval(float, float);
    void PID_Action(float);
    void Read_Thermo_P();
    void Stepper_Rotate(unsigned long t_dly, unsigned long step_s);
    int writeEEPROM(unsigned int, int);
    int readEEPROM(unsigned int) ;
    void EEPROM_ClearFast();
    void EEPROM_ClearFast_Preset();
};

extern Pclass pid;

#endif
