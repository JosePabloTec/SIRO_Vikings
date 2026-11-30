// Conf bits
// CONFIG1L

//
#pragma config PLLDIV = 1       // PLL Prescaler Selection bits (No prescale (4 MHz oscillator input drives PLL directly))
#pragma config CPUDIV = OSC1_PLL2// System Clock Postscaler Selection bits ([Primary Oscillator Src: /1][96 MHz PLL Src: /2])
#pragma config USBDIV = 1       // USB Clock Selection bit (used in Full-Speed USB mode only; UCFG:FSEN = 1) (USB clock source comes directly from the primary oscillator block with no postscale)
// CONFIG1H
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator (HS))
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
#pragma config PBADEN = OFF     // PORTB A/D Enable bit (PORTB<4:0> pins are configured as analog input channels on Reset)
#pragma config LPT1OSC = OFF    // Low-Power Timer 1 Oscillator Enable bit (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)
// CONFIG4L
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config LVP = OFF         // Single-Supply ICSP Enable bit (Single-Supply ICSP enabled)
#pragma config ICPRT = OFF      // Dedicated In-Circuit Debug/Programming Port (ICPORT) Enable bit (ICPORT disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))
// CONFIG5L
#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000800-001FFFh) is not code-protected)
#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) is not code-protected)
#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) is not code-protected)
#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) is not code-protected)
// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) is not code-protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM is not code-protected)
// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000800-001FFFh) is not write-protected)
#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) is not write-protected)
#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) is not write-protected)
#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) is not write-protected)
// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) are not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot block (000000-0007FFh) is not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM is not code-protected)
// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000800-001FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) is not protected from table reads executed in other blocks)
// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot block (000000-0007FFh) is not protected from table reads executed in other blocks)

// #pragma config statements should precede project file includes.


// libraries

#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> // for shift registers

// Commands for LCD display (taken from Act0 by Dr. Alejandro Arag?n)
#define ClrScreen 0x01 // LCD clear display screen //
#define ReturnHome 0x02 // LCD return home
#define DecCursor 0x04 // LCD decrement cursor (shift cursor to left)
#define IncCursor 0x06 // LCD increment cursor (shift cursor to right)
#define ShiftRight 0x05 // Shift display right
#define ShiftLeft 0x07 // Shift display left
#define DispOFFCurOFF 0x08 // Display OFF, cursor OFF
#define DispOFFCurON 0x0A // Display OFF, cursor ON
#define DispONCurOFF 0x0C // Display ON, cursor OFF
#define DispONCurBk 0x0E // Display ON cursor Blinking
#define DispOFFCurBk 0x0F // Display OFF cursor Blinking
#define ShiftCurLeft 0x10 // Shift cursor position to left
#define ShiftCurRight 0x14 // Shift cursor position to right
#define ShiftDispLeft 0x18 // Shift entire display to the left
#define ShiftDispRight 0x1C // Shift entire display to the right
#define FirstLine 0x80 // Cursor beginning of first line  //
#define SecondLine 0xC0 // Cursor beginning of second line //
#define TwoLines57Mat 0x38 // Two lines, 5x7 matrix
#define Delay_LCD 1 // Delay for LCD ENABLE pin
#define Delay_Shift 1 // Delay for char shifts in LCD - instant
#define Delay_Auto 1 // Delay for automatic display - instant
#define Delay_LED 200 // Delay for blinking LED
#define LCD_Port PORTD // LCD display connected to PORTA
#define LCD_Tris TRISD // LCD display I/O pin selection
#define RS RE0  //LCD
#define RW RE1
#define EN RE2
#define In RA0
#define POT1 RA1
#define POT2 RA2
#define POT3 RA3
#define POT4 RA5

// Variables holding the 5 ADC readings (0..1023)
uint16_t adc_in   = 0; // AN0 (RA0)

uint16_t prev_adc_in = 0; 

uint16_t adc_pot1 = 0; // AN1 (RA1)
uint16_t adc_pot2 = 0; // AN2 (RA2)
uint16_t adc_pot3 = 0; // AN3 (RA3)
uint16_t adc_pot4 = 0; // AN4 (RA5)

