#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdlib.h>
#include "config.h"
#include "hardware.h"

#include "lcd.h"
#include "i2c.h"

void lcd_Boot_Blueprint(int x){

    if(x == 1){
        lcd_clear();
        lcd_gotoxy(0, 0);
        lcd_print("=Booting Up=========");
        lcd_gotoxy(0, 2);
        lcd_print("Please wait...     ");
    }else if(x == 2){
        lcd_clear();
        lcd_gotoxy(0, 0);
        lcd_print("=Start==============");
        lcd_gotoxy(0, 1);
        lcd_print("Press Start-Button: ");
        lcd_gotoxy(0, 2);
        lcd_print("-To Start Homeing-");
        lcd_gotoxy(0, 3);
        lcd_print("and input task");
    }
}

void lcd_homeing(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_print("=Homing in Prog=====");
    lcd_gotoxy(0, 1);
    lcd_print("Please wait...      ");
    lcd_gotoxy(0, 3);
    lcd_print("Target: (1,1)       ");
}

void lcd_blocks(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_print("=Configuring Blocks=");
    lcd_gotoxy(0, 2);
    lcd_print("Blocks: 00");
}

void lcd_coords(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_print("=Configuring Coords=");
    lcd_gotoxy(0, 1);
    lcd_print("Pick");
    lcd_gotoxy(5, 1);
    lcd_print("   Block: 00/00");
    if(blocks < 10){
        lcd_gotoxy(18, 1);
        lcd_print("0");
        lcd_gotoxy(19, 1);

    }else{
        lcd_gotoxy(18, 1);
    }
    itoa(blocks, buf, 10);
    lcd_print(buf);

    // X/Y coords: (0,0)
    
    lcd_gotoxy(0, 2);
    lcd_print("X/Y coords: (0,0)");
}

void lcd_xy(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_print("=X-Y Movement=======");
    lcd_gotoxy(0, 1);
    lcd_print("Pick");
    lcd_gotoxy(5, 1);
    lcd_print("    Block: 00/00");
    if(blocks < 10){
        lcd_gotoxy(18, 1);
        lcd_print("0");
        lcd_gotoxy(19, 1);

    }else{
        lcd_gotoxy(18, 1);
    }
    itoa(blocks, buf, 10);
    lcd_print(buf);

    // Target and Current coords to be updated during movement

    lcd_gotoxy(0, 2);
    lcd_print("Target: (0,0)       ");
    lcd_gotoxy(0, 3);
    lcd_print("Current: (0,0)      ");

    lcd_gotoxy(9,2); itoa(xEnd, buf,10); lcd_print(buf);
    lcd_gotoxy(11,2); itoa(yEnd, buf,10); lcd_print(buf);
    lcd_Blueprint_Blocks(2, coordSwitchCount3);

}

void lcd_z(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_print("=Z Movement=========");
    lcd_gotoxy(0, 1);
    lcd_print("Pick");
    lcd_gotoxy(5, 1);
    lcd_print("    Block: 00/00");
    if(blocks < 10){
        lcd_gotoxy(18, 1);
        lcd_print("0");
        lcd_gotoxy(19, 1);

    }else{
        lcd_gotoxy(18, 1);
    }
    itoa(blocks, buf, 10);
    lcd_print(buf);

    // Z-Axis and Magnet status to be updated during movement================

    lcd_gotoxy(0, 2);
    lcd_print("Z-Axis: Moving Up   ");
    lcd_gotoxy(0, 3);
    lcd_print("Magnet: OFF");
    
}

void lcd_pick_drop(int backAndForth){
    if(backAndForth == 1){
        lcd_gotoxy(0, 1);
        lcd_print("Pick");
    }else if(backAndForth == 2){
        lcd_gotoxy(0, 1);
        lcd_print("Drop");
    }
}

void lcd_Blueprint_Blocks(int x , int lcd_blocks){
    switch(x){

        case 1:
            if (lcd_blocks < 10) {
                lcd_gotoxy(8, 2);
                lcd_print("0");
                lcd_gotoxy(9, 2);
            } else {
                lcd_gotoxy(8, 2);
            }
            itoa(lcd_blocks, buf, 10);
            lcd_print(buf);
            break;
        case 2:
            if (lcd_blocks < 10) {
                lcd_gotoxy(15, 2);
                lcd_print("0");
                lcd_gotoxy(16, 2);
            } else {
                lcd_gotoxy(15, 2);
            }
            itoa(lcd_blocks, buf, 10);
            lcd_print(buf);
            break;
        }
}

void lcd_Get_Coords_Blueprint(int num, char c, int col){
    if( c == 'P'){
        lcd_gotoxy(0, 1);
        lcd_print("Pick");
        if(coordCount < 10){
            lcd_gotoxy(15, 1);
            lcd_print("0");
            lcd_gotoxy(16, 1);

        }else{
            lcd_gotoxy(15, 1);
        }
        itoa(coordCount, buf, 10);
        lcd_print(buf);

        // X col = 13 | Y col = 15
        lcd_gotoxy(col, 2);
        itoa(num, buf, 10);
        lcd_print(buf);
    }else if(c == 'D'){
        lcd_gotoxy(0, 1);
        lcd_print("Drop");

        // X col = 13 | Y col = 15
        lcd_gotoxy(col, 2);
        itoa(num, buf, 10);
        lcd_print(buf);
    }

}

void lcd_endprogram(void){
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_print("=End Program========");
    lcd_gotoxy(0, 1);
    lcd_print("Ready machine for-");
    lcd_gotoxy(0, 2);
    lcd_print("next task");

}

void lcd_Emergency_Reprint(void){
    switch(lcdState){
        case(l_IDLE): break;
        case(l_BOOT): lcd_Boot_Blueprint(1); break;
        case(l_START): lcd_Boot_Blueprint(2); break;
        case(l_HOME): lcd_homeing(); break;
        case(l_BLOCK): lcd_blocks(); break;
        case(l_COORD): lcd_coords(); break;
        case(l_XY_AXIS): lcd_xy(); break;
        case(l_Z_AXIS): lcd_z(); break;
    }
}

void lcd_HardCoded_Blueprint(void){
    lcd_clear();

    lcd_gotoxy(0, 0);
    lcd_print("=HardCoded Tasks====");
    lcd_gotoxy(0, 2);
    lcd_print("Select Task: 1 - 5  ");

}