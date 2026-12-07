#include <LPC21xx.h>
#include "adc.h"
#include "config.h"

/* P0.28 is AD0.1 on LPC2129. */
void ADC_Init(void)
{
    PINSEL1 &= ~(3UL << 24);
    PINSEL1 |=  (1UL << 24);

    /* Select channel AD0.1, configure CLKDIV, and power up ADC. */
    AD0CR = (1UL << 1) | (4UL << 8) | (1UL << 21);
}

unsigned int ADC_Read(void)
{
    unsigned int result;

    AD0CR &= ~(7UL << 24);
    AD0CR |=  (1UL << 24);  /* Start conversion now. */

    while ((AD0GDR & (1UL << 31)) == 0);

    result = (AD0GDR >> 6) & 0x3FFUL;

    AD0CR &= ~(7UL << 24);
    return result;
}

/*
 * Assumption: dry soil produces a higher ADC count than wet soil.
 * DRY_RAW and WET_RAW must be measured and must not be equal.
 */
unsigned int Moisture_Percentage(unsigned int raw)
{
    long value;

    if (DRY_RAW == WET_RAW)
        return 0;

    value = ((long)DRY_RAW - (long)raw) * 100L;
    value /= ((long)DRY_RAW - (long)WET_RAW);

    if (value < 0)
        value = 0;
    if (value > 100)
        value = 100;

    return (unsigned int)value;
}