uint16_t prev_adc_pot1 = 0; 
uint16_t prev_adc_pot2 = 0; 
uint16_t prev_adc_pot3 = 0; 
uint16_t prev_adc_pot4 = 0;

// state machine states

char STATE_IDLE = 0b00;
char STATE_DETECTION = 0b01;
char STATE_VALIDATION = 0b10;
char STATE_LOCK = 0b11;

// crystal frquency
#define _XTAL_FREQ 20000000

#define SR1A RB4
#define SR1CLK RB5

#define SR2A RB6
#define SR2CLK RB7

#define SR3A RB1
#define SR3CLK RB2

// state machine states
char state; // idle, led_detection, led_validation, led_lock
int led_pressed = 0;
uint8_t abcd; 

void Init_Ports(void)
{
    // Shift Register 1 74164 
    TRISBbits.TRISB4 = 0; // A
    TRISBbits.TRISB5 = 0; // CLK
    PORTBbits.RB4 = 0;
    PORTBbits.RB5 = 0;
    
    // Shift Register 2 74164 
    TRISBbits.TRISB6 = 0; // A
    TRISBbits.TRISB7 = 0; // CLK
    PORTBbits.RB6 = 0;
    PORTBbits.RB7 = 0;
    
    // Shift Register 3 74164 
    TRISBbits.TRISB1 = 0; // A
    TRISBbits.TRISB2 = 0; // CLK
    PORTBbits.RB1 = 0;
    PORTBbits.RB2 = 0;
    
    TRISAbits.TRISA0 = 1; // First analog input
    TRISAbits.TRISA1 = 1; // First analog input
    TRISAbits.TRISA2 = 1; // First analog input
    TRISAbits.TRISA3 = 1; // First analog input
    TRISAbits.TRISA5 = 1; // First analog input
   
    TRISEbits.TRISE0 = 0; // RS declared as output for LCD display
    TRISEbits.TRISE1 = 0; // RW declared as output for LCD display
    TRISEbits.TRISE2 = 0; // EN declared as output for LCD display
    LCD_Tris = 0; // All LCD pins declared as output    
    LCD_Port = 0; // Initialize display PORT buffer to 0
}

// The next function writes a command to the LCD display, written by te teacher
void Lcd_CmdWrite(unsigned char c){
    LCD_Port = c; // Place char ASCII in LCD data bus
    RS = 0; // To send commands to LCD: RS = 0 
    RW = 0; // This one always to GND // 0 is for writing data
    EN = 1; // Send data to LCD now
    __delay_ms(Delay_LCD); // Wait for line to stabilise
    EN = 0; // Ready, all sent
}

// The next function writes data to the LCD display, written by te teacher
void Lcd_DataWrite(unsigned char d){
    LCD_Port = d; // Place char ASCII in LCD data bus
    RS = 1; // To send data to LCD: RS = 1
    RW = 0; // This one always to GND
    EN = 1; // Send data to LCD now
    __delay_ms(Delay_LCD); // Wait for line to syabilise
    EN = 0; // Ready, all sent
}

// The next function uses the previous function to write a full text string to the LCD, written by the teacher
void Message_LCD(unsigned char *s){
    while(*s){   
    Lcd_DataWrite(*s++);
    }
}

// The next function gest the LCD set up, written by the teacher
void Init_LCD(){
    Lcd_CmdWrite(TwoLines57Mat); //Configure the LCD for two lines
    Lcd_CmdWrite(DispONCurOFF);  // Turn the display ON and turn the cursor OFF.
    Lcd_CmdWrite(ClrScreen);
    Lcd_CmdWrite(FirstLine);
}

