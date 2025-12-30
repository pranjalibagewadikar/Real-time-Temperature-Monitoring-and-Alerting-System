#include <lpc214x.h>
#include "keypad.h"
#include <stdio.h>
#include "lcdproj.h"
#include "lcdproj_define.h"
#include "delay.h"
#include "extint.h"

void keypad_delay(void){
	volatile int x,y;
	for(x=0;x<50;x++){
		for(y=0;y<600;y++);}}
unsigned char keypad(void){
	unsigned char key;
	IODIR1 |= (row1 | row2 | row3 | row4);         // rows output
  IODIR1 &= ~(col1 | col2 | col3 | col4);        // cols input

    // Enable pullups on column inputs
  IOSET1 |= (col1 | col2 | col3 | col4);
	while(1){
		IOCLR1 =row1;
		IOSET1 |=(row2|row3|row4);
		if((IOPIN1 & col1)==0)
		{
			key='1';
			keypad_delay();
			while((IOPIN1 & col1)==0);
			return key;
		}
		else if((IOPIN1 & col2)==0)
		{
			key='2';
			keypad_delay();
			while((IOPIN1 & col2)==0);
			return key;
		}
		else if((IOPIN1 & col3)==0)
		{
			key='3';
			keypad_delay();
			while((IOPIN1 & col3)==0);
			return key;
		}
		else if((IOPIN1 & col4)==0)
			{
				key='4';
				keypad_delay();
				while((IOPIN1 & col4)==0);
				return key;
			}
		IOCLR1 =row2;
		IOSET1 |=(row1|row3|row4);
		if((IOPIN1 & col1)==0)
		{
			key='5';
			keypad_delay();
			while((IOPIN1 & col1)==0);
			return key;
		}
		else if((IOPIN1 & col2)==0)
		{
			key='6';
			keypad_delay();
			while((IOPIN1 & col2)==0);
			return key;
		}
		else if((IOPIN1 & col3)==0)
		{
			key='7';
			keypad_delay();
			while((IOPIN1 & col3)==0);
			return key;
		}
		else if((IOPIN1 & col4)==0)
			{
				key='8';
				keypad_delay();
				while((IOPIN1 & col4)==0);
				return key;
			}
		IOCLR1 =row3;
		IOSET1 |=(row2|row1|row4);
		if((IOPIN1 & col1)==0)
		{
			key='9';
			keypad_delay();
			while((IOPIN1 & col1)==0);
			return key;
		}
		else if((IOPIN1 & col2)==0)
		{
			key='0';
			keypad_delay();
			while((IOPIN1 & col2)==0);
			return key;
		}
		/*else if((IOPIN1 & col3)==0)
		{
			key='*';
			keypad_delay();
			while((IOPIN1 & col3)==0);
			return key;
		}*/
		else if((IOPIN1 & col4)==0)
			{
				key='#';
				keypad_delay();
				while((IOPIN1 & col4)==0);
				return key;
			}
		IOCLR1 =row4;
		IOSET1 |=(row2|row3|row1);
		if((IOPIN1 & col1)==0)
		{
			key='A';
			keypad_delay();
			while((IOPIN1 & col1)==0);
			return key;
		}
		else if((IOPIN1 & col2)==0)
		{
			key='B';
			keypad_delay();
			while((IOPIN1 & col2)==0);
			return key;
		}
		else if((IOPIN1 & col3)==0)
		{
			key='C';
			keypad_delay();
			while((IOPIN1 & col3)==0);
			return key;
		}
		else if((IOPIN1 & col4)==0)
			{
				key='D';
				keypad_delay();
				while((IOPIN1 & col4)==0);
				return key;
			}
}
}
int multi_digit(void){
    char buffer[10];
    int index = 0;
    char key;
    int val;
    int i;

    lcd_cmd(LCD_CLEAR);
    lcd_cmd(0x80); // Start cursor at the beginning of the first line

    while(1)
    {
        key = keypad();

        if(key >= '0' && key <= '9')
        {
            if(index < 9)
            {
                buffer[index++] = key;
                buffer[index] = '\0';
                lcd_data(key);
            }
            continue;
        }

        // --- BACKSPACE LOGIC STARTS HERE ---
        if(key == 'B')      // delete
        {
            if(index > 0)
            {
                index--; // Decrement index first
                buffer[index] = '\0';

                // 1. Calculate the DDRAM address (0x80 for line 1, 0xC0 for line 2)
                //    We are currently on line 1 (0x80), and 'index' is the column.
                //    Position command is 0x80 + index.
                lcd_cmd(0x80 + index); // Move cursor back to the character to be deleted

                // 2. Overwrite the character with a space
                lcd_data(' ');

                // 3. Move cursor back to the space (ready for the next input)
                lcd_cmd(0x80 + index);
            }
            continue;
        }
        // --- BACKSPACE LOGIC ENDS HERE ---

        if(key == '#')      // enter
        {
            break;
        }
    }

    // convert string to integer
    val = 0;
    for(i = 0; i < index; i++)
    {
        val = val * 10 + (buffer[i] - '0');
    }

    return val;
}
void Keypad_ReadString(char *buf, int max_len)
{
    char key;
    int index = 0;

    buf[0] = '\0';

    while (1)
    {
        key = keypad();

        /* ---- DIGIT PRESSED ---- */
        if (key >= '0' && key <= '9')
        {
            if (index < (max_len - 1))
            {
                buf[index++] = key;
                buf[index] = '\0';
								if(!pin)
									lcd_data(key);      // echo on LCD
								else
									lcd_data('*');
						}
        }

        /* ---- CLEAR INPUT (*) ---- */
        else if (key == '*')
        {
            index = 0;
            buf[0] = '\0';

            lcd_cmd(0xC0);
            lcd_str("                ");  // clear row
            lcd_cmd(0xC0);
        }

        /* ---- BACKSPACE (A) ---- */
        else if (key == 'A')
        {
            if (index > 0)
            {
                index--;
                buf[index] = '\0';

                lcd_cmd(0xC0 + index);
                lcd_data(' ');
                lcd_cmd(0xC0 + index);
            }
        }

        /* ---- ENTER (#) ---- */
        else if (key == '#')
        {
            return;   // input complete
        }

        delay_ms(150);   // debounce + user readability
    }
}
