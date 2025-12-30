#ifndef KEYPAD_H
#define KEYPAD_H
//------------------KEYPAD PINS------------------
#define col1				(1<<16)
#define col2				(1<<17)
#define col3				(1<<18)
#define col4				(1<<19)
#define row1				(1<<20)
#define row2				(1<<21)
#define row3				(1<<22)
#define row4				(1<<23)
void keypad_delay(void);
unsigned char keypad(void);
int multi_digit(void);
void Keypad_ReadString(char *buf, int max_len);
#endif