void Init_ADC_Module(){
    ADCON1 = 0x0A;        // AN0 to AN4 analog, AN5 to AN12 digital
    ADFM = 1; // A/D result right justified
    
    
    PCFG3 = 1; // AN0 to AN4 analog
    PCFG2 = 0;
    PCFG1 = 1;
    PCFG0 = 0;
              // A0 channel is selected
    CHS3 = 0;
    CHS2 = 0;
    CHS1 = 0;
    CHS0 = 0;  // start with channel A0

    VCFG1 = 0; // VREF+ 5V
    VCFG0 = 0; // VREF- 0V

    ADCS2 = 0; // configure the ADC clock
    ADCS1 = 1;
    ADCS0 = 0;

    ADON = 1; // turn on the ADC convertor
}
void turn_on_leds_s1(uint8_t leds)
{
    for (int8_t i = 7; i >= 0; i--) // we loop though each bit
    {
        uint8_t bit = (leds >> i) & 1U; // & 1U compares the last bit with 1, so we get True or False
        if (bit)
        {
            SR1A = 1; // data
        }
        else
        {
            SR1A = 0; // data
        }
        SR1CLK = 1;   // clock signal to do the shift
        __delay_us(1);
        SR1CLK = 0;   // clock signal to do the shift
        __delay_us(1);
    }
}
void turn_on_leds_s2(uint8_t leds)
{
    for (int8_t i = 7; i >= 0; i--) // we loop though each bit
    {
        uint8_t bit = (leds >> i) & 1U; // & 1U compares the last bit with 1, so we get True or False
        if (bit)
        {
            SR2A = 1; // data
        }
        else
        {
            SR2A = 0; // data
        }
        SR2CLK = 1;   // clock signal to do the shift
        __delay_us(1);
        SR2CLK = 0;   // clock signal to do the shift
        __delay_us(1);
    }
}


void turn_on_leds_s3(uint8_t leds)
{
    for (int8_t i = 7; i >= 0; i--) // we loop though each bit
    {
        uint8_t bit = (leds >> i) & 1U; // & 1U compares the last bit with 1, so we get True or False
        if (bit)
        {
            SR3A = 1; // data
        }
        else
        {
            SR3A = 0; // data
        }
        SR3CLK = 1;   // clock signal to do the shift
        __delay_us(1);
        SR3CLK = 0;   // clock signal to do the shift
        __delay_us(1);
    }
}

void turn_on_leds_combined(uint16_t leds){
    turn_on_leds_s2((uint8_t)(leds >> 8));   // extracts the first byte
    turn_on_leds_s1((uint8_t)(leds & 0xFF)); // extracts the last byte
}
void read_in(void)
{
    ADCON0bits.CHS = 0; // select channel AN0 (RA0)
    __delay_us(10);
    GO_DONE = 1;
    while (GO_DONE)
    {
    }
    adc_in = (uint16_t)(ADRESH * 256.0 + ADRESL); // update the global variable

    ADCON0bits.CHS = 1; // select channel AN1 (RA1)
    __delay_us(10);
    GO_DONE = 1;
    while (GO_DONE)
    {
    }
    adc_pot1 = (uint16_t)(ADRESH * 256.0 + ADRESL); // update the global variable

    ADCON0bits.CHS = 2; // select channel AN2 (RA2)
    __delay_us(10);
    GO_DONE = 1;
    while (GO_DONE)
    {
    }
    adc_pot2 = (uint16_t)(ADRESH * 256.0 + ADRESL); // update the global variable

    ADCON0bits.CHS = 3; // select channel AN3 (RA3)
    __delay_us(10);
    GO_DONE = 1;
    while (GO_DONE)
    {
    }
    adc_pot3 = (uint16_t)(ADRESH * 256.0 + ADRESL); // update the global variable

    ADCON0bits.CHS = 4; // select channel AN4 (RA5)
    __delay_us(10);
    GO_DONE = 1;
    while (GO_DONE)
    {
    }
    adc_pot4 = (uint16_t)(ADRESH * 256.0 + ADRESL); // update the global variable
}
uint16_t LEDS;
void update_LEDs(void) {
    if (adc_in <= 30U) {
        LEDS = 1U; // 0b0000000000000001, led 1
    }
    if (adc_in >= 71U && adc_in <= 111U) {
        LEDS = 2U; // 0b0000000000000010, led 2
    }
    if (adc_in >= 160U && adc_in <= 200U) {
        LEDS = 4U; // 0b0000000000000100, led 3
    }
    if (adc_in >= 233U && adc_in <= 273U) {
        LEDS = 8U; // 0b0000000000001000, led 4
    }
    if (adc_in >= 303U && adc_in <= 343U) {
        LEDS = 16U; // 0b0000000000010000, led 5
    }
    if (adc_in >= 346U && adc_in <= 386U) {
        LEDS = 32U; // 0b0000000000100000, led 6
    }
    if (adc_in >= 401U && adc_in <= 441U) {
        LEDS = 256U; // 0b0000000100000000, led 7 (2-bit gap after led 6)
    }
    if (adc_in >= 447U && adc_in <= 467U) {
        LEDS = 512U; // 0b0000001000000000, led 8
    }
    if (adc_in >= 534U && adc_in <= 574U) {
        LEDS = 1024U; // 0b0000010000000000, led 9
    }
    if (adc_in >= 636U && adc_in <= 676U) {
        LEDS = 2048U; // 0b0000100000000000, led 10
    }
    if (adc_in >= 724U && adc_in <= 764U) {
        LEDS = 4096U; // 0b0001000000000000, led 11
    }
    if (adc_in >= 823U && adc_in <= 863U) {
        LEDS = 8192U; // 0b0010000000000000, led 12
    }
    
    if (adc_in > 1010) {
        LEDS = 0U; // All shutdown
    }
}

