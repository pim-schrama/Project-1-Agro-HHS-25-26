#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include "hardware.h"
#include "config.h"
#include "lcd.h"
#include "i2c.h"

int zAxisNoResistance = 2000;
int check = 0;

float zAxisOffsetVoltage = 2.5;

int adc_Read(int ch){
    ADMUX = (1 << REFS0) | (ch & 0x0F);
    ADCSRA |= (1 << ADSC);
    
    while (ADCSRA & (1 << ADSC)); 
    return ADC;
}

int adc_Average(uint8_t ch, int samples) {
    long sum = 0;
    for (int i = 0; i < samples; i++) {
        sum += adc_Read(ch);
        _delay_ms(2); // cancel noise
    } 
    return sum / samples;
} 

void calibrateZAxisOffset(int pin)
{
    int samples = 10;
    int adc_value = adc_Average(pin, samples);

    // Convert ADC to voltage
    zAxisOffsetVoltage = adc_value * (5.0 / 1023.0);
}

void adcResetValues(void){
    zAxisOffsetVoltage = 2.5;
    check = 0;
}

float ampereSensor(int pin, int samples){
    int x = 0;
    int y = 0;
    float currentZAxis = 0;

    static int highestResistanceZAxis = 0;

    int adc_value = adc_Average(pin, samples);
    float voltageZAxis = adc_value * (5.0 / 1023.0);

    y = check < 15 ? 1 : (check < 35 ? 2 : 3);
    
    switch(y){
        case 1:
            zAxisNoResistance = 2000;
            highestResistanceZAxis = 0;
            check++; 
            return 0;
            
        case 2:
            x = (((voltageZAxis - 2.5) / 0.185)*1000);
            highestResistanceZAxis = x > highestResistanceZAxis ? x : highestResistanceZAxis;
            zAxisNoResistance = highestResistanceZAxis + 150;
            check++;
            return 0;
        
        case 3:
            currentZAxis = (((voltageZAxis - zAxisOffsetVoltage) / 0.185)*1000);
            return currentZAxis; 
    } 
    if(highestResistanceZAxis > CURRENT_Z_AXIS_BREAKPOINT) {
        z_Axis_BreakPoint();
        adcResetValues();
    }
    return 0; 
}