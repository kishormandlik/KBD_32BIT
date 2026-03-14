#ifndef Motor_h
#define Motor_h

//#define Buzz  0          // Buzzer pin output
//#define SCRUBBER  1      // SCRUBBER pin output
//#define SSR  7
const bsp_io_port_pin_t  Buzz = BSP_IO_PORT_04_PIN_10;
const bsp_io_port_pin_t  SCRUBBER = BSP_IO_PORT_00_PIN_13;
const bsp_io_port_pin_t  SSR = BSP_IO_PORT_04_PIN_09;

//#define thermoDO   5
//#define thermoCLK  6
//#define thermoCS   11
//const bsp_io_port_pin_t  thermoDO = BSP_IO_PORT_01_PIN_10;
//const bsp_io_port_pin_t  thermoCS = BSP_IO_PORT_01_PIN_12;
//const bsp_io_port_pin_t  thermoCLK = BSP_IO_PORT_01_PIN_11;

//const bsp_io_port_pin_t thermoDO = BSP_IO_PORT_01_PIN_10; // SO D12
//const bsp_io_port_pin_t thermoCS   = BSP_IO_PORT_01_PIN_12; // CS  D10
//const bsp_io_port_pin_t thermoCLK = BSP_IO_PORT_01_PIN_11; // SCK   D13


//on kdi pcb minima
#define thermoDO 12
#define thermoCS 10  //cs2
#define thermoCLK 13

//#define Max_CS   10

// 14 to 21 pins are allocated to GLCD data pins
// 26, 34, 35, 36, 37 pins are allocated to GLCD Control pins

//#define AC_Mot 28         // AC_Mot pin output   ----not use in code 110625
//#define DC_Mot 39         // DC_Mot pin output
//const bsp_io_port_pin_t  AC_Mot = BSP_IO_PORT_0X_PIN_0X;
//const bsp_io_port_pin_t  DC_Mot = BSP_IO_PORT_0X_PIN_0X;



//#define Limit_Dir 30      // Stepper direction pin output        Lift Up
//#define Limit_Step 31     // Stepper step pin output        Lower
//#define Motor_Enble 32
const bsp_io_port_pin_t  Limit_Dir = BSP_IO_PORT_02_PIN_05;  //CW+
const bsp_io_port_pin_t  Limit_Step = BSP_IO_PORT_02_PIN_06; //CLK+
const bsp_io_port_pin_t  Actu_dwn_LmT = BSP_IO_PORT_04_PIN_08;

//#define Actu_dwn_LmT 33    // Actu_dwn_LmT pin output
// #define Actu_DWN 32    // Actu_DWN pin output

const bsp_io_port_pin_t  Motor_Enble = BSP_IO_PORT_02_PIN_04;  //EN+


//#define LCD_RS 37      // LCD_RS pin output old pcb

//#define LCD_RS 34      // LCD_RS pin output
//#define L_Sensor 38     // L_Sensor pin output ----not use in code 110625
const bsp_io_port_pin_t  LCD_RS = BSP_IO_PORT_03_PIN_04;



class Mclass
{
  public :
    Mclass();
    void SETUP();
    //    int up_down_lift(int, char[], int);
    int up_down_lift(int, const uint8_t[], int);
    void Top_scrn();
    void Buzz_call(int);

    int getXCoord(int x, int XMAX);
    int getYCoord(int y, int YMAX);
    void drawGraph(int val[], int sizeArray);
    int getMaxVal(int arrayC[], int len);
    int arrayLength(int arraySize);
    void drawRHLine(int x1, int y1, int x2, int y2, int space);
    void drawRVLine(int x1, int y1, int x2, int y2, int space);
    void Buzz_t(int t);
    void Limit_Dir_fun();
    void Limit_Dir_D();
};

extern Mclass Mot;

#endif