uint16_t get_led_number_for_adc(uint16_t val) {
    if (val <= 30U) return 1U; // led 1
    if (val >= 71U && val <= 111U) return 2U; // led 2
    if (val >= 160U && val <= 200U) return 4U; // led 3
    if (val >= 233U && val <= 273U) return 8U; // led 4
    if (val >= 303U && val <= 343U) return 16U; // led 5
    if (val >= 346U && val <= 386U) return 32U; // led 6
    if (val >= 401U && val <= 441U) return 256U; // led 7
    if (val >= 447U && val <= 467U) return 512U; // led 8
    if (val >= 534U && val <= 574U) return 1024U; // led 9
    if (val >= 636U && val <= 676U) return 2048U; // led 10
    if (val >= 724U && val <= 764U) return 4096U; // led 11
    if (val >= 823U && val <= 863U) return 8192U; // led 12
    return 0U; // led 0 (none))
}

void state_machine(void) {
    static uint16_t candidate_number = 0U;

    if (state == STATE_IDLE) {
        if (adc_in < 1000U) {
            state = STATE_DETECTION; // change to state detection if the voltage drops down a threshold
        } else {
            LEDS = LEDS & 0b1100000011000000U; // keep bits 15,14,7 and 6 (pots)
            led_pressed = 0;
            return;
        }
    } 
    
    else if (state == STATE_DETECTION) {
        __delay_ms(1); // Wait till the capacitor's voltage settles
        read_in();

        if (adc_in >= 1000U) {  // confirm a button was pressed
            candidate_number = 0U;
            state = STATE_IDLE;
            return;
        } else {
            candidate_number = get_led_number_for_adc(adc_in); // read a candidate number
            if (candidate_number != 0U) { // confirm it's not 5V
                state = STATE_VALIDATION;
            } else {
                state = STATE_IDLE;
                return;
            }
        }
    } 
    
    else if (state == STATE_VALIDATION) {
        uint8_t valid = 1;
        for (int i = 0; i < 5; i++) {  // validate 5 times, with a gap of 5 ms
            __delay_ms(5);
            read_in();
            if (get_led_number_for_adc(adc_in) != candidate_number) {
                valid = 0;
                state = STATE_DETECTION;
                break;
            }
        }

        if (valid) {
            LEDS = (LEDS & 0b1100000011000000U) | candidate_number; // keep bits 15,14,7 and 6 (pots) + candidate number
            led_pressed = 1;
            state = STATE_LOCK;
        }
    } 
    
    else if (state == STATE_LOCK) {
        LEDS = (LEDS & 0b1100000011000000U) | candidate_number; // keep bits 15,14,7 and 6 (pots) + candidate number
        led_pressed = 1;
        if (adc_in >= 1000U) {
            candidate_number = 0U;
            led_pressed = 0;
            LEDS = LEDS & 0b1100000011000000U;
            state = STATE_IDLE;
            return;
        }
    } 
    
    else {
        candidate_number = 0U;
        led_pressed = 0;
        LEDS = LEDS & 0b1100000011000000U; // keep bits 15,14,7 and 6 (pots)
        state = STATE_IDLE;
        return;
    }
}

