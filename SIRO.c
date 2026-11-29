
// Conf bits
// CONFIG1L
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
#define Delay_LCD 20 // Delay for LCD ENABLE pin
#define Delay_Shift 10 // Delay for char shifts in LCD - instant
#define Delay_Auto 10 // Delay for automatic display - instant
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
uint16_t adc_pot1 = 0; // AN1 (RA1)
uint16_t adc_pot2 = 0; // AN2 (RA2)
uint16_t adc_pot3 = 0; // AN3 (RA3)
uint16_t adc_pot4 = 0; // AN4 (RA5)

// crystal frquency
#define _XTAL_FREQ 20000000

#define SR1A RB4
#define SR1CLK RB5

#define SR2A RB6
#define SR2CLK RB7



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
    ADCON1 = 0x0A;        // AN0..AN4 analog, AN5..AN12 digital
    ADFM = 1; // A/D result right justified

              // A0 channel is selected
    CHS3 = 0;
    CHS2 = 0;
    CHS1 = 0;
    CHS0 = 0;  // start with channel A0

    VCFG1 = 0; // VREF+ 5V
    VCFG0 = 0; // VREF- 0V

    PCFG3 = 1; // Only A0-A1 pins configured as analog
    PCFG2 = 1;
    PCFG1 = 0;
    PCFG0 = 1;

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

void main(void) {
    char adc_num[8];

    Init_Ports();
    Init_ADC_Module();
    Init_LCD();

    Lcd_CmdWrite(ClrScreen);
    Lcd_CmdWrite(FirstLine);
    Message_LCD("ADC: ");

    while (1) {
        read_in();
        update_LEDs();
        sprintf(adc_num, "%04u", (unsigned int)adc_in);
        Lcd_CmdWrite(FirstLine + 5); // Move cursor right after "ADC: ", 5 chars
        Message_LCD(adc_num);
        turn_on_leds_combined(LEDS);
        __delay_ms(100);
    }
}