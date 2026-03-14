// Date : 12th Feb 2026
// Author : Gayatri
// Changed in LCD.cpp file in the function "main_menu" in the case 3 and 4 for the preset time and process time window.
// In the case 3 and 4 we have added the condition for the minute display when user set the time more than 60 sec then it will show in minute and second format.
// In preset random edition issue resolved
// after power on

// Date : 10th March 2026
// Author : Kishor M.
//Auto-resume functionality has been implemented.
//Processing time will be saved every 5 minutes for both New Process and Preset Menu operations.

#include "Arduino.h"
#include "Ext_Var.h"
#include "FspTimer.h"



//Adafruit_MAX31865 max_1 = Adafruit_MAX31865(4);
//Adafruit_MAX31865 max_2 = Adafruit_MAX31865(3);
//
//#define RREF      470
//#define RNOMINAL  100

//#define PERIOD_EXAMPLE_VALUE (32767)
//#define TCB_CMP_EXAMPLE_VALUE (32767)

//MAX6675 thermocouple(thermoCLK, thermoCS, thermoDO);

int Ref_High1 = 420,  Ref_Low1 = 100;  // 222  // 440
int Tem_High1 = 420, Temp_Low1 = 100;  // 200  // 400

void cur_time();
void Buzz1();
void sec_time();

Ticker timer2(cur_time, 50, 0);
Ticker Buzz_g(Buzz1, 1000, 1);
Ticker Second_t(sec_time, 1000, 0);
// -----------------------------------------------------------------------------------
String str_tmp = "30°C";
bool probe_buzz = 0, Probe_error, Lift_Pos;
int On_Off;
int val_p = 0;
// -----------------------------------------------------------------------------------
int Probe_check = 0, Probe1[2], temp_red = 0, power_on_temp = 0, zz = 0;
long timer = 0, Count_Down = 0, Speed_PID = 0;
float correct_val, temp_current = 0, thermo_Read, temp_read1 = 20, thermo_T_Read, thermo_T_Cal;
int Err_1_point, stop_wait = 0, scrub_t1, last_tick = 0, wait_tick = 0, Lift_in_P = 0, Step_Mot = 0;
bool Read_t1 = 0, Read_t2 = 1;
int t_count = 0;
// -----------------------------------------------------------------------------------------------------------------------------

void Buzz1()
{
  //  digitalWrite(Buzz, LOW);
  R_IOPORT_PinWrite(NULL, Buzz, BSP_IO_LEVEL_LOW);
}

void Mclass :: Buzz_call(int b_tm)         // We have called the buzzer in ticker and need to pass the turn on interval for beeping
{
  Buzz_g.interval(b_tm);
  //  digitalWrite(Buzz, HIGH);
  R_IOPORT_PinWrite(NULL, Buzz, BSP_IO_LEVEL_HIGH);
  Buzz_g.start();
}

FspTimer audio_timer;


void timer_callback(timer_callback_args_t __attribute((unused)) *p_args);

bool beginTimer(float rate) {
  uint8_t timer_type = GPT_TIMER;
  int8_t tindex = FspTimer::get_available_timer(timer_type);
  if (tindex < 0) {
    tindex = FspTimer::get_available_timer(timer_type, true);
  }
  if (tindex < 0) {
    return false;
  }

  FspTimer::force_use_of_pwm_reserved_timer();

  if (!audio_timer.begin(TIMER_MODE_PERIODIC, timer_type, tindex, rate, 0.0f, timer_callback)) {
    return false;
  }

  if (!audio_timer.setup_overflow_irq()) {
    return false;
  }

  if (!audio_timer.open()) {
    return false;
  }

  if (!audio_timer.start()) {
    return false;
  }
  return true;
}

// separate timer for motor

FspTimer motor_timer;

void motor_timer_callback(timer_callback_args_t __attribute((unused)) *p_args);

