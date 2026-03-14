#ifndef Memory_h
#define Memory_h

//#define disk1 0x50  // AT24CM02 with A0,A1,A2 = GND

enum memory
{
  milk_1 = 79, milk_2 = 95, milk_3 = 111, milk_4 = 127, milk_5 = 143, milk_6 = 159, milk_7 = 175, milk_8 = 191, milk_9 = 207, milk_10 = 223,
  food_1 = 239, food_2 = 257, food_3 = 273, food_4 = 289, food_5 = 305, food_6 = 321, food_7 = 337, food_8 = 353, food_9 = 369, food_10 = 385,
  feed_1 = 401, feed_2 = 417, feed_3 = 433, feed_4 = 449, feed_5 = 465, feed_6 = 481, feed_7 = 497, feed_8 = 513, feed_9 = 529, feed_10 = 545,
  soil_1 = 561, soil_2 = 577, soil_3 = 593, soil_4 = 609, soil_5 = 625, soil_6 = 641, soil_7 = 657, soil_8 = 673, soil_9 = 689, soil_10 = 705,
  brewary_1 = 721, brewary_2 = 737, brewary_3 = 753, brewary_4 = 769, brewary_5 = 785, brewary_6 = 801, brewary_7 = 817, brewary_8 = 833, brewary_9 = 849, brewary_10 = 865,
  water_1 = 881, water_2 = 897, water_3 = 913, water_4 = 929, water_5 = 945, water_6 = 961, water_7 = 977, water_8 = 993, water_9 = 1026, water_10 = 1042
};

class Zclass
{
  public :
    Zclass();
    void SETUP();
};

extern Zclass memory;

#endif
