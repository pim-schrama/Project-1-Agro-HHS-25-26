#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdlib.h>
#include "config.h"
#include "hardware.h"

#include "lcd.h"
#include "i2c.h"

// ================================= Prototypes =================================
int startButton(void);
void home_Crane(void);
void motor_X_Y_Axis(void);
void motor_Z_Axis(void);
void end_Program(void);
void emergency_Flag_Check(void);
void motor_Stop_Y(void);

// ================================= State Variables =================================
uint8_t coordinatesReceived = 0;
uint8_t inputEndPosRetrieved = 0;
uint8_t emergencyActive = 0;
uint8_t craneHomed = 0;

int blocks = 0;

int savedSeconds = 0;

int xEnd = 0, yEnd = 0;
int xEndCounts = 0, yEndCounts = 0;

int xEndArr[MAX_BLOCKS + 1];
int yEndArr[MAX_BLOCKS + 1];
int xEndDropOffArr[MAX_BLOCKS + 1];
int yEndDropOffArr[MAX_BLOCKS + 1];

char buf[8];

// ================================= Encoder Variables =================================

uint8_t timer1Active = 0;

volatile int16_t encoderCount_X = 0;
volatile int16_t targetCount_X  = 0;

volatile int16_t encoderCount_Y = 0;
volatile int16_t targetCount_Y  = 0;

volatile uint8_t motorActive_X  = 0;
volatile uint8_t motorActive_Y  = 0;

// For filtering
volatile uint8_t last_YA = 0;
volatile uint8_t last_YB = 0;

volatile uint8_t xMovingForward = 1;
volatile uint8_t yMovingForward = 1;


// ================================= Enum =========================================

enum functionState functionState = f_IDLE;
enum lcdState lcdState = l_IDLE;

// ================================= PWM / Timer =================================

// ----- PWM Initialization -----
void PWM_X_init(void){
    TCCR4A = (1 << COM4A1) | (1 << COM4B1) | (1 << WGM40);
    TCCR4B = (1 << WGM42) | (1 << CS41);
    OCR4A = 0;
    OCR4B = 0;
}

void PWM_Y_init(void){
    TCCR5A = (1 << COM5A1) | (1 << COM5B1) | (1 << WGM50);
    TCCR5B = (1 << WGM52) | (1 << CS51);
    OCR5A = 0;
    OCR5B = 0;
}

// ----- Timer1 1 kHz interrupt for motor stop -----
void timer1_init_1kHz(void){
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    TCCR1B |= (1 << WGM12);
    OCR1A = 249;            // 1 kHz
    TCCR1B |= (1 << CS11) | (1 << CS10);
    TIMSK1 |= (1 << OCIE1A);
}

ISR(TIMER1_COMPA_vect){
   // X-axis
    if (motorActive_X) {
        if (xMovingForward) {
            if (encoderCount_X >= targetCount_X) { OCR4A = 0; OCR4B = 0; motorActive_X = 0; }
        } else {
            if (encoderCount_X <= targetCount_X) { OCR4A = 0; OCR4B = 0; motorActive_X = 0; }
        }
    }

    // Y-axis
    if (motorActive_Y) {
        if (yMovingForward) {
            if (encoderCount_Y >= targetCount_Y) { OCR5A = 0; OCR5B = 0; motorActive_Y = 0; }
        } else {
            if (encoderCount_Y <= targetCount_Y) { OCR5A = 0; OCR5B = 0; motorActive_Y = 0; }
        }
    }

}

// ================================= Z-axis Timer Initialisations ===============================

void init_Timer3(void){

    TCCR3A = 0;
    TCCR3B = 0;
    TCNT3  = 0;  

    TCCR3B |= (1 << WGM32);

    OCR3A = 15624;  // 1Hz

    // Enable Compare Match
    TIMSK3 |= (1 << OCIE3A);

}


// ================================= Hardware Initialisations =================================