void check_pots(void) {
    uint8_t a = 0U;
    uint8_t b = 0U;
    uint8_t c = 0U;
    uint8_t d = 0U;

    abcd = 0U;

    if (abs((int)prev_adc_pot4 - (int)adc_pot4) > 30) {
        a = 1U;
    }

    if (abs((int)prev_adc_pot3 - (int)adc_pot3) > 30) {
        b = 1U;
    }

    if (abs((int)prev_adc_pot2 - (int)adc_pot2) > 30) {
        c = 1U;
    }

    if (abs((int)prev_adc_pot1 - (int)adc_pot1) > 30) {
        d = 1U;
    }

    abcd = (uint8_t)((a << 3) | (b << 2) | (c << 1) | d);
    if (a){
        LEDS |= (1U << 15); // insert a 1 to the 16th bit
    }
    
    else{
        LEDS &= ~(1U << 15);
    }
    
    if (b){
        LEDS |= (1U << 14); // insert a 1 to the 15th bit
    }
    
    else{
        LEDS &= ~(1U << 14);
    }
    
    if (c){
        LEDS |= (1U << 7); // insert a 1 to the 8th bit
    }
    
    else{
        LEDS &= ~(1U << 7);
    }
    
    if (d){
        LEDS |= (1U << 6); // insert a 1 to the 8th bit
    }
    
    else{
        LEDS &= ~(1U << 6);
    }
}

volatile uint8_t tick_5ms_flag = 0U; // flag that becomes 1 every 5ms of timer0
volatile int tick_count = 0; // global variable tick counts
volatile uint8_t pot_sampling_flag = 0U; // flag that becomes 1 every Timer1 overflow (pot sampling gap)

void init_timer0(void) {
    T0CONbits.TMR0ON = 0;    // Stop Timer0 during setup
    T0CONbits.T08BIT = 1;    // 8-bit mode
    T0CONbits.T0CS   = 0;    // Internal clock (FOSC/4)
    T0CONbits.PSA    = 0;     // Assign prescaler to Timer0
    T0CONbits.T0PS   = 0b111; // 1:256 prescaler TMR0L increments only once every 256 instruction cycles
                              // 20 MHz / 4 = 5 MHz, 1/5MHz = 0.2 us, so TMR0L increments every 51.2 us
                              // 51.2 us X 8 = 409.6 us
                              // 409.6 X 20 = 8.192 ms

    TMR0L = 0b00000000;       // starts at zero  
    INTCONbits.TMR0IF = 0;   // Clear overflow flag
    INTCONbits.TMR0IE = 1;   // Enable Timer0 interrupt
    INTCONbits.GIE    = 1;   // Enable global interrupts

    T0CONbits.TMR0ON = 1;    // Start Timer0
}

void __interrupt() isr(void) {

    if (PIR1bits.TMR1IF) {
        PIR1bits.TMR1IF = 0;

        TMR1H = 0xEC;
        TMR1L = 0x78;

        pot_sampling_flag = 1;
    }

    if (INTCONbits.TMR0IF) {
        INTCONbits.TMR0IF = 0;
        TMR0L = 0;

        tick_5ms_flag = 1;
        tick_count++;
    }
}

#define POT_CHANGE_DELTA 20 // minimum ADC change over Timer1 gap to set MovingPots bit
#define STREAK_GOAL_SR3 4 // streak steps needed for bonus points
#define STREAK_BONUS_POINTS 3 // bonus points awarded on streak completion

uint8_t MovingPots = 0b0000; // 0bABCD bits set to 1 when corresponding pot changes over Timer1 gap
uint16_t score = 0U; // current player score
int streak_count = 0; // consecutive completed steps on SR3

void init_timer1(void) {
    T1CONbits.TMR1ON = 0;

    T1CONbits.TMR1CS = 0;       // Internal clock (FOSC/4)
    T1CONbits.T1CKPS = 0b11;    // Prescaler 1:8
    T1CONbits.T1OSCEN = 0;

    TMR1H = 0xEC;
    TMR1L = 0x78;

    PIR1bits.TMR1IF = 0;
    PIE1bits.TMR1IE = 1;

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    T1CONbits.TMR1ON = 1;
}

