#ifndef LCDPROJ_DEFINE_H
#define LCDPROJ_DEFINE_H

#include <lpc214x.h>

// ---------------- LCD PIN MAPPING ----------------
// Data Pins ? P0.8 to P0.15
#define LCD_DATA_PINS   (0xFF << 8)  // 0x0000FF00

// Control pins
#define LCD_RS          (1 << 4)     // P0.4
#define LCD_RW          (1 << 6)     // P0.6
#define LCD_EN          (1 << 5)     // P0.5
//#define LCD_SWITCH      (1 << 2)     // P0.2

// GPIO register shortcuts
#define LCD_DIR         IODIR0
#define LCD_SET         IOSET0
#define LCD_CLR         IOCLR0

// ---------------- LCD COMMANDS ----------------
#define LCD_CLEAR           0x01
#define LCD_HOME            0x02
#define LCD_8BIT_2LINE      0x38
#define LCD_DISPLAY_ON      0x0C
#define LCD_DISPLAY_OFF     0x08
#define LCD_ENTRY_MODE      0x06
#define LCD_CURSOR_ON       0x0E
#define LCD_CURSOR_OFF      0x0C
#define LCD_SHIFT_LEFT      0x18
#define LCD_SHIFT_RIGHT     0x1C
#define LCD_LINE2           0xC0

#endif
