#include <LPC21xx.h>
#include "uart.h"
#include "config.h"

void UART_Init(void)
{
    unsigned int divisor;

    /* P0.0 = TXD0, P0.1 = RXD0. */
    PINSEL0 &= ~0x0FUL;
    PINSEL0 |=  0x05UL;

    divisor = (unsigned int)(PCLK_HZ / (16UL * UART_BAUD));

    U0LCR = 0x83;  /* DLAB=1, 8 data bits, 1 stop bit, no parity. */
    U0DLL = divisor & 0xFFU;
    U0DLM = (divisor >> 8) & 0xFFU;
    U0LCR = 0x03;  /* DLAB=0. */
}

void UART_Tx(char ch)
{
    while ((U0LSR & 0x20) == 0);
    U0THR = ch;
}

char UART_Rx(void)
{
    while ((U0LSR & 0x01) == 0);
    return (char)U0RBR;
}

int UART_CharAvailable(void)
{
    return ((U0LSR & 0x01) != 0);
}

void UART_String(const char *str)
{
    while (*str)
        UART_Tx(*str++);
}

void UART_SendNumber(unsigned int num)
{
    if (num >= 100U)
        UART_Tx((char)('0' + (num / 100U)));

    if (num >= 10U)
        UART_Tx((char)('0' + ((num / 10U) % 10U)));

    UART_Tx((char)('0' + (num % 10U)));
}
