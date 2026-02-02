#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdlib.h>
#include "config.h"
#include "hardware.h"

#include "lcd.h"
#include "i2c.h"

uint8_t taskRecieved = 0;
uint8_t blockCountRecieved2 = 0;

int t_key = -2;
int t_lastKey = -1;

// ====================== Hardcoded Tasks for Project Demo ======================
void task1(void){
    
    xEndArr[0] = 4;
    yEndArr[0] = 4;
    xEndDropOffArr[0] = 4;
    yEndDropOffArr[0] = 2;
    blocks = 1;
    upTime = UPTIME_2SECONDS;
}

void task2(void){
    
    xEndArr[0] = 2;
    yEndArr[0] = 4;
    xEndDropOffArr[0] = 4;
    yEndDropOffArr[0] = 2;
    blocks = 1;
    upTime = UPTIME_2SECONDS;
}

void task3(void){
    
    xEndArr[0] = 5;
    xEndArr[1] = 2;
    xEndArr[2] = 5;

    yEndArr[0] = 5;
    yEndArr[1] = 4;
    yEndArr[2] = 1;

    xEndDropOffArr[0] = 1;
    xEndDropOffArr[1] = 4;
    xEndDropOffArr[2] = 1;

    yEndDropOffArr[0] = 2;
    yEndDropOffArr[1] = 2;
    yEndDropOffArr[2] = 5;

    blocks = 3;
    upTime = UPTIME_7SECONDS;
}

void task4(void){
    
    xEndArr[0] = 2;
    xEndArr[1] = 4;
    xEndArr[2] = 2;

    yEndArr[0] = 4;
    yEndArr[1] = 2;
    yEndArr[2] = 2;

    xEndDropOffArr[0] = 2;
    xEndDropOffArr[1] = 2;
    xEndDropOffArr[2] = 4;

    yEndDropOffArr[0] = 2;
    yEndDropOffArr[1] = 4;
    yEndDropOffArr[2] = 2;

    blocks = 3;
    upTime = UPTIME_2SECONDS;
}

void task5(void){
    
    xEndArr[0] = 5;
    xEndArr[1] = 2;
    xEndArr[2] = 4;
    xEndArr[3] = 3;

    yEndArr[0] = 5;
    yEndArr[1] = 4;
    yEndArr[2] = 4;
    yEndArr[3] = 5;

    xEndDropOffArr[0] = 3;
    xEndDropOffArr[1] = 4;
    xEndDropOffArr[2] = 5;
    xEndDropOffArr[3] = 5;

    yEndDropOffArr[0] = 1;
    yEndDropOffArr[1] = 2;
    yEndDropOffArr[2] = 3;
    yEndDropOffArr[3] = 1;

    blocks = 4;
    upTime = UPTIME_7SECONDS;
}

void processHardCode(int key){
    switch(key){
        case 0:
            task1();
            taskRecieved = 1;
            break;
        case 1:
            task2();
            taskRecieved = 1;
            break;
        case 2:
            task3();
            taskRecieved = 1;
            break;
        case 3:
            task4();
            taskRecieved = 1;
            break;
        case 4:
            task5();
            taskRecieved = 1;
            break;
    }
}

int hardCodedTasks(void){
    lcd_HardCoded_Blueprint();
    while (!taskRecieved) {

        t_key = keypad_Getkey();

        if (t_key != -1 && t_key != t_lastKey) {
            processHardCode(t_key);
            t_lastKey = t_key;
        }

        if (t_key == -1) {
            t_lastKey = -1;
        }
    }
    coordSwitchCount2 = 0;
    blockCountRecieved2 = 1;
    inputEndPosRetrieved = 1;
    coordinatesReceived = 1;
    return blocks;
}