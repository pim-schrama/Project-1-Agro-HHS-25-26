#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdlib.h>
#include "hardware.h"
#include "config.h"

#include "lcd.h"
#include "i2c.h"

void move_Motor_X(int32_t target, uint8_t speed){
    timer1Active = 1;

    targetCount_X = target;
    motorActive_X = 1;

    if(target > encoderCount_X){
        xMovingForward = 1;
        OCR4A = 0;
        OCR4B = speed;
    } else {
        xMovingForward = 0;
        OCR4A = speed;
        OCR4B = 0;
    }
}

