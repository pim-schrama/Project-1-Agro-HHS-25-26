#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include "hardware.h"
#include "config.h"

#include "lcd.h"
#include "i2c.h"


// ===== Numpad variables ========
int lastKey = -1, key = -2;

// ===== State variables ========
uint8_t blockCountRecieved = 0;

// ===== Z axis control variable ========
uint8_t backAndForth = 1;

uint8_t hardCoded = 0;

// ===== Coordinate switch counters ========
int coordSwitchCount = 0;
int coordSwitchCount2 = 0;
int coordSwitchCount3 = 0;

int coordCount = 0, coordCountPickDrop = 0;

enum InputState {
    IDLE,
    PICKUP_X,
    PICKUP_Y,
    DROPOFF_X,
    DROPOFF_Y,
};

enum InputState inputState = IDLE;

enum InputStateBlock {
    BLOCKIDLE,
    BLOCKINPUT,
    BLOCKINPUT2,
};

enum InputStateBlock inputStateBlock = BLOCKIDLE;

 enum KeyPressed {
    //D = 15,
    HASH = 11,
    ZERO = 10,
    STAR = 9,
    //C = 11,
    NINE = 8,
    EIGHT = 7,
    SEVEN = 6,
    //B = 7,
    SIX = 5,
    FIVE = 4,
    FOUR = 3,
    //A = 3,
    THREE = 2,
    TWO = 1,
    ONE = 0,

};

void coord_Switch(void){
    static uint8_t pickupTurn = 1;  // 1 = pickup, 0 = drop-off
    coordSwitchCount++;

    if (coordSwitchCount2 >= blocks) {
        end_Program();
        return;
    }


    switch(/*coordSwitchCount % 2*/ pickupTurn){

        case 1:
            coordSwitchCount3++;
            lcd_Blueprint_Blocks(2, coordSwitchCount3);
            xEnd = xEndArr[coordSwitchCount2];
            yEnd = yEndArr[coordSwitchCount2];
            backAndForth = 1;
        break;

        case 0:
            xEnd = xEndDropOffArr[coordSwitchCount2];
            yEnd = yEndDropOffArr[coordSwitchCount2];
            backAndForth = 2;
            //coordSwitchCount2++;
        break;
    }

    pickupTurn = !pickupTurn;

    if(coordSwitchCount % 2 == 0){
        coordSwitchCount2++;
    }

    xEndCounts = (xEnd == 1) ? POS1X :
                 (xEnd == 2) ? POS2X :
                 (xEnd == 3) ? POS3X :
                 (xEnd == 4) ? POS4X :
                 (xEnd == 5) ? POS5X :
                               X_HOME_OFFSET ;
                               
    yEndCounts = (yEnd == 1) ? POS1Y :
                 (yEnd == 2) ? POS2Y :
                 (yEnd == 3) ? POS3Y :
                 (yEnd == 4) ? POS4Y :
                 (yEnd == 5) ? POS5Y :
                               Y_HOME_OFFSET;

    lcd_gotoxy(7, 1);
    itoa(xEnd, buf, 10);
    lcd_print(buf);

    lcd_gotoxy(9, 1);
    itoa(yEnd, buf, 10);
    lcd_print(buf);
}

int key_To_Number(int key) {
    switch (key) {
        case ONE:   return 1;
        case TWO:   return 2;
        case THREE: return 3;
        case FOUR:  return 4;
        case FIVE:  return 5;
        case SIX:   return 6;
        case SEVEN: return 7;
        case EIGHT: return 8;
        case NINE:  return 9;
        case ZERO:  return 0;
        case HASH:  return 10;
        case STAR:  return 11;
        default:    return -1;
    }
}

void waitForKeyRelease(void) {
    while (keypad_Getkey() != -1) {
        _delay_ms(5);
    }
}

// Scan keypad, return key index 0–11, or -1 if none
int keypad_Getkey(void) {
    for (uint8_t row = 0; row < 4; row++) {
        
        ROW_PORT |= 0x0F;
        ROW_PORT &= ~(1 << row);

        _delay_us(5); // settle time

        // Read columns
        uint8_t cols = ~COL_PIN & 0x07;
        if (cols) {
            for (uint8_t col = 0; col < 3; col++) {
                if (cols & (1 << col)) {
                    return row * 3 + col; // key index 0–11
                }
            }
        }
    }
    return -1; // no key pressed
}