void init_Hardware(void){
    START_BUTTON_DDR &= ~START_BUTTON_PIN;
    MANUAL_SWITCH_DDR &= ~MANUAL_SWITCH_PIN;
    MAGNET_DDR |= MAGNET_PIN;
    HBRIDGE_Z_DDR |= HBRIDGE_RIGHT_Z_PIN | HBRIDGE_LEFT_Z_PIN;
    HOME_DDR &= ~(HOME_X_PIN | HOME_Y_PIN);
    LCD_VCC_DDR |= LCD_VCC_PIN;
}

void init_Numpad(void){
    ROW_DDR  |= 0x0F;       
    ROW_PORT |= 0x0F;       
    COL_DDR  &= ~0x07;      
    COL_PORT |= 0x07;      
}

void init_adc(void){
    ADMUX = (1 << REFS0);                  
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

void init_Encoder_Interupt(void){
    // X encoder PD2/PD3
    DDRD  &= ~((1 << PD2) | (1 << PD3)); 
    PORTD |=  (1 << PD2) | (1 << PD3);   // enable pull-ups

    // Y encoder PE4/PE5
    DDRE  &= ~((1 << PE4) | (1 << PE5));
    PORTE |=  (1 << PE4) | (1 << PE5);   // enable pull-ups

    // INT2: EICRA (ISC20/ISC21)
    EICRA = (EICRA & ~((1<<ISC21)|(1<<ISC20))) | (1<<ISC20);

    // INT4: EICRB (ISC40/ISC41)
    EICRB = (EICRB & ~((1<<ISC41)|(1<<ISC40))) | (1<<ISC40);

    EIMSK |= (1<<INT2) | (1<<INT4);


    last_YA = (PINE & (1 << PE4)) != 0;
    last_YB = (PINE & (1 << PE5)) != 0;
}

void init_Emergency_Interupt(void){
    EMERGENCY_BUTTON_DDR &= ~EMERGENCY_BUTTON_PIN;
    PCICR |= (1 << PCIE1);
    PCMSK2 |= (1 << PCINT9);

}

// ----- Crane Init -----
void init_Crane(void){
    init_Hardware();
    init_Numpad();
    init_adc();
    init_Encoder_Interupt();
    init_Emergency_Interupt();

    init_Timer3();

    PWM_X_OCAB_DDR |= PWM_X_OCA_PIN | PWM_X_OCB_PIN;
    PWM_Y_OCAB_DDR |= PWM_Y_OCA_PIN | PWM_Y_OCB_PIN;
    PWM_X_OCAB_PORT &= ~(PWM_X_OCA_PIN | PWM_X_OCB_PIN);
    PWM_Y_OCAB_PORT &= ~(PWM_Y_OCA_PIN | PWM_Y_OCB_PIN);
    
    PWM_X_init();
    PWM_Y_init();
    timer1_init_1kHz();

    MAGNET_PORT &= ~MAGNET_PIN; // Magnet off
}

// ================================= Encoder ISRs =================================
ISR(INT2_vect) {   // X-axis
    uint8_t a = (PIND & (1 << PD2)) != 0;
    uint8_t b = (PIND & (1 << PD3)) != 0;

    if(a == b) encoderCount_X++;
    else       encoderCount_X--;
}

ISR(INT4_vect) {   // Y-axis
    uint8_t a = (PINE & (1 << PE4)) != 0;
    uint8_t b = (PINE & (1 << PE5)) != 0;

    if(a != last_YA || b != last_YB){ // update only on state change
        if(a == b) encoderCount_Y++;
        else       encoderCount_Y--;
        last_YA = a;
        last_YB = b;
    }
}

// ================================= Motor Functions =================================

void motor_X_Y_Axis(void){

    lcd_xy();
    lcdState = l_XY_AXIS;
    functionState = f_XY_AXIS;

    timer1Active = 1;

    emergency_Flag_Check();

    move_Motor_X(xEndCounts, MOTOR_SPEED_MAX);
    move_Motor_Y(yEndCounts, MOTOR_SPEED_MAX);

    while(motorActive_X || motorActive_Y){
        emergency_Flag_Check();
        if(encoderCount_X == POS1X){ lcd_gotoxy(10,3); lcd_print("1");}
        if(encoderCount_X == POS2X){ lcd_gotoxy(10,3); lcd_print("2");}
        if(encoderCount_X == POS3X){ lcd_gotoxy(10,3); lcd_print("3");}
        if(encoderCount_X == POS4X){ lcd_gotoxy(10,3); lcd_print("4");}
        if(encoderCount_X == POS5X){ lcd_gotoxy(10,3); lcd_print("5");}

        if(encoderCount_Y == POS1Y){ lcd_gotoxy(12,3); lcd_print("1");}
        if(encoderCount_Y == POS2Y){ lcd_gotoxy(12,3); lcd_print("2");}
        if(encoderCount_Y == POS3Y){ lcd_gotoxy(12,3); lcd_print("3");}
        if(encoderCount_Y == POS4Y){ lcd_gotoxy(12,3); lcd_print("4");}
        if(encoderCount_Y == POS5Y){ lcd_gotoxy(12,3); lcd_print("5");}
    }

    timer1Active = 0;
}

void motor_Z_Axis(void){
    lcd_z();
    lcdState = l_Z_AXIS;
    lcd_pick_drop(backAndForth);
    lcd_Blueprint_Blocks(2, coordSwitchCount3);

    emergency_Flag_Check();

    z_Axis_Routine(backAndForth);
}

void motor_Stop_X(void){
    OCR4A = 0; OCR4B = 0;
    motorActive_X = 0;
}

void motor_Stop_Y(void){
    OCR5A = 0; OCR5B = 0;
    motorActive_Y = 0;
}

void motor_Stop_All(void){
    motor_Stop_X();
    motor_Stop_Y();
    HBRIDGE_Z_PORT &= ~(HBRIDGE_LEFT_Z_PIN | HBRIDGE_RIGHT_Z_PIN);
}

// ================================= Emergency ISR =================================
ISR(PCINT1_vect){ 
  if(!(EMERGENCY_BUTTON_PIN_REG & EMERGENCY_BUTTON_PIN)) {
    motor_Stop_All();
    emergencyActive = 1;
  }
}

void emergency_Flag_Check(void){
    if(timerRunning){
        // save timer count / seconds and pause timer
        savedSeconds = seconds;
    }
    if((!(EMERGENCY_BUTTON_PIN_REG & EMERGENCY_BUTTON_PIN)) || emergencyActive) {
        lcd_clear();
        while(!(EMERGENCY_BUTTON_PIN_REG & EMERGENCY_BUTTON_PIN)){
            lcd_gotoxy(3, 0);
            lcd_print("EMERGENCYBREAK");
            lcd_gotoxy(0, 2);
            lcd_print("!Check for mistakes!");
            lcd_gotoxy(0, 3);
            lcd_print("Let go & press start");
        }
        emergencyActive = 0;
        lcd_Emergency_Reprint();

        switch(functionState){
            case(f_IDLE): break;
            case(f_HOME): home_Crane(); break;
            case(f_XY_AXIS): motor_X_Y_Axis(); break;
            case(f_Z_AXIS_UP):
                seconds = savedSeconds;
                z_Axis_Timer(lastTargetSeconds);
                break;
        }
    }
}

// ============================== Start-/End- Functions ===========================

int startButton(void){
    functionState = f_IDLE;
    static uint8_t Pressed = 0;
    if((!(START_BUTTON_PIN_REG & START_BUTTON_PIN)) && !Pressed){
        Pressed = 1;
    }
    return Pressed;
}

void manualButton(void){
    functionState = f_IDLE;
    static uint8_t Pressed = 0;
    if((MANUAL_SWITCH_PIN_REG & MANUAL_SWITCH_PIN) && !Pressed){
        Pressed = 1;
        MANUAL_SWITCH_PORT |= MANUAL_SWITCH_PIN;
    }
    if((MANUAL_SWITCH_PIN_REG & MANUAL_SWITCH_PIN) && Pressed){
        Pressed = 0;
        MANUAL_SWITCH_PORT &= ~MANUAL_SWITCH_PIN;
    }
}

// ---- Home Crane Routine ----
void home_Crane_Routine(char axis, int speed) {
    emergency_Flag_Check();
    if(axis == 'Y') {
        OCR5A = speed;
        OCR5B = 0;

        while(PIN_HOME & HOME_Y_PIN) emergency_Flag_Check(); // wait for home switch

        OCR5A = 0;
        OCR5B = 0;
        motorActive_Y = 0;
        encoderCount_Y = 0;    // reset after home
    } else if(axis == 'X') {
        OCR4A = speed;
        OCR4B = 0;

        while(PIN_HOME & HOME_X_PIN) emergency_Flag_Check();

        OCR4A = 0;
        OCR4B = 0;
        motorActive_X = 0;
        encoderCount_X = 0;
    }
}

void home_Crane(void){
   /* RESET_DDR |= RESET_PIN;
    RESET_PORT |= RESET_PIN; // Reset pin high
    _delay_ms(10);*/

    lcd_homeing();
    lcdState = l_HOME;
    functionState = f_HOME;
    
    home_Crane_Routine('X', MOTOR_SPEED_HOME);
    home_Crane_Routine('Y', MOTOR_SPEED_HOME);

    timer1Active = 1;

    emergency_Flag_Check();

    move_Motor_X(X_HOME_OFFSET_2, MOTOR_SPEED_CASUAL);
    move_Motor_Y(Y_HOME_OFFSET_2, MOTOR_SPEED_CASUAL);

    while(motorActive_X || motorActive_Y) emergency_Flag_Check();

    home_Crane_Routine('X', MOTOR_SPEED_HOME_2);
    home_Crane_Routine('Y', MOTOR_SPEED_HOME_2);

    timer1Active = 1;

    emergency_Flag_Check();

    move_Motor_X(X_HOME_OFFSET, MOTOR_SPEED_CASUAL);
    move_Motor_Y(Y_HOME_OFFSET, MOTOR_SPEED_CASUAL);

    while(motorActive_X || motorActive_Y) emergency_Flag_Check();


    timer1Active = 0;
    craneHomed = 1;
}

void end_Program(void){
    if (coordSwitchCount2 < blocks) {
        return;
    }

    functionState = f_IDLE;
    lcd_endprogram();

    motor_Stop_All();
    
    RESET_PORT &= ~RESET_PIN; // Reset pin low

    while(1);
}

// ================================= Main =================================
int main(void){
    init_Crane();

    LCD_VCC_DDR  |= LCD_VCC_PIN;
    LCD_VCC_PORT |= LCD_VCC_PIN;
    _delay_ms(100); // wait for LCD to power up

    i2c_init();
    lcd_init();

    lcd_backlight_on();

    emergency_Flag_Check();

    lcd_Boot_Blueprint(1);
    lcdState = l_BOOT;
    _delay_ms(1000); // wait for LCD to stabilize

    sei();
    _delay_ms(100); // wait for interrupts to stabilize

    lcd_Boot_Blueprint(2);
    lcdState = l_START;

    while(1){
        if(startButton()){
            if(!craneHomed){
                home_Crane();
            }
            if(!coordinatesReceived){
                functionState = f_IDLE;
                blocks = block_Count();
                pickup_Dropoff_Pos();
            }

            motor_X_Y_Axis();
            motor_Z_Axis();
            functionState = f_IDLE;
            if(coordSwitchCount %2 != 0){
                home_Crane();
            }
        }else{
            // To extrenal arduino NANO
            manualButton();
        }
    }
    return 0;
}
