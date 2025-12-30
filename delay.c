#include "delay.h"

/*
 * Simple software delay
 * Approximate delay based on loop count
 * (CPU dependent – suitable for lab projects)
 */
void delay_ms(int ms)
{
    int i;
    for (i = 0; i < ms * 6000; i++);
}
