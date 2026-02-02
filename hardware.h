#ifndef HARDWARE_H
#define HARDWARE_H

#include <avr/io.h>

// ======== PWM pins ========
#define PWM_X_OCA_PIN            (1 << PH3)    //OC4A
#define PWM_X_OCB_PIN            (1 << PH4)    //OC4B

#define PWM_Y_OCA_PIN         (1 << PL3)    //OC5A
#define PWM_Y_OCB_PIN         (1 << PL4)    //OC5B

#define PWM_X_OCAB_DDR           DDRH
#define PWM_Y_OCAB_DDR           DDRL

#define PWM_X_OCAB_PORT          PORTH
#define PWM_Y_OCAB_PORT          PORTL

// ======== Encoder Interupt pins ========
#define ENCODER_INTERUPT_X_INT2_PIN            (1 << PD2)    //INT2
#define ENCODER_INTERUPT_X_INT3_PIN            (1 << PD3)    //INT3

#define ENCODER_INTERUPT_Y_INT4_PIN            (1 << PD4)    //INT4
#define ENCODER_INTERUPT_Y_INT5_PIN            (1 << PD5)    //INT5

#define ENCODER_INTERUPT_DDR                   DDRD

#define ENCODER_INTERUPT_PORT                  PORTD

// ======== Button pins ==========
#define START_BUTTON_PIN        (1 << PJ1)
#define EMERGENCY_BUTTON_PIN    (1 << PJ0)

#define START_BUTTON_DDR              DDRJ
#define EMERGENCY_BUTTON_DDR          DDRJ

#define START_BUTTON_PORT             PORTJ
#define EMERGENCY_BUTTON_PORT         PORTJ

#define START_BUTTON_PIN_REG         PINJ
#define EMERGENCY_BUTTON_PIN_REG     PINJ

// ==================== ADC pins ====================
#define AMP_SENSOR_PIN         (1 << PF1) // ADC1
#define ADC_DDR                DDRF
#define ADC_PORT               PORTF
#define ADC_PIN_REG            PINF

// ======== Switch pins ========== -NOT USED IN THIS VERSION-
#define MANUAL_SWITCH_PIN      (1 << PF3)

#define MANUAL_SWITCH_DDR          DDRF

#define MANUAL_SWITCH_PORT         PORTF

#define MANUAL_SWITCH_PIN_REG      PINF

// ==================== Reset pin ====================
#define RESET_PIN              (1 << PF0)
#define RESET_DDR              DDRF
#define RESET_PORT             PORTF

// ======== Magnet pin ==========
#define MAGNET_PIN             (1 << PF2)

#define MAGNET_DDR             DDRF

#define MAGNET_PORT            PORTF
// ======== H-bridge Z pins ==========
#define HBRIDGE_RIGHT_Z_PIN    (1 << PL7)
#define HBRIDGE_LEFT_Z_PIN     (1 << PL6)

#define HBRIDGE_Z_DDR          DDRL

#define HBRIDGE_Z_PORT         PORTL

// ======== Numpad pins ==========
#define ROW_DDR     DDRB
#define ROW_PORT    PORTB
#define ROW_PIN     PINB

#define COL_DDR     DDRL
#define COL_PORT    PORTL
#define COL_PIN     PINL

// ======== LCD pins ==========
#define LCD_VCC_PIN (1 << PE0)

#define LCD_VCC_DDR  DDRE
#define LCD_VCC_PORT PORTE

#define LCD_DDR     DDRD
#define LCD_PORT    PORTD

// ======== Encoder home pins ==========
#define HOME_X_PIN   (1 << PH0)  // X home switch
#define HOME_Y_PIN   (1 << PH1)  // Y home switch
#define HOME_PORT    PORTH
#define HOME_DDR     DDRH
#define PIN_HOME     PINH


#endif