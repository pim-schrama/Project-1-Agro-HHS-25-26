#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "hardware.h"
#include "config.h"

#include "lcd.h"
#include "i2c.h"

volatile int seconds = 0;
int lastTargetSeconds = 0;
uint8_t timerRunning = 0;

int upTime = 5; // seconds

ISR(TIMER3_COMPA_vect){
    seconds++;
}

int z_Axis_Timer(int x){
    if(!timerRunning){
        lastTargetSeconds = x;
        seconds = 0;
        timerRunning = 1;
        TCCR3B &= ~((1 << CS32) | (1 << CS31) | (1 << CS30));
        TCCR3B |= (1 << CS32) | (1 << CS30); // start
    }

    if(seconds >= x){
        TCCR3B &= ~((1 << CS32) | (1 << CS31) | (1 << CS30));
        timerRunning = 0;
        return 1;
    }
    return 0;
}

void pickup_Program(int x){
    if(x == 1){
        MAGNET_PORT |= MAGNET_PIN;
        lcd_gotoxy(8, 3);
        lcd_print("ON ");
    }
    if(x == 2){
        MAGNET_PORT &= ~MAGNET_PIN;
        lcd_gotoxy(8, 3);
        lcd_print("OFF");
    }
}

void z_Axis_BreakPoint(void){
    HBRIDGE_Z_PORT &= ~HBRIDGE_RIGHT_Z_PIN;
            _delay_ms(5); // Short pause to reduce stress

            while (!z_Axis_Timer(6)) {
                emergency_Flag_Check();
                HBRIDGE_Z_PORT |= HBRIDGE_LEFT_Z_PIN;
            }
            HBRIDGE_Z_PORT &= ~HBRIDGE_LEFT_Z_PIN;
            _delay_ms(5); // Short pause before retrying
}

void z_Axis_Routine(int upDown){
    float current = 0;
    adcResetValues();

    lcd_gotoxy(15, 2);
    lcd_print("Down ");

    calibrateZAxisOffset(1); // Calibrate Z-axis offset before movement

    do {
        emergency_Flag_Check();
        HBRIDGE_Z_PORT |= HBRIDGE_RIGHT_Z_PIN;
        current = ampereSensor(1, adcSamples);

        if(current > CURRENT_Z_AXIS_BREAKPOINT) {
            z_Axis_BreakPoint();
            current = 0;
            adcResetValues();
        }
    } while (current < zAxisNoResistance);

    HBRIDGE_Z_PORT &= ~HBRIDGE_RIGHT_Z_PIN;
    current = 0;
    adcResetValues();

    pickup_Program(upDown); //object pick/drop

    lcd_gotoxy(15, 2);
    lcd_print("Up  ");
    functionState = f_Z_AXIS_UP;
    while (!z_Axis_Timer(upTime)) {
        emergency_Flag_Check();
        HBRIDGE_Z_PORT |= HBRIDGE_LEFT_Z_PIN;
    }
    HBRIDGE_Z_PORT &= ~HBRIDGE_LEFT_Z_PIN;

    coord_Switch();
}

