#include "bluetooth.h"
#include "uart.h"

void Bluetooth_Init(void)
{
    UART_Init();
}

void Bluetooth_SendMessage(const char *message)
{
    UART_String(message);
    UART_String("\r\n");
}

int Bluetooth_CommandAvailable(void)
{
    return UART_CharAvailable();
}

char Bluetooth_ReadCommand(void)
{
    return UART_Rx();
}
