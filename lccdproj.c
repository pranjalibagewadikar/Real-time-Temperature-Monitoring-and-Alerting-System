#include "lcdproj_define.h"
#include "lcdproj.h"
#include <stdio.h>

// --------------------------------------
// Simple delay (C90 compatible)
// --------------------------------------
void lcd_delay (int ms)
{
    int i;
    for(i = 0; i < ms * 6000; i++);
}

// --------------------------------------
// Generate Enable pulse
// --------------------------------------
void lcd_pulse(void)
{
    LCD_SET = LCD_EN;   // EN = 1
    lcd_delay(10);
    LCD_CLR = LCD_EN;   // EN = 0
	  lcd_delay(10);
}

// --------------------------------------
// Send command to LCD
// --------------------------------------
void lcd_cmd(unsigned char cmd) {
    LCD_CLR = LCD_RS;           // Command mode
    LCD_CLR = LCD_RW;           
    
    LCD_CLR = LCD_DATA_PINS;    // Clear only P0.8-P0.15
    LCD_SET = ((unsigned int)cmd << 8); // Set new command bits
    
    lcd_pulse();
}

void lcd_data(unsigned char data) {
    LCD_SET = LCD_RS;           // Data mode
    LCD_CLR = LCD_RW;
    
    LCD_CLR = LCD_DATA_PINS;    // Clear only P0.8-P0.15
    LCD_SET = ((unsigned int)data << 8); // Set new data bits
    
    lcd_pulse();
}
// --------------------------------------
// Send single character
// --------------------------------------
void lcd_char(unsigned char data)
{
    LCD_SET = LCD_RS;        // RS = 1 ? Data
    LCD_CLR = LCD_RW;        // RW = 0 ? Write

    LCD_CLR = LCD_DATA_PINS;
    LCD_SET = ((unsigned int)data << 8);

    lcd_pulse();
    lcd_delay(2);
}

// --------------------------------------
// Send full string
// --------------------------------------
void lcd_str(char *str)
{
    while(*str)
    {
        lcd_char(*str++);
    }
}

// --------------------------------------
// Print integer
// --------------------------------------
void lcd_int(int num)
{
    char buffer[12];
    sprintf(buffer, "%d", num);
    lcd_str(buffer);
}

// --------------------------------------
// Print float (2 decimal places)
// --------------------------------------
void lcd_float(float num)
{
    char buffer[16];
    sprintf(buffer, "%.2f", num);
    lcd_str(buffer);
}

// --------------------------------------
// LCD Initialization for 8-bit mode
// --------------------------------------
void lcd_init(void)
{
    // Set pins as output
    LCD_DIR |= LCD_DATA_PINS | LCD_RS | LCD_RW | LCD_EN;

    lcd_delay(50);

    lcd_cmd(LCD_8BIT_2LINE);     // 8-bit, 2-line, 5x7 font
    lcd_delay(5);
	  lcd_cmd(LCD_DISPLAY_ON);     // Display ON, cursor OFF
	  lcd_cmd(LCD_ENTRY_MODE);     // Auto increment cursor
    lcd_cmd(LCD_CLEAR);          // Clear LCD
    lcd_delay(5);
}

void lcd_clear(void)
{
    lcd_cmd(0x01);
		lcd_cmd(0x80);
}

void LCD_Custom_Char (unsigned char loc, unsigned char *msg)
{
	unsigned char i;

	// LCD supports only 8 user-defined characters (indexes: 0-7)
	if (loc < 8)
	{
		// Set CGRAM address starting point (each char occupies 8 bytes)
		lcd_cmd(0x40 + (loc * 8));

		// Write 8 bytes data to form the pixel pattern
		for (i = 0; i < 8; i++)
			lcd_data(msg[i]);
	}
}
