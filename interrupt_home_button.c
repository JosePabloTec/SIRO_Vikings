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
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM is not write-protected)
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

    if (abs((int32_t)prev_adc_pot4 - (int32_t)adc_pot4) > 30) {
        a = 1U;
    }

    if (abs((int32_t)prev_adc_pot3 - (int32_t)adc_pot3) > 30) {
        b = 1U;
    }

    if (abs((int32_t)prev_adc_pot2 - (int32_t)adc_pot2) > 30) {
        c = 1U;
    }

    if (abs((int32_t)prev_adc_pot1 - (int32_t)adc_pot1) > 30) {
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
volatile uint8_t tmr0_ovf_flag = 0U; // flag set when Timer0 overflows

void init_timer0(void) {
    T0CONbits.TMR0ON = 0;    // Stop Timer0 during setup
    T0CONbits.T08BIT = 1;    // 8-bit mode
    T0CONbits.T0CS   = 0;    // Internal clock (FOSC/4)
    T0CONbits.PSA    = 0;     // Assign prescaler to Timer0
    T0CONbits.T0PS   = 0b111; // 1:256 prescaler TMR0L increments only once every 256 instruction cycles
                              // 20 MHz / 4 = 5 MHz, 1/5MHz = 0.2 us, so TMR0L increments every 51.2 us
                              // 51.2 us X 256 = 13.107 ms
                              // 13.107 X 4 = 52.428 ms  so we should check every 4 overflows

    TMR0L = 0b00000000;       // starts at zero  
    INTCONbits.TMR0IF = 0;   // Clear overflow flag
    INTCONbits.TMR0IE = 1;   // Enable Timer0 interrupt
    INTCONbits.GIE    = 1;   // Enable global interrupts

    T0CONbits.TMR0ON = 1;    // Start Timer0
}

#define MAX_SEQ_LEN 64U // maximum number of steps stored in the sequence
#define POT_CHANGE_THRESHOLD 200 // minimum ADC change needed to count as a pot move

uint8_t sequence[MAX_SEQ_LEN]; // array holding generated sequence step numbers
uint8_t seq_len = 0U; // current length of the active sequence
uint16_t puntaje = 0U; // player score incremented on each valid input
int streak = 0; // consecutive valid rounds tracked for SR3

uint16_t map_step_to_leds(uint8_t step) { // convert a random step (1..16) exclusively to a 16-bit LED mask
    if (step == 1U) return 1U; // map step 1 to bit 0 mask
    if (step == 2U) return 2U; // map step 2 to bit 1 mask
    if (step == 3U) return 4U; // map step 3 to bit 2 mask
    if (step == 4U) return 8U; // map step 4 to bit 3 mask
    if (step == 5U) return 16U; // map step 5 to bit 4 mask
    if (step == 6U) return 32U; // map step 6 to bit 5 mask
    if (step == 7U) return 256U; // map step 7 to bit 8 mask
    if (step == 8U) return 512U; // map step 8 to bit 9 mask
    if (step == 9U) return 1024U; // map step 9 to bit 10 mask
    if (step == 10U) return 2048U; // map step 10 to bit 11 mask
    if (step == 11U) return 4096U; // map step 11 to bit 12 mask
    if (step == 12U) return 8192U; // map step 12 to bit 13 mask
    if (step == 13U) return 0b0001000000000000U; // map step 13 to 16-bit mask
    if (step == 14U) return 0b0010000000000000U; // map step 14 to 16-bit mask
    if (step == 15U) return 0b0100000000000000U; // map step 15 to 16-bit mask
    if (step == 16U) return 0b1000000000000000U; // map step 16 to 16-bit mask
    return 0U; // return zero mask for any unmapped step
}

uint8_t is_pot_step(uint8_t num) { // check whether step number corresponds to a potentiometer
    if (num == 16U) return 1U; // step 16 corresponds to pot 4
    if (num == 15U) return 1U; // step 15 corresponds to pot 3
    if (num == 8U)  return 1U; // step 8 corresponds to pot 2
    if (num == 7U)  return 1U; // step 7 corresponds to pot 1
    else{ // non-potentiometer step
        return 0U; // return 0 for button/other steps
    }
}

uint16_t get_pot_adc(uint8_t num) { // return current ADC reading for target potentiometer step
    if (num == 16U) return adc_pot4; // return pot 4 ADC reading for step 16
    if (num == 15U) return adc_pot3; // return pot 3 ADC reading for step 15
    if (num == 8U)  return adc_pot2; // return pot 2 ADC reading for step 8
    if (num == 7U)  return adc_pot1; // return pot 1 ADC reading for step 7
    else{ // non-potentiometer step
        return 0U; // return 0 when no pot is associated
    }
}

int generate_random_number(void) { // generate pseudo-random step number in 1..16
    unsigned int seed = (unsigned int)TMR0L; // use Timer0 low byte as seed
    srand(seed); // seed standard pseudo-random generator
    return (rand() % 16) + 1; // return random integer from 1 to 16
}

void lcd_print_uint16(uint16_t val) { // print unsigned 16-bit integer to LCD digit by digit
    char buf[6]; // buffer holding up to 5 ASCII digits plus null terminator
    uint8_t idx = 0U; // index tracking digits written to buffer

    if (val == 0U) { // handle zero score explicitly
        Lcd_DataWrite('0'); // write ASCII character '0' to LCD
        return; // exit early after writing zero
    }

    while (val > 0U && idx < 5U) { // extract decimal digits from least to most significant
        buf[idx] = (char)('0' + (val % 10U)); // convert least-significant digit to ASCII
        val /= 10U; // shift value right by one decimal place
        idx++; // advance digit index
    }

    while (idx > 0U) { // write extracted digits from most to least significant
        idx--; // step back one index in buffer
        Lcd_DataWrite((unsigned char)buf[idx]); // send ASCII digit to LCD
    }
}

volatile char home = 1; // flag to control if user is in home screen

void show_intro_screen(void) { // display introductory screen on LCD
    Lcd_CmdWrite(ClrScreen); // clear LCD display
    Lcd_CmdWrite(FirstLine); // move cursor to start of line 1
    Message_LCD((unsigned char *)"Sigue la"); // print line 1 text
    Lcd_CmdWrite(SecondLine); // move cursor to start of line 2
    Message_LCD((unsigned char *)"secuencia"); // print line 2 text
    __delay_ms(1500); // hold intro screen for 1.5 seconds
}

void show_remember_screen(void) { // display sequence playback prompt on LCD
    Lcd_CmdWrite(ClrScreen); // clear LCD display
    Lcd_CmdWrite(FirstLine); // move cursor to start of line 1
    Message_LCD((unsigned char *)"Recuerda"); // print line 1 text
    Lcd_CmdWrite(SecondLine); // move cursor to start of line 2
    Message_LCD((unsigned char *)"la secuencia"); // print line 2 text
}

void show_turn_screen(void) { // display player turn prompt and live score on LCD
    Lcd_CmdWrite(ClrScreen); // clear LCD display
    Lcd_CmdWrite(FirstLine); // move cursor to start of line 1
    Message_LCD((unsigned char *)"Tu turno"); // print player turn text
    Lcd_CmdWrite(SecondLine); // move cursor to start of line 2
    Message_LCD((unsigned char *)"Puntaje: "); // print score label
    lcd_print_uint16(puntaje); // print current player score
}

void show_success_screen(void) { // display round success message on LCD
    Lcd_CmdWrite(ClrScreen); // clear LCD display
    Lcd_CmdWrite(FirstLine); // move cursor to start of line 1
    Message_LCD((unsigned char *)"Bien hecho!"); // print success text
    __delay_ms(600); // hold success message briefly
}

void show_lose_screen(void) { // reset game state and display game-over score on LCD
    uint16_t final_score = puntaje; // save final score before resetting
    seq_len = 0U; // reset sequence length to zero
    puntaje = 0U; // reset player score to zero
    streak = 0; // reset streak counter to zero
    turn_on_leds_s3(0b00000000); // clear shift register 3 LEDs on loss
    LEDS = 0U; // clear LED bitmask
    turn_on_leds_combined(LEDS); // turn off all shift register 1 & 2 LEDs

    Lcd_CmdWrite(ClrScreen); // clear LCD display
    Lcd_CmdWrite(FirstLine); // move cursor to start of line 1
    Message_LCD((unsigned char *)"Perdiste"); // print lose message on line 1
    Lcd_CmdWrite(SecondLine); // move cursor to start of line 2
    Message_LCD((unsigned char *)"Puntaje: "); // print final score label on line 2
    lcd_print_uint16(final_score); // display player's final score
    __delay_ms(2000); // hold lose screen so score can be read
}

void display_memory_sequence(void) { // append one step, show prompt, and display sequence
    if (seq_len < MAX_SEQ_LEN) { // guard against sequence array overflow
        sequence[seq_len] = (uint8_t)generate_random_number(); // append new random step
        seq_len++; // increment sequence length
    }

    show_remember_screen(); // display "Recuerda la secuencia" on LCD

    for (uint8_t i = 0U; i < seq_len; i++) { // iterate through each step in sequence
        LEDS = map_step_to_leds(sequence[i]); // map step to 16-bit LED mask
        turn_on_leds_combined(LEDS); // output LED mask to shift registers
        __delay_ms(1000); // keep step LED on for 1 second

        LEDS = 0U; // clear LED mask between steps
        turn_on_leds_combined(LEDS); // turn off LEDs between steps
        __delay_ms(750); // pause between sequence steps
    }
}

uint8_t wait_for_pot_change(uint8_t expected_num) { // wait until target pot moves by threshold
    uint16_t target_mask = map_step_to_leds(expected_num); // get LED mask for target pot step
    read_in(); // sample ADC channels
    uint16_t start_val = get_pot_adc(expected_num); // capture starting ADC reading for pot

    while (1) { // poll until target pot moves enough or wrong button is pressed
        if (home == 1) { // exit immediately if home interrupt triggered
            return 0U; // return early on home
        }

        read_in(); // refresh ADC readings
        uint16_t curr_val = get_pot_adc(expected_num); // read current ADC value of target pot
        int32_t diff = abs((int32_t)curr_val - (int32_t)start_val); // compute change from starting reading

        if (diff >= POT_CHANGE_THRESHOLD) { // check if pot movement reached threshold
            LEDS = target_mask; // light only the LED mapped to this pot step
            turn_on_leds_combined(LEDS); // push LED mask to shift registers
            __delay_ms(250); // keep the pot LED lit briefly

            LEDS = 0U; // clear LED mask
            turn_on_leds_combined(LEDS); // turn off LEDs

            prev_adc_pot1 = adc_pot1; // sync previous pot 1 reading
            prev_adc_pot2 = adc_pot2; // sync previous pot 2 reading
            prev_adc_pot3 = adc_pot3; // sync previous pot 3 reading
            prev_adc_pot4 = adc_pot4; // sync previous pot 4 reading
            return 1U; // return success for pot step
        }

        if (adc_in < 1000U) { // check if button ladder voltage dropped
            __delay_ms(5); // wait for ladder voltage to settle
            read_in(); // re-read ADC channels after delay
            if (adc_in < 1000U && get_led_number_for_adc(adc_in) != 0U) { // check if a valid button was pressed
                return 0U; // fail step if player pressed a button on a pot step
            }
        }
    }
}

uint8_t wait_for_button_match(uint16_t expected_mask) { // use state_machine to detect LED mask and compare to expected_mask
    state = STATE_IDLE; // start state machine in idle for a fresh button read
    led_pressed = 0; // clear pressed flag before polling
    LEDS = 0U; // clear LED mask before polling

    while (1) { // run state machine until a validated button press is locked
        if (home == 1) { // exit immediately if home interrupt triggered
            LEDS = 0U; // clear LED mask on exit
            turn_on_leds_combined(LEDS); // turn off SR1 & SR2 LEDs
            return 0U; // return early on home
        }

        read_in(); // sample ADC channels (updates adc_in)
        state_machine(); // advance debouncing/detection state machine and set LEDS / led_pressed

        if (led_pressed) { // check if state_machine reached STATE_LOCK with a validated button
            uint16_t detected_mask = LEDS & 0b0011111100111111U; // extract detected button LED bits (mask out pot bits)

            if (detected_mask != expected_mask) { // compare state-machine detected LED mask against expected mask
                LEDS = 0U; // clear LED mask on mismatch
                turn_on_leds_combined(LEDS); // turn off LEDs on shift registers
                led_pressed = 0; // reset pressed flag
                state = STATE_IDLE; // return state machine to idle
                return 0U; // return failure for wrong button
            }

            turn_on_leds_combined(LEDS); // display matched button LED on shift registers

            while (led_pressed) { // wait until player releases button and state_machine unlocks
                if (home == 1) { // exit immediately if home interrupt triggered while holding button
                    LEDS = 0U; // clear LED mask on exit
                    turn_on_leds_combined(LEDS); // turn off SR1 & SR2 LEDs
                    led_pressed = 0; // clear pressed flag
                    state = STATE_IDLE; // reset state machine
                    return 0U; // return early on home
                }
                read_in(); // refresh ADC readings
                state_machine(); // let state_machine detect release (adc_in >= 1000U) and clear led_pressed
            }

            LEDS = 0U; // clear LED mask after button release
            turn_on_leds_combined(LEDS); // turn off shift register LEDs
            return 1U; // return success for matched button step
        }
    }
}

void register_sequence(void) { // validate all player inputs, update score, and drive SR3 streak
    show_turn_screen(); // display "Tu turno" and current score on LCD

    for (uint8_t i = 0U; i < seq_len; i++) { // validate each step in sequence
        uint8_t expected_num = sequence[i]; // fetch expected step number
        uint8_t ok = 0U; // store pass/fail status for current step

        if (is_pot_step(expected_num)) { // check if step is a potentiometer step
            ok = wait_for_pot_change(expected_num); // wait for required pot movement
        } 
        
        else { // handle button ladder step
            uint16_t expected_mask = map_step_to_leds(expected_num); // get expected 16-bit LED mask from step
           
            if (expected_mask == 0U) { // reject unmapped step number
                ok = 0U; // mark step failed
            } 
            
            else { // validate button press through state_machine against expected_mask
                ok = wait_for_button_match(expected_mask); // compare detected LED mask with expected_mask
            }
        }

        if (!ok) { // handle incorrect player input
            show_lose_screen(); // reset game and show "Perdiste" + final score
            return; // exit sequence validation early
        }

        puntaje = puntaje + 1; // increment player score for valid step

        Lcd_CmdWrite(SecondLine + 9); // position LCD cursor after "Puntaje: "
        lcd_print_uint16(puntaje); // refresh live score on LCD
    }
    
    show_success_screen(); // show "Bien hecho!" when full sequence is matched
    streak  = streak + 1; // increment consecutive valid round streak
    
    if (streak == 5){ // reset streak after completing 5 rounds in a row
        turn_on_leds_s3(0b00000000); // clear shift register 3 LEDs
        streak = 0; // reset streak counter to zero
    }
    
    if (streak == 0){ // zero streak state
        turn_on_leds_s3(0b00000000); // turn off all SR3 LEDs
    }
    else if (streak == 1){ // streak of 1
        turn_on_leds_s3(0b00000001); // turn on SR3 bit 0
    }
    else if (streak == 2){ // streak of 2
        turn_on_leds_s3(0b00000010); // turn on SR3 bit 1
    }
    else if (streak == 3){ // streak of 3
        turn_on_leds_s3(0b00000100); // turn on SR3 bit 2
    }
    else if (streak == 4){ // streak of 4
        turn_on_leds_s3(0b00001000); // turn on SR3 bit 3
    }
}

void Enable_Interrupts() {
    TRISBbits.TRISB0 = 1;     // RB0 as input
    INTEDG0 = 1;              // Rising edge: low to high
    INT0IF = 0;               // Clear INT2 flag
    INT0IE = 1;               // Enable RB2 / INT2 interrupt
    GIE = 1;                  // Enable global interrupts
}

void __interrupt() ISR(void) {
    if (INT0IF) {
        home = 1; // interrupt takes the user back home
        INT0IF = 0; // clear INT0 flag
    }
    if (INTCONbits.TMR0IF) {
        INTCONbits.TMR0IF = 0; // clear the flag
        TMR0L = 0b00000000; // reset to zero
        tmr0_ovf_flag = 1U; // flag 1, overflow
        tick_count = tick_count + 1;
    }
}

void game1(void) { // memory sequence game loop until home interrupt triggers
    seq_len = 0U; // reset sequence length when entering game 1
    puntaje = 0U; // reset player score when entering game 1
    streak = 0; // reset streak counter when entering game 1
    turn_on_leds_s3(0b00000000); // clear shift register 3 LEDs at game start
    LEDS = 0U; // clear LED mask at game start
    turn_on_leds_combined(LEDS); // turn off shift register 1 & 2 LEDs at game start

    show_intro_screen(); // display initial intro screen on LCD

    read_in(); // take initial ADC readings
    prev_adc_in   = adc_in; // store initial button ladder reading
    prev_adc_pot1 = adc_pot1; // store initial pot 1 baseline
    prev_adc_pot2 = adc_pot2; // store initial pot 2 baseline
    prev_adc_pot3 = adc_pot3; // store initial pot 3 baseline
    prev_adc_pot4 = adc_pot4; // store initial pot 4 baseline

    while (home == 0) { // stay in game 1 until interrupt sets home = 1
        display_memory_sequence(); // generate next step and display sequence
        if (home == 1) { // exit game 1 immediately if returned home during playback
            break; // break out of game loop
        }

        register_sequence(); // read and validate player sequence inputs
        if (home == 1) { // exit game 1 immediately if returned home during input
            break; // break out of game loop
        }

        if (tmr0_ovf_flag) { // check if Timer0 overflow occurred
            tmr0_ovf_flag = 0U; // clear overflow flag
            check_pots(); // check for potentiometer movement
            prev_adc_pot1 = adc_pot1; // update pot 1 previous value
            prev_adc_pot2 = adc_pot2; // update pot 2 previous value
            prev_adc_pot3 = adc_pot3; // update pot 3 previous value
            prev_adc_pot4 = adc_pot4; // update pot 4 previous value
            turn_on_leds_combined(LEDS); // push updated LEDs to shift registers
        }
    }

    LEDS = 0U; // clear LED mask before returning to menu
    turn_on_leds_combined(LEDS); // turn off SR1 & SR2 LEDs on exit
    turn_on_leds_s3(0b00000000); // turn off SR3 LEDs on exit
    Lcd_CmdWrite(ClrScreen); // clear LCD before returning to menu
    return; // return control to main menu loop
}

void game2(){
    return;
}

void game3(){
    return;
}

void main(){
    Init_Ports();
    Init_ADC_Module();
    Init_LCD();
    Enable_Interrupts();
    Lcd_CmdWrite(ClrScreen);
    LEDS = 0b0011111100111111;
    turn_on_leds_combined(LEDS); // turn on all LEDs at start
    __delay_ms(1000);
    LEDS = 0b0000000000000000;
    turn_on_leds_combined(LEDS);
    
    Lcd_CmdWrite(FirstLine);
    Message_LCD("Hola Paco");
    __delay_ms(1000);
    Lcd_CmdWrite(ClrScreen);
    Lcd_CmdWrite(SecondLine);
    Message_LCD("Todo listo!");
    __delay_ms(1000);
    
    int i = 0;
    while(1){
        read_in();
        while(adc_in > 1000){
            read_in();
            state_machine();
            turn_on_leds_combined(LEDS);
            if (i == 500){
                Lcd_CmdWrite(FirstLine);
                Message_LCD("Selecciona el");
                Lcd_CmdWrite(SecondLine);
                Message_LCD("Modo de Juego");
            }
            
            if (i == 1500){
                Lcd_CmdWrite(ClrScreen);
                i = 0;
            }
            
            i = i + 1;
            __delay_ms(1);
        }

        // adc_in > 1000 is no longer true, run state machine to identify button
        state_machine(); // advance state machine to detect and validate button
        turn_on_leds_combined(LEDS); // update LEDs with detected button

        if (led_pressed == 1){ // check if state machine validated a button press
            uint16_t button = LEDS & 0b0011111100111111U; // extract only the button bits

            if (button == 1U){ // button 1 pressed
                home = 0; // leave home screen
                game1(); // start game 1
            }

            if (button == 2U){ // button 2 pressed
                home = 0; // leave home screen
                game2(); // start game 2
            }

            if (button == 4U){ // button 3 pressed
                home = 0; // leave home screen
                game3(); // start game 3
            }
        }
    }
}