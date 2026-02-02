#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdlib.h>
#include "hardware.h"
#include "config.h"

#include "lcd.h"
#include "i2c.h"

void move_Motor_Y(int32_t target, uint8_t speed){
    timer1Active = 1;

    targetCount_Y = target;
    motorActive_Y = 1;

    if(target > encoderCount_Y){
        yMovingForward = 1;
        OCR5A = 0; OCR5B = speed;
    } else {
        yMovingForward = 0;
        OCR5A = speed; OCR5B = 0;
    }
}