int processKey(int key) {

//    ================= Block Count Input =================
    if (!blockCountRecieved) {

        static int num2 = 0;
        int newBlocks = 0;

        switch (inputStateBlock) {

            case BLOCKIDLE:
                break;

            case BLOCKINPUT: {
                int num = key_To_Number(key);
                if (num >= 0 && num < 10) {
                    num2 = num;
                    lcd_Blueprint_Blocks(1, num2);

                    waitForKeyRelease();
                    
                    inputStateBlock = BLOCKINPUT2;
                }
                break;
            }

            case BLOCKINPUT2: {
                int num = key_To_Number(key);

                if (num >= 0 && num < 10) {
                    newBlocks = num2 * 10 + num;
                }
                else if (key == HASH) {
                    newBlocks = num2;
                }

                waitForKeyRelease();

                if (newBlocks > 0 && newBlocks <= 5) {
                    blocks = newBlocks;
                    lcd_Blueprint_Blocks(1, blocks);

                    blockCountRecieved = 1;
                    inputStateBlock = BLOCKIDLE;
                    return blocks;
                }
                break;
            }
        }
        return 0;
    }

//    ================= Coord Input =================

    switch (inputState) {

        case IDLE:
            break;

        case PICKUP_X: {
            int num = key_To_Number(key);
            if (num > 0 && num <= 5 && coordCount < MAX_BLOCKS) {
                xEndArr[coordCount] = num;
                lcd_Get_Coords_Blueprint(num, 'P', 13);

                waitForKeyRelease();
                
                inputState = PICKUP_Y;
            }
            break;
        }

        case PICKUP_Y: {
            int num = key_To_Number(key);
            if (num > 0 && num <= 5) {
                yEndArr[coordCount] = num;
                lcd_Get_Coords_Blueprint(num, 'P', 15);

                waitForKeyRelease();

                inputState = DROPOFF_X;
                lcd_gotoxy(0, 2);
                lcd_print("X/Y coords: (0,0)");
            }
            break;
        }

        case DROPOFF_X: {
            int num = key_To_Number(key);
            if (num > 0 && num <= 5) {
                xEndDropOffArr[coordCount] = num;
                lcd_Get_Coords_Blueprint(num, 'D', 13);
                
                waitForKeyRelease();

                inputState = DROPOFF_Y;
            }
            break;
        }

        case DROPOFF_Y: {
            int num = key_To_Number(key);
            if (num > 0 && num <= 5) {
                yEndDropOffArr[coordCount] = num;
                lcd_Get_Coords_Blueprint(num, 'D', 15);
                
                waitForKeyRelease();

                coordCount++;
                coordCountPickDrop++;

                if (coordCountPickDrop < blocks) {
                    inputState = PICKUP_X;   // Next block
                    lcd_gotoxy(0, 2);
                    lcd_print("X/Y coords: (0,0)");
                } else {
                    inputState = IDLE;
                    }
            }
            break;
        }

    }

    return 0;
}

int block_Count(void) {

    lcd_blocks();
    lcdState = l_BLOCK;

    int blocks = 0;
    key = -1;
    lastKey = -1;

    inputStateBlock = BLOCKINPUT;

    while (key != HASH) {

        key = keypad_Getkey();

        if (key != -1 && key != lastKey) {
            int b = processKey(key);
            if (b > 0) {
                blocks = b;   // capture result
            }
            lastKey = key;
        }

        if(key == STAR){
            uint16_t timeout = 200;   // ms
            uint8_t nextKey = -1;

            while (timeout--) {
                _delay_ms(1);
                nextKey = keypad_Getkey();
                if (nextKey == HASH) {
                    blocks = hardCodedTasks();
                    coord_Switch();
                    hardCoded = 1;
                    break;
                }
            }
            if(!hardCoded){
                lcd_blocks();
                blocks = 0;
                key = -1;
                lastKey = -1;
                inputStateBlock = BLOCKINPUT;
            }  
        }

        if (key == -1) {
            lastKey = -1;
        }

        if(blockCountRecieved2){
            break;
        }
    }

    if (blocks > MAX_BLOCKS)
        blocks = MAX_BLOCKS;
    //blocksSave = blocks;
    return blocks;
}

void pickup_Dropoff_Pos(void) {

    //inputEndPosRetrieved = 0;   
    coordCount = 0;
    coordCountPickDrop = 0;

    lcd_coords();
    lcdState = l_COORD;

    inputState = PICKUP_X;

    while (!inputEndPosRetrieved) {
        
        key = keypad_Getkey();

        if (key != -1 && key != lastKey) {
            processKey(key);
            lastKey = key;
        }

        if (key == -1) {
            lastKey = -1;
        }

        if(key == STAR){
            inputEndPosRetrieved = 0;   
            coordCount = 0;
            coordCountPickDrop = 0;
            inputState = PICKUP_X;
            lcd_coords();
        }

        if (coordCountPickDrop == blocks) {
            inputEndPosRetrieved = 1;
            coordinatesReceived = 1;
            
            coord_Switch();  // initialize xEndCounts/yEndCounts
            
        }
    }
}

