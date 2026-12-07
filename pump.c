#include <LPC21xx.h>
#include "pump.h"
#include "config.h"

/* Active-LOW relay assumed: LOW = pump ON, HIGH = pump OFF. */
void Pump_Init(void)
{
    IO0DIR |= PUMP_PIN;
    Pump_OFF();
}

void Pump_ON(void)
{
    IO0CLR = PUMP_PIN;
}

void Pump_OFF(void)
{
    IO0SET = PUMP_PIN;
}