void update_moving_pots(void) { // update MovingPots = 0bABCD using Timer1 as time gap
    if (pot_sampling_flag) { // check if Timer1 gap period elapsed
        pot_sampling_flag = 0U; // clear Timer1 sampling flag for next gap

        uint8_t a = 0U; // bit A (pot 4)
        uint8_t b = 0U; // bit B (pot 3)
        uint8_t c = 0U; // bit C (pot 2)
        uint8_t d = 0U; // bit D (pot 1)

        if (abs((int)adc_pot4 - (int)prev_adc_pot4) > POT_CHANGE_DELTA) a = 1U; // detect pot 4 change over Timer1 gap
        if (abs((int)adc_pot3 - (int)prev_adc_pot3) > POT_CHANGE_DELTA) b = 1U; // detect pot 3 change over Timer1 gap
        if (abs((int)adc_pot2 - (int)prev_adc_pot2) > POT_CHANGE_DELTA) c = 1U; // detect pot 2 change over Timer1 gap
        if (abs((int)adc_pot1 - (int)prev_adc_pot1) > POT_CHANGE_DELTA) d = 1U; // detect pot 1 change over Timer1 gap

        MovingPots = (uint8_t)((a << 3) | (b << 2) | (c << 1) | d); // pack bits into 0bABCD

        prev_adc_pot1 = adc_pot1; // store current pot 1 reading as previous for next Timer1 gap
        prev_adc_pot2 = adc_pot2; // store current pot 2 reading as previous for next Timer1 gap
        prev_adc_pot3 = adc_pot3; // store current pot 3 reading as previous for next Timer1 gap
        prev_adc_pot4 = adc_pot4; // store current pot 4 reading as previous for next Timer1 gap
    }
}

int generate_random_number(void) { // generate random number in 1..16 using Timer0
    unsigned int seed = (unsigned int)TMR0L; // use Timer0 counter as seed
    srand(seed); // seed pseudo-random generator
    return (rand() % 16) + 1; // return number from 1 to 16
}

void lcd_print_uint16(uint16_t val) { // print unsigned 16-bit integer to LCD
    char buf[6]; // digit buffer for up to 5 digits plus null
    uint8_t idx = 0U; // current digit index

    if (val == 0U) { // handle zero value
        Lcd_DataWrite('0'); // print zero character
        return; // return immediately
    }

    while (val > 0U && idx < 5U) { // extract digits from right to left
        buf[idx] = (char)('0' + (val % 10U)); // convert digit to ASCII
        val /= 10U; // remove least-significant digit
        idx++; // advance buffer index
    }

    while (idx > 0U) { // print digits from left to right
        idx--; // step back in buffer
        Lcd_DataWrite((unsigned char)buf[idx]); // send ASCII character to LCD
    }
}

uint16_t get_button_mask(uint8_t btn_num) { // map button 1..12 to SR1/SR2 bitmask
    if (btn_num == 1U) return 1U; // button 1 LED bit
    if (btn_num == 2U) return 2U; // button 2 LED bit
    if (btn_num == 3U) return 4U; // button 3 LED bit
    if (btn_num == 4U) return 8U; // button 4 LED bit
    if (btn_num == 5U) return 16U; // button 5 LED bit
    if (btn_num == 6U) return 32U; // button 6 LED bit
    if (btn_num == 7U) return 256U; // button 7 LED bit
    if (btn_num == 8U) return 512U; // button 8 LED bit
    if (btn_num == 9U) return 1024U; // button 9 LED bit
    if (btn_num == 10U) return 2048U; // button 10 LED bit
    if (btn_num == 11U) return 4096U; // button 11 LED bit
    if (btn_num == 12U) return 8192U; // button 12 LED bit
    return 0U; // invalid button number
}

uint16_t get_pot_mask(uint8_t pot_num) { // map potentiometer 1..4 to SR1/SR2 bitmask
    if (pot_num == 1U) return (1U << 6); // pot 1 LED bit
    if (pot_num == 2U) return (1U << 7); // pot 2 LED bit
    if (pot_num == 3U) return (1U << 14); // pot 3 LED bit
    if (pot_num == 4U) return (1U << 15); // pot 4 LED bit
    return 0U; // invalid pot number
}