bool beginMotorTimer(float rate) {
  uint8_t timer_type = GPT_TIMER;
  int8_t tindex = FspTimer::get_available_timer(timer_type);
  if (tindex < 0) {
    tindex = FspTimer::get_available_timer(timer_type, true);
  }
  if (tindex < 0) {
    return false;
  }

  if (!motor_timer.begin(TIMER_MODE_PERIODIC, timer_type, tindex, rate, 0.0f, motor_timer_callback)) {
    return false;
  }

  if (!motor_timer.setup_overflow_irq()) {
    return false;
  }

  if (!motor_timer.open()) {
    return false;
  }

  if (!motor_timer.start()) {
    return false;
  }
  return true;
}




void setup()
{
  WDT.begin(8000);

  Temp.SETUP();
  // put your setup code here, to run once:
  //  pinMode(LCD_RS, OUTPUT);             // GLCD pins needs to push low intially
  R_IOPORT_PinCfg(NULL, LCD_RS, IOPORT_CFG_PORT_DIRECTION_OUTPUT);
  //  digitalWrite(LCD_RS, LOW);
  R_IOPORT_PinWrite(NULL, LCD_RS, BSP_IO_LEVEL_LOW);
  Serial.begin(9600);         // UART3 Default we use for the KBD
  pid.SETUP();      // this functions use for the pin definations
  Butt_P.SETUP();
  Mot.SETUP();
  LCD.SETUP();
  memory.SETUP();


  //  timer1.start(); // ticker start function to call infinite time
  timer2.start();
  Second_t.start();

  beginTimer(80);  //0.477f  //tick period = 12.5ms

  beginMotorTimer(4000);  //tick period = 0.25ms

}

void timer_callback(timer_callback_args_t __attribute((unused)) *p_args) {
  //  timer1.update();
  LCD.tempRiseCheckUpdate();
  timer2.update();
  Second_t.update();
  Buzz_g.update();
  Temp.Thermocouple_Update();
  if (!Butt_not_work) Butt_P.setInputFlags();          // button update in ISR
  if (pros < 2 && !Butt_not_work) Butt_P.save_editB(); // Save and Edit button

  //  pid.Stepper_Rotate(70, I_Step);  // 70usec is the delay between two steps and the I_step is the variable use to give the total path steps

}

void motor_timer_callback(timer_callback_args_t __attribute((unused)) *p_args) {
  // Only motor control here
  pid.Stepper_Rotate(70, I_Step);  // 70µs step delay
}



void loop()
{
  WDT.refresh();

  LCD.InputFlags();          // button reading function
  LCD.main_menu();           // main function where all function call in this function
}

void cur_time()
{
  if (accel) // this use for the increment of set values when long press
  {
    inc1++;
    if (inc1 > 8) {
      inc1 = accel = 0;
      inc2 = 1;
    }
  }
  if (Stop_timer)       // In process
  {
    static int chk_spd = 0;
    chk_spd += 50;
    if (chk_spd >= Speed_PID)     // time to call the PID function
    {
      pid.PID_Set();             // reading pid function when process will start
      chk_spd = 0;
    }
  }
  if ((pros == 2 && currentMenu == 3 && all_in_one[2][1] == 5) || currentMenu > 8) Mot.Limit_Dir_D(); // limit switch reading in preset and process time
}

void sec_time()                     // time function for every sec
{
  if (Stop_timer)                    // if the process start when ever the process will start "Stop_timer" this variable will become 1
  {
    cursorr = !cursorr;              // this is to blink the arroy every sec in the process runnig window
    if (minute_disp > 0)             // whenver the user set time minute_disp greater than 0
    {
      timer++;
      if (timer >= (1 * 59) && !last_tick) // for every minute count_down will increment
      {
        timer = 0;
        Count_Down++;   // for every minute this will increment
        FiveMinCounter++;
      }
    }
    if (Count_Down >= (minute_disp))
    {
      last_tick = 1; wait_tick++;
      if (wait_tick > 1)
      {
        Count_Down = timer = 0;   // count down for minute timer
        wait_tick = minute_disp = 0;
      }
    }
    if (Stop_R) {
      stop_wait++;      // wait time for the user exit from the process
      if (stop_wait > 5)  stop_wait = Stop_R = 0;
    }
    if (!up_dwn_f)                                         // in process user can lift the tray and after 2min tray will reset the botton for the heating
    {
      Lift_in_P++;
      if (Lift_in_P > 120)          // in process user can lift the tray and after 2 min it will automaticaly goed down
      {
        up_dwn_f = 1;
        Step_Count = Dir_Change = Lift_in_P = 0;                      // Down
        I_Step = Up_Max;
      }
    }
  }
  else
  {
    cursorr = 1;  // During setup mode, cursor should always be visible
  }
  if (Lift_F) x3++;
}


