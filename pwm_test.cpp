#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 20000000UL

// Global variable: number of Timer1 counts between compare events
volatile uint16_t counts;

// Initialize Timer1 and CCP2
void buzzer_init(void)
{
    TRISCbits.TRISC1 = 0;  // Configure RC1 / CCP2 as output
    LATCbits.LATC1 = 0;    // Initially LOW

    T1CON = 0xB0;          // Internal clock, 1:8 prescaler, Timer1 OFF

    TMR1H = 0;             // Reset Timer1 high byte
    TMR1L = 0;             // Reset Timer1 low byte

    CCP2CON = 0x00;        // Disable CCP2 initially

    PIR2bits.CCP2IF = 0;   // Clear CCP2 interrupt flag
    PIE2bits.CCP2IE = 1;   // Enable CCP2 interrupt

    INTCONbits.PEIE = 1;   // Enable peripheral interrupts
    INTCONbits.GIE = 1;    // Enable global interrupts

    T1CONbits.TMR1ON = 1;  // Start Timer1
}

// Play a frequency for a specified duration
void buzzer_play(uint16_t frequency, uint16_t duration_ms)
{
    uint32_t temp;

    if (frequency == 0 || frequency > 10000)
        return;

    temp = 625000UL / (2UL * frequency);
    counts = (uint16_t)temp;

    CCP2CON = 0x00;        // Disable CCP2 while configuring

    TMR1H = 0;             // Reset Timer1
    TMR1L = 0;

    CCPR2H = (uint8_t)(counts >> 8);    // Load high byte
    CCPR2L = (uint8_t)(counts & 0xFF);  // Load low byte

    PIR2bits.CCP2IF = 0;   // Clear previous interrupt flag

    CCP2CON = 0x02;        // Compare mode: toggle output on match

    while (duration_ms--)
    {
        __delay_ms(1);     // Keep buzzer active for requested duration
    }

    CCP2CON = 0x00;        // Disable CCP2
    LATCbits.LATC1 = 0;   // Force output LOW
}

// Interrupt service routine
void __interrupt() ISR(void)
{
    if (PIR2bits.CCP2IF)
    {
        CCPR2 += counts;   // Schedule the next compare event

        PIR2bits.CCP2IF = 0; // Clear interrupt flag
    }
}

void main(void)
{
    buzzer_init();

    while (1)
    {
        buzzer_play(440, 500);   // 440 Hz for 500 ms
        __delay_ms(500);

        buzzer_play(659, 300);   // 659 Hz for 300 ms
        __delay_ms(500);

        buzzer_play(1047, 700);  // 1047 Hz for 700 ms
        __delay_ms(1000);
    }
}