uint8_t get_moving_pot_bit(uint8_t pot_num) { // map pot 1..4 to MovingPots bit (0bABCD)
    if (pot_num == 1U) return 0b0001U; // bit D for pot 1
    if (pot_num == 2U) return 0b0010U; // bit C for pot 2
    if (pot_num == 3U) return 0b0100U; // bit B for pot 3
    if (pot_num == 4U) return 0b1000U; // bit A for pot 4
    return 0U; // invalid pot number
}

void update_streak_bar(void) { // update SR3 streak LEDs in Code A style
    streak_count = streak_count + 1; // increment consecutive valid step streak

    if (streak_count == 5) { // reset streak after 5 steps
        turn_on_leds_s3(0b00000000); // clear SR3 LEDs
        streak_count = 0; // reset streak counter to zero
    }

    if (streak_count == 0) { // zero streak state
        turn_on_leds_s3(0b00000000); // turn off all SR3 LEDs
    }

    if (streak_count == 1) { // first streak step
        turn_on_leds_s3(0b00000001); // turn on first SR3 LED
    }

    if (streak_count == 2) { // second streak step
        turn_on_leds_s3(0b00000011); // turn on first two SR3 LEDs
    }

    if (streak_count == 3) { // third streak step
        turn_on_leds_s3(0b00000111); // turn on first three SR3 LEDs
    }

    if (streak_count == 4) { // fourth streak step and bonus
        score = score + STREAK_BONUS_POINTS; // add streak bonus points
        turn_on_leds_s3(0b00001111); // turn on all four SR3 LEDs
        Lcd_CmdWrite(ClrScreen); // clear LCD display
        Lcd_CmdWrite(FirstLine); // move cursor to line 1
        Message_LCD((unsigned char *)"J5 Increible    "); // print celebration message
        Lcd_CmdWrite(SecondLine); // move cursor to line 2
        Message_LCD((unsigned char *)"J5 Puntaje: "); // print score label
        lcd_print_uint16(score); // print updated score
        Message_LCD((unsigned char *)"    "); // clear extra spaces
        __delay_ms(1200); // pause on celebration message
        Lcd_CmdWrite(ClrScreen); // clear LCD display
    }
}

