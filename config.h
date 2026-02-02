#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>

// ============================================== Definitions ==============================================

// ======== Debounce ==========
#define DEBOUNCE40 _delay_ms(40)
#define DEBOUNCE50 _delay_ms(50)
#define DEBOUNCE60 _delay_ms(60)

// ======== Numpad ==========
#define ROWS 4
#define COLS 3

// ======= UPTIME ==========
#define UPTIME_2SECONDS 2 
#define UPTIME_7SECONDS 5 

// ======= ADC ==========
#define adcSamples 25 // Number of samples for ADC averaging

// ======= Max blocks ==========
#define MAX_BLOCKS 99 // Maximun movable blocks in one go

// ======= Ampere sensor ==========
#define CURRENT_Z_AXIS_THRESHOLD 1202 // Voltage threshold for Z-axis current sensor (X1000)
#define CURRENT_Z_AXIS_BREAKPOINT 1800 // Voltage breakpoint for Z-axis current sensor (X1000)

// ======= LCD ==========
#define LCD_COLUMNS 20
#define LCD_ROWS    4

// ======= Motors ==========
#define MOTOR_SPEED_MAX 255 // Maximum peed for X and Y motors
#define MOTOR_SPEED_HOME 155 // Minimum speed for X and Y motors
#define MOTOR_SPEED_HOME_2 80 // Home speed for X and Y motors
#define MOTOR_SPEED_CASUAL 205 // Casual speed for X and Y motors

#define X_HOME_OFFSET   1000 // Offset for X home position
#define X_HOME_OFFSET_2   500 // Offset for X home position with extra margin
#define X_COUNTS        1150
#define POS1X (5850) // X coordinate for position 1
#define POS2X (4540) // X coordinate for position 2
#define POS3X (3350) // X coordinate for position 3
#define POS4X (2190) // X coordinate for position 4
#define POS5X (1050) // X coordinate for position 5
#define Y_HOME_OFFSET   2350 // Offset for Y home position
#define Y_HOME_OFFSET_2   1000 // Offset for Y home position with extra margin
#define Y_COUNTS        3200
#define POS1Y (18000) // Y coordinate for position 1
#define POS2Y (15000) // Y coordinate for position 2
#define POS3Y (11900) // Y coordinate for position 3
#define POS4Y (8700) // Y coordinate for position 4
#define POS5Y (5550) // Y coordinate for position 5

// ============================================== Extern variables & Function prototypes ==============================================

// ======== Extern variables ==========
extern uint8_t inputEndPosRetrieved;
extern uint8_t coordinatesReceived;
extern uint8_t blockCountRecieved;
extern uint8_t blockCountRecieved2;
extern uint8_t timerRunning;

extern int coordCount, coordCountPickDrop;

extern int zAxisNoResistance;
extern int check;
//extern int highestResistanceZAxis;

extern volatile int seconds;
extern int lastTargetSeconds;

extern int blocks;

extern int upTime;

extern int coordSwitchCount;
extern int coordSwitchCount2;
extern int coordSwitchCount3;

extern uint8_t backAndForth;

extern int xEnd, yEnd;
extern int xEndCounts, yEndCounts;

// ======= Encoder variables ==========
// -------------------- X-as --------------------
extern volatile int16_t encoderCount_X;
extern volatile int16_t targetCount_X;
extern volatile uint8_t motorActive_X;

// -------------------- Y-as --------------------
extern volatile int16_t encoderCount_Y;
extern volatile int16_t targetCount_Y;
extern volatile uint8_t motorActive_Y;

extern uint8_t timer1Active;

extern volatile uint8_t xMovingForward;
extern volatile uint8_t yMovingForward;


// ======= Arrays ==========
extern int xEndArr[MAX_BLOCKS + 1];
extern int yEndArr[MAX_BLOCKS + 1];
extern int xEndDropOffArr[MAX_BLOCKS + 1];
extern int yEndDropOffArr[MAX_BLOCKS + 1];

extern char buf[8];

// ================ Enums ================
enum lcdState{
    l_IDLE,
    l_BOOT,
    l_START,
    l_HOME,
    l_BLOCK,
    l_COORD,
    l_XY_AXIS,
    l_Z_AXIS,
};

enum functionState{
    f_IDLE,
    f_HOME,
    f_XY_AXIS,
    f_Z_AXIS_UP,
};

extern enum functionState functionState;
extern enum lcdState lcdState;


// ======== Function prototypes ==========

// From adc.c
    int adc_Read(int ch);
    int adc_Average(uint8_t ch, int samples);
    float ampereSensor(int pin, int samples);
    void calibrateZAxisOffset(int pin);
    void adcResetValues(void);
// From user_input.c
    int block_Count(void);
    void pickup_Dropoff_Pos(void);
    int keypad_Getkey(void);
    int processKey(int key);
    int key_To_Number(int key);
    void coord_Switch(void);
// From x_axis.c
    void move_Motor_X(int32_t counts, uint8_t speed);
// From y_axis.c
    void move_Motor_Y(int32_t counts, uint8_t speed);
// From z_axis.c
    void z_Axis_Routine(int upDown);
    void pickup_Program(int x);
    int z_Axis_Timer(int x);
    void z_Axis_BreakPoint(void);
// From main.c
    int startButton(void);
    void home_Crane(void);
    void motor_X_Y_Axis(void);
    void motor_Z_Axis(void);
    void motor_Stop_All(void);
    void end_Program(void);
    void emergency_Flag_Check(void);
    // Initialization functions
        void init_Crane(void);
        void init_Numpad(void);
        void init_Hardware(void);
        void init_adc(void);
        void init_Encoder_Interupt(void);
        void init_Emergency_Interupt(void);
// From lcd_blueprints.c
    void lcd_Boot_Blueprint(int x);
    void lcd_homeing(void);
    void lcd_blocks(void);
    void lcd_coords(void);
    void lcd_xy(void);
    void lcd_z(void);
    void lcd_pick_drop(int backAndForth);
    void lcd_Blueprint_Blocks(int x, int blocks);
    void lcd_Get_Coords_Blueprint(int num, char type, int position);
    void lcd_endprogram(void);
    void lcd_Emergency_Reprint();
    void lcd_HardCoded_Blueprint(void);
// From HardCodedTasks.c
    int hardCodedTasks(void);
    void task1(void);
    void task2(void);
    void task3(void);
    void task4(void);
    void task5(void);


#endif