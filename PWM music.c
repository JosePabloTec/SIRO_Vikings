// CONFIG1L
#pragma config PLLDIV = 1       // PLL Prescaler Selection bits (No prescale (4 MHz oscillator input drives PLL directly))
#pragma config CPUDIV = OSC1_PLL2// System Clock Postscaler Selection bits ([Primary Oscillator Src: /1][96 MHz PLL Src: /2])
#pragma config USBDIV = 1       // USB Clock Selection bit (used in Full-Speed USB mode only; UCFG:FSEN = 1) (USB clock source comes directly from the primary oscillator block with no postscale)

// CONFIG1H
#pragma config FOSC = XT_XT     // Oscillator Selection bits (XT oscillator)
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       // Oscillator Switchover mode disabled

// CONFIG2L
#pragma config PWRT = OFF       // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOR = ON         // Brown-out Reset Enable bits (Brown-out Reset enabled in hardware only (SBOREN is disabled))
#pragma config BORV = 3         // Brown-out Reset Voltage bits (Minimum setting 2.05V)
#pragma config VREGEN = OFF     // USB Voltage Regulator Enable bit (USB voltage regulator disabled)

// CONFIG2H
#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))
#pragma config WDTPS = 32768    // Watchdog Timer Postscale Select bits (1:32768)

// CONFIG3H
#pragma config CCP2MX = ON      // CCP2 MUX bit (CCP2 input/output is multiplexed with RC1)
#pragma config PBADEN = OFF     // PORTB A/D Enable bit (PORTB<4:0> pins are configured as digital input channels on Reset)
#pragma config LPT1OSC = OFF    // Low-Power Timer 1 Oscillator Enable bit (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)

// CONFIG4L
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config LVP = OFF        // Single-Supply ICSP Enable bit (Single-Supply ICSP disabled)
#pragma config ICPRT = OFF      // Dedicated In-Circuit Debug/Programming Port (ICPORT Enable bit (ICPORT disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))

// CONFIG5L
#pragma config CP0 = OFF
#pragma config CP1 = OFF
#pragma config CP2 = OFF
#pragma config CP3 = OFF

// CONFIG5H
#pragma config CPB = OFF
#pragma config CPD = OFF

// CONFIG6L
#pragma config WRT0 = OFF
#pragma config WRT1 = OFF
#pragma config WRT2 = OFF
#pragma config WRT3 = OFF

// CONFIG6H
#pragma config WRTC = OFF
#pragma config WRTB = OFF
#pragma config WRTD = OFF

// CONFIG7L
#pragma config EBTR0 = OFF
#pragma config EBTR1 = OFF
#pragma config EBTR2 = OFF
#pragma config EBTR3 = OFF

// CONFIG7H
#pragma config EBTRB = OFF

#include <xc.h>

#define _XTAL_FREQ 4000000

#define PWM_Frequency 8300 // PWM signal frequency
#define TMR2_Prescale 4    // Timer2 Prescaler selected for 4

unsigned int PDC10bit; // Global variable for duty cycle

static const unsigned int increible_duty[] = {
    50, 65, 85, 65,
    75, 85, 95, 85,
    100, 95, 85, 65,
    75, 65, 50, 90
};

static const unsigned int increible_ms[] = {
    150, 150, 300, 150,
    150, 150, 300, 300,
    150, 150, 300, 150,
    150, 150, 300, 450
};

#define INCREIBLE_STEPS (sizeof(increible_duty) / sizeof(increible_duty[0]))

static const unsigned int correct_duty[] = {
    45, 65, 85, 95, 100
};

static const unsigned int correct_ms[] = {
    60, 60, 80, 80, 140
};

#define CORRECT_STEPS (sizeof(correct_duty) / sizeof(correct_duty[0]))

static const unsigned int wrong_duty[] = {
    30, 0, 20
};

static const unsigned int wrong_ms[] = {
    180, 50, 180
};

#define WRONG_STEPS (sizeof(wrong_duty) / sizeof(wrong_duty[0]))

void smart_delay(int time)
{
    int i;
    for (i = 0; i < time; i++) {
        __delay_ms(1);
    }
}

void PWM_Period(void)
{
    float PWMPeriod = 0.0;
    float Tosc = 0.0;
    PWMPeriod = 1.0 / PWM_Frequency;
    Tosc = 1.0 / _XTAL_FREQ;
    PR2 = (PWMPeriod / (4 * Tosc * TMR2_Prescale)) - 1;
}

void PWM_Duty(unsigned int duty)
{
    unsigned int adj_duty;
    if (duty > 100) {
        duty = 100;
    }

    adj_duty = duty; // I don't invert the duty cycle

    PDC10bit =            // Generate the 10-bits for the PWM
    (((float)adj_duty / 100) * _XTAL_FREQ) /
    (PWM_Frequency * TMR2_Prescale);

    if (PDC10bit & 2) {
        DC1B1 = 1;
    }
    else {
        DC1B1 = 0;
    }

    if (PDC10bit & 1) {
        DC1B0 = 1;
    }
    else {
        DC1B0 = 0;
    }

    CCPR1L = PDC10bit >> 2; // Store the remaining 8 bits
}

void Init_PWM(void)
{
    TRISCbits.TRISC2 = 0; // P1A / CCP1 / RC2 as PWM output
    LATCbits.LATC2 = 0;

    P1M1 = 0; // Single PWM output
    P1M0 = 0; // Single PWM output. Only P1A (RC2) will output PWM.

    CCP1M3 = 1; // Configure PWM mode active-high
    CCP1M2 = 1;
    CCP1M1 = 0;
    CCP1M0 = 0;

    T2CKPS1 = 0; // Prescaler 1:4 for Timer 2
    T2CKPS0 = 1;

    TMR2ON = 1; // Turn Timer 2 on
}

void increible_music(void)
{
    unsigned int i;
    for (i = 0; i < INCREIBLE_STEPS; i++) {
        PWM_Duty(increible_duty[i]);
        smart_delay((int)increible_ms[i]);
        PWM_Duty(0);
        smart_delay(40);
    }
    PWM_Duty(0);
}

void correct_guess(void)
{
    unsigned int i;
    for (i = 0; i < CORRECT_STEPS; i++) {
        PWM_Duty(correct_duty[i]);
        smart_delay((int)correct_ms[i]);
        PWM_Duty(0);
        smart_delay(15);
    }
    PWM_Duty(0);
}

void wrong_guess(void)
{
    unsigned int i;
    for (i = 0; i < WRONG_STEPS; i++) {
        PWM_Duty(wrong_duty[i]);
        smart_delay((int)wrong_ms[i]);
    }
    PWM_Duty(0);
}

void main(void)
{
    PWM_Period();
    PWM_Duty(0);
    Init_PWM();

    while (1) {
        
    }
}