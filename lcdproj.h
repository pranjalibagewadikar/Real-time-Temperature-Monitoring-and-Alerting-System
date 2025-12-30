#ifndef LCDPROJ_H
#define LCDPROJ_H

void lcd_init(void);
void lcd_delay (int ms);
void lcd_cmd(unsigned char cmd);
void lcd_char(unsigned char data);
void lcd_str(char *str);
void lcd_int(int num);
void lcd_float(float num);
void lcd_data(unsigned char data);
void lcd_clear(void);
void LCD_Custom_Char (unsigned char loc, unsigned char *msg);
#endif