void run_follower_game(void) { // transition requires matching LED bit AND MovingPots bit
    uint8_t waiting_for_pot = 0U; // 0 = button step, 1 = pot step
    uint8_t has_active_pot = 0U; // 0 = initial button step, 1 = keep pot LED and require MovingPots bit
    uint8_t target_btn = (uint8_t)((generate_random_number() % 12) + 1); // pick starting button 1..12
    uint8_t target_pot = 0U; // target pot 1..4

    read_in(); // read initial ADC values
    prev_adc_pot1 = adc_pot1; // initialize previous pot 1 reading
    prev_adc_pot2 = adc_pot2; // initialize previous pot 2 reading
    prev_adc_pot3 = adc_pot3; // initialize previous pot 3 reading
    prev_adc_pot4 = adc_pot4; // initialize previous pot 4 reading
    MovingPots = 0b0000; // reset MovingPots at start
    turn_on_leds_s3(0b00000000); // clear SR3 LEDs at start

    while (1) { // main game loop
        read_in(); // read button ladder and potentiometers
        update_moving_pots(); // update MovingPots = 0bABCD across Timer1 gap

        uint16_t target_btn_mask = get_button_mask(target_btn); // expected button LED bit in LEDS

        uint8_t btn_matched = 0U; // right button LED bit pressed
        if (adc_in < 1000U) {
            if (get_led_number_for_adc(adc_in) == target_btn_mask) {
                btn_matched = 1U;
            }
        }

        uint8_t pot_moving = 0U; // target pot bit active in MovingPots
        if (target_pot >= 1U && target_pot <= 4U) {
            if ((MovingPots & get_moving_pot_bit(target_pot)) != 0U) {
                pot_moving = 1U;
            }
        }

        if (!waiting_for_pot) { // button step: turn on button LED (and keep pot LED on after first pot step)
            uint16_t active_pot_mask = 0U; // keep pot LED lit when transitioning from pot
            if (has_active_pot) {
                active_pot_mask = get_pot_mask(target_pot);
            }
            LEDS = target_btn_mask | active_pot_mask; // set active LEDs in LEDS
            turn_on_leds_combined(LEDS); // output LEDs to SR1 and SR2

            if (!has_active_pot) { // initial step before any pot is active: press right button bit
                if (btn_matched) { // right button bit pressed
                    uint8_t next_pot = (uint8_t)((generate_random_number() % 4) + 1); // choose pot 1..4
                    if (next_pot == target_pot) {
                        next_pot = (uint8_t)((next_pot % 4) + 1); // avoid repeating same pot
                    }
                    target_pot = next_pot; // set target pot
                    waiting_for_pot = 1U; // switch to pot step
                }
            } else { // pot-to-button transition: require right button bit AND MovingPots bit
                if (btn_matched && pot_moving) { // both right button LED bit and MovingPots bit active
                    score = score + 1; // increment score
                    uint8_t next_pot = (uint8_t)((generate_random_number() % 4) + 1); // choose next pot 1..4
                    if (next_pot == target_pot) {
                        next_pot = (uint8_t)((next_pot % 4) + 1); // avoid repeating same pot
                    }
                    target_pot = next_pot; // set next target pot
                    waiting_for_pot = 1U; // switch to next pot step

                    Lcd_CmdWrite(FirstLine); // move cursor to line 1
                    Message_LCD((unsigned char *)"J5 Puntaje: "); // print score label
                    lcd_print_uint16(score); // print score
                    Message_LCD((unsigned char *)"    "); // clear trailing spaces
                    Lcd_CmdWrite(SecondLine); // move cursor to line 2
                    Message_LCD((unsigned char *)"J5 Sigue asi!   "); // show feedback message
                    update_streak_bar(); // update SR3 streak bar
                }
            }
        } 
        
        else { // pot step: keep button LED and target pot LED on; require right button bit AND MovingPots bit
            LEDS = target_btn_mask | get_pot_mask(target_pot); // set button and pot bits in LEDS
            turn_on_leds_combined(LEDS); // output LEDs to SR1 and SR2

            if (btn_matched && pot_moving) { // both right button LED bit and MovingPots bit active
                score = score + 1; // increment score
                uint8_t next_btn = (uint8_t)((generate_random_number() % 12) + 1); // choose next button 1..12
                if (next_btn == target_btn) {
                    next_btn = (uint8_t)((next_btn % 12) + 1); // avoid repeating same button
                }
                target_btn = next_btn; // set new target button
                has_active_pot = 1U; // keep pot LED on and require MovingPots bit during button step
                waiting_for_pot = 0U; // switch to button step

                Lcd_CmdWrite(FirstLine); // move cursor to line 1
                Message_LCD((unsigned char *)"J5 Puntaje: "); // print score label
                lcd_print_uint16(score); // print score
                Message_LCD((unsigned char *)"    "); // clear trailing spaces
                Lcd_CmdWrite(SecondLine); // move cursor to line 2
                Message_LCD((unsigned char *)"J5 Sigue asi!   "); // show feedback message
                update_streak_bar(); // update SR3 streak bar
            }
        }

        Lcd_CmdWrite(FirstLine); // keep score updated on line 1
        Message_LCD((unsigned char *)"J5 Puntaje: "); // print score label
        lcd_print_uint16(score); // print score
        Message_LCD((unsigned char *)"    "); // clear trailing spaces
        Lcd_CmdWrite(SecondLine); // keep line 2 updated
        Message_LCD((unsigned char *)"J5              "); // clear feedback text on line 2
    }
}

void main(void) { // initialize hardware and start game
    Init_Ports(); // configure ports
    Init_LCD(); // configure LCD
    Init_ADC_Module(); // configure ADC
    init_timer0(); // configure Timer0
    init_timer1(); // configure Timer1 for pot movement gap
    state = STATE_IDLE; // set initial state
    LEDS = 0U; // clear LED mask
    turn_on_leds_combined(0U); // turn off SR1 and SR2 LEDs
    turn_on_leds_s3(0b00000000); // turn off SR3 LEDs
    run_follower_game(); // start follower game
}