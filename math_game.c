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

volatile uint8_t tick_5ms_flag = 0U; // flag that becomes 1 every 5ms of timer0
volatile int tick_count = 0; // global variable tick counts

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
    if (INTCONbits.TMR0IF) {
        INTCONbits.TMR0IF = 0; // clear the flag
        TMR0L = 0b00000000; // reset to zero
        tick_5ms_flag = 1U; // flag 1, overflow
        tick_count  = tick_count + 1;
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

uint16_t rand_mate = 0U; // stores running pseudo-random state for math problems
uint8_t racha_mate = 0U; // stores current streak of correct answers for SR3
uint16_t prob_a = 0U; // stores first operand of current math problem
uint16_t prob_b = 0U; // stores second operand of current math problem
char prob_simbolo = '+'; // stores operator symbol ('+', '-', or 'X')
uint16_t prob_resultado = 0U; // stores expected answer for current math problem

uint16_t siguiente_aleatorio_16(uint16_t extra) { // generate random number
    read_in(); // refresh ADC readings including adc_in
    int r1 = generate_random_number(); // get pseudo-random number from 1 to 16 using TMR0L
    int r2 = generate_random_number(); // get second pseudo-random number from 1 to 16
    rand_mate = (uint16_t)(rand_mate + (uint16_t)r1 * 257u + (uint16_t)r2 * 37u + extra + adc_in); // update state with random numbers, extra, and adc_in
    return rand_mate; // return updated 16-bit value
}

void generar_problema_mate(uint16_t ronda) { // generate '+', '-', or 'X' problem with result < 500
    uint8_t op = (uint8_t)(siguiente_aleatorio_16(ronda * 17u) % 3u); // select operation 0 (+), 1 (-), or 2 (X)

    if (op == 2u) { // multiplication branch
        uint16_t a = 0; // first operand for multiplication
        uint16_t b = 0; // second operand for multiplication
        uint16_t res = 999u; // initialize product above 500 to start loop
        uint16_t intento = 0u; // counts loop attempts

        while (res >= 500u || res == 0u || a <= b) { // ensure positive product < 500 and a > b
            intento = intento + 1u; // increment attempt counter
            uint16_t r = siguiente_aleatorio_16(ronda * 31u + intento); // get pseudo-random value for attempt
            a = (uint16_t)((r % 10u) + 1u); // set a between 1 and 10
            b = (uint16_t)(((r / 16u) % 10u) + 1u); // set b between 1 and 10
            if (a < b) { // swap a and b if a is smaller
                uint16_t tmp = a; // save a temporarily
                a = b; // set a to b
                b = tmp; // set b to saved value
            }
            if (a == b) { // make sure a is greater than b
                if (a < 10u) { // check if a can be incremented
                    a = (uint16_t)(a + 1u); // increase a by 1
                } else { // when a is already 10
                    b = 1u; // set b to 1 so a > b
                }
            }
            res = (uint16_t)(a * b); // compute product of a and b
        }

        prob_a = a; // store first operand
        prob_b = b; // store second operand
        prob_simbolo = 'X'; // store multiplication symbol
        prob_resultado = res; // store expected answer
    } else if (op == 0u) { // addition branch
        uint16_t a = 0; // first addend
        uint16_t b = 0; // second addend
        uint16_t sum = 999u; // initialize sum above 500 to start loop
        uint16_t intento = 0u; // counts loop attempts

        while (sum >= 500u) { // keep result below 500
            intento = intento + 1u; // increment attempt counter
            uint16_t r = siguiente_aleatorio_16(ronda * 53u + intento); // get pseudo-random value for attempt
            a = (uint16_t)(r % 151u); // set a between 0 and 150
            b = (uint16_t)((r / 32u) % 151u); // set b between 0 and 150
            sum = (uint16_t)(a + b); // compute sum of a and b
        }

        prob_a = a; // store first addend
        prob_b = b; // store second addend
        prob_simbolo = '+'; // store addition symbol
        prob_resultado = sum; // store expected sum
    } else { // subtraction branch
        uint16_t a = 0; // minuend
        uint16_t b = 0; // subtrahend
        uint16_t intento = 0u; // counts loop attempts

        while (a <= b || (a - b) >= 500u) { // ensure positive result < 500
            intento = intento + 1u; // increment attempt counter
            uint16_t r = siguiente_aleatorio_16(ronda * 71u + intento); // get pseudo-random value for attempt
            a = (uint16_t)(r % 151u); // set a between 0 and 150
            b = (uint16_t)((r / 32u) % 151u); // set b between 0 and 150
        }

        prob_a = a; // store minuend
        prob_b = b; // store subtrahend
        prob_simbolo = '-'; // store subtraction symbol
        prob_resultado = (uint16_t)(a - b); // store expected difference
    }
}

uint8_t contar_digitos(uint16_t val) { // return number of digits (1..3) in answer
    if (val >= 100u) return 3u; // 3 digits for 100 or more
    if (val >= 10u)  return 2u; // 2 digits for 10 to 99
    return 1u; // 1 digit for 0 to 9
}

void mostrar_problema_y_entrada(uint16_t entrada_actual, uint8_t digitos_ingresados) { // show problem and user input on LCD
    Lcd_CmdWrite(ClrScreen); // clear LCD display
    Lcd_CmdWrite(FirstLine); // move cursor to first line
    Message_LCD((unsigned char *)"J2 "); // write player label on first line
    lcd_print_uint16(prob_a); // print first operand 
    Lcd_DataWrite(' '); // print space character
    Lcd_DataWrite((unsigned char)prob_simbolo); // print operator character
    Lcd_DataWrite(' '); // print space character
    lcd_print_uint16(prob_b); // print second operand 
    Message_LCD((unsigned char *)" = ?"); // write equals prompt

    Lcd_CmdWrite(SecondLine); // move cursor to second line
    Message_LCD((unsigned char *)"Resp: "); // write answer label on second line
    if (digitos_ingresados == 0u) { // check if no digits entered yet
        Lcd_DataWrite('_'); // show underscore placeholder
    } else { // when user has entered at least one digit
        lcd_print_uint16(entrada_actual); // print current entered number 
    }
}

void actualizar_racha_mate_sr3(void) { // update SR3 LEDs for streak and reset on 4
    racha_mate = (uint8_t)(racha_mate + 1u); // increment correct answer streak

    if (racha_mate >= 4U) { // check if streak reached 4
        turn_on_leds_s3(0b00001000); // light SR3 bit 3 on 4th streak
        Lcd_CmdWrite(ClrScreen); // clear LCD display
        Lcd_CmdWrite(FirstLine); // move cursor to first line
        Message_LCD((unsigned char *)"J2 Increible"); // display celebration text
        __delay_ms(1200); // hold message on LCD
        racha_mate = 0U; // reset streak counter to zero
        turn_on_leds_s3(0b00000000); // turn off all SR3 LEDs
    } else if (racha_mate == 1U) { // streak of 1
        turn_on_leds_s3(0b00000001); // light SR3 bit 0
    } else if (racha_mate == 2U) { // streak of 2
        turn_on_leds_s3(0b00000010); // light SR3 bit 1
    } else if (racha_mate == 3U) { // streak of 3
        turn_on_leds_s3(0b00000100); // light SR3 bit 2
    }
}

uint8_t esperar_boton_mate(void) { // read button press (1 - 12) with state-machine
    state = STATE_IDLE; // start state machine in idle state
    led_pressed = 0; // reset button pressed flag
    LEDS = 0U; // clear LED bitmask

    while (1) { // loop until a button press is validated and released
        read_in(); // read ADC inputs including adc_in
        state_machine(); // run state machine

        if (led_pressed) { // check if a button press was validated and locked
            uint8_t boton_id = 0U; // stores button number 1..12
            uint16_t mask = LEDS & 0b0011111100111111U; // extract button bits from LEDS

            if (mask == 1U) boton_id = 1U; // button 1 corresponds to digit 1
            else if (mask == 2U) boton_id = 2U; // button 2 corresponds to digit 2
            else if (mask == 4U) boton_id = 3U; // button 3 corresponds to digit 3
            else if (mask == 8U) boton_id = 4U; // button 4 corresponds to digit 4
            else if (mask == 16U) boton_id = 5U; // button 5 corresponds to digit 5
            else if (mask == 32U) boton_id = 6U; // button 6 corresponds to digit 6
            else if (mask == 256U) boton_id = 7U; // button 7 corresponds to digit 7
            else if (mask == 512U) boton_id = 8U; // button 8 corresponds to> digit 8
            else if (mask == 1024U) boton_id = 9U; // button 9 corresponds to digit 9
            else if (mask == 2048U) boton_id = 10U; // button 10 corresponds to digit 0

            turn_on_leds_combined(LEDS); // display active button LED on shift registers

            while (led_pressed) { // wait until button is released
                read_in(); // refresh ADC readings
                state_machine(); // let state machine return to idle on release
            }

            LEDS = 0U; // clear LED bitmask
            turn_on_leds_combined(LEDS); // turn off shift register 1 & 2 LEDs
            return boton_id; // return pressed button ID
        }
    }
}

void jugar_matematicas(void) { // run math game
    uint16_t ronda = 1U; // current round number
    racha_mate = 0U; // initialize streak to zero
    turn_on_leds_s3(0b00000000); // clear SR3 LEDs at start

    while (1) { // loop through rounds continuously
        generar_problema_mate(ronda); // generate math problem for this round
        uint16_t entrada_usuario = 0U; // holds number typed by player
        uint8_t digitos_contados = 0U; // counts digits typed so far
        uint8_t digitos_necesarios = contar_digitos(prob_resultado); // number of digits needed to complete answer

        mostrar_problema_y_entrada(entrada_usuario, digitos_contados); // show problem and initial answer prompt on LCD

        while (digitos_contados < digitos_necesarios) { // collect digits until expected count is reached
            uint8_t btn = esperar_boton_mate(); // wait for validated button press
            
            if (btn >= 1U && btn <= 10U) { // buttons 1..10 enter digits
                uint8_t digito = 0U; // holds digit value to append
                if (btn == 10U) { // button 10 represents digit 0
                    digito = 0U; // set digit to 0
                } 
                
                else { // buttons 1..9 represent digits 1..9
                    digito = btn; // set digit to button number
                }
                entrada_usuario = (uint16_t)(entrada_usuario * 10U + digito); // append digit to user input
                digitos_contados = (uint8_t)(digitos_contados + 1U); // increment digit count
                mostrar_problema_y_entrada(entrada_usuario, digitos_contados); // update LCD with new input
            }
        }

        if (entrada_usuario == prob_resultado) { // check if user answer is correct
            Lcd_CmdWrite(ClrScreen); // clear LCD display
            Lcd_CmdWrite(FirstLine); // move cursor to first line
            Message_LCD((unsigned char *)"J2 Correcto!"); // show correct message
            Lcd_CmdWrite(SecondLine); // move cursor to second line
            Message_LCD((unsigned char *)"Resp: "); // show answer label
            lcd_print_uint16(prob_resultado); // print expected answer using LCD number function
            actualizar_racha_mate_sr3(); // update SR3 streak bar and celebration
            __delay_ms(1200); // hold feedback on LCD
            ronda = (uint16_t)(ronda + 1u); // advance to next round
        } 
        
        
        else { // when user answer is wrong
            racha_mate = 0U; // reset streak counter
            turn_on_leds_s3(0b00000000); // clear SR3 LEDs
            Lcd_CmdWrite(ClrScreen); // clear LCD display
            Lcd_CmdWrite(FirstLine); // move cursor to first line
            Message_LCD((unsigned char *)"J2 Incorrecto"); // show incorrect message
            Lcd_CmdWrite(SecondLine); // move cursor to second line
            Message_LCD((unsigned char *)"Intenta de nuevo"); // show retry message
            __delay_ms(1000); // hold error screen on LCD
        }
    }
}

void main(void) {
    Init_Ports(); // initialize I/O ports
    Init_LCD(); // initialize LCD display
    Init_ADC_Module(); // initialize ADC module
    init_timer0(); // initialize Timer0 and interrupts
    state = STATE_IDLE; // set initial state to idle
    LEDS = 0U; // clear LED bitmask
    turn_on_leds_combined(0U); // turn off shift register 1 & 2 LEDs
    turn_on_leds_s3(0b00000000); // turn off shift register 3 LEDs
    jugar_matematicas(); // start math game loop
}