//void Pclass :: Stepper_Rotate(unsigned long t_dly, unsigned long step_s)  // stepper motor function needs to pass the step delay and the number of steps
//{
//  if (Step_Count < step_s)    // check the steps
//  {
//    Step_Mot++;
//    if (Step_Mot >= t_dly - 5)
//    {
//      Step_Mot = 0;
//      Step_Count++;
//      if (Step_Count >= I_Step)                 // this is to check the path provided done or not
//      {
//        I_Step = 0; x3 = 20;
//        if (pros == 2 && currentMenu == 3  && all_in_one[2][1] == 5) currentMenu = 4; // once the steps are done after calibration done window will appear
//        if (Stop_timer)
//        {
//          if (!up_dwn_f) dig_chk = 1; else dig_chk = chk_down_1 = 0;
//        }
//      }
//    }
//    //    digitalWrite(Limit_Dir, Dir_Change);  // direction pin use to channge the direction of rotation
//    R_IOPORT_PinWrite(NULL, Limit_Dir, (Dir_Change == HIGH) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
//
//    //    digitalWrite(Limit_Step, (Step_Mot < (t_dly / 2)) ? !On_Off : On_Off); // step pin need to provide the steps to the motor for rotation
//    R_IOPORT_PinWrite(NULL, Limit_Step, ((Step_Mot < (t_dly / 2)) ? !On_Off : On_Off) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
//
//  }
//}

// In Pid.cpp - Stepper_Rotate function

void Pclass :: Stepper_Rotate(unsigned long t_dly, unsigned long step_s)
{
  static int stepCounter = 0;

  if (Step_Count < step_s)
  {
    stepCounter++;

    // Calculate steps per timer tick for desired speed:
    // Timer runs at 1000 Hz = 1 ms interval
    // Timer runs at 2000 Hz = 0.5 ms interval
    // Timer runs at 4000 Hz = 0.25 ms interval
    // For 70µs step delay: 70µs / 500µs = ~0.14 timer ticks per step
    // This means we need ~7 timer ticks for each step (500µs * 7 = 3500µs = 3.5ms)

    // For 3.5ms step interval (285 Hz): stepCounter >= 7
    // For 2.5ms step interval (400 Hz): stepCounter >= 5
    // For 1.0ms step interval (1000 Hz): stepCounter >= 2
    // For 0.7ms step interval (~1428 Hz): stepCounter >= 1

    if (stepCounter >= 1)  // Adjust this number for desired speed
    {
      stepCounter = 0;
      Step_Count++;

      // Pulse the step pin
      R_IOPORT_PinWrite(NULL, Limit_Step, BSP_IO_LEVEL_HIGH);
      delayMicroseconds(10);
      R_IOPORT_PinWrite(NULL, Limit_Step, BSP_IO_LEVEL_LOW);

      // Set direction
      R_IOPORT_PinWrite(NULL, Limit_Dir, (Dir_Change == HIGH) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
      if (Step_Count >= step_s)
      {
        I_Step = 0;
        x3 = 20;
        if (pros == 2 && currentMenu == 3 && all_in_one[2][1] == 5) currentMenu = 4;
        if (Stop_timer)
        {
          if (!up_dwn_f) dig_chk = 1; else dig_chk = chk_down_1 = 0;
        }
      }
    }
  }
}


// --------------------------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------End--------------------------------------------------------------------------------------------
