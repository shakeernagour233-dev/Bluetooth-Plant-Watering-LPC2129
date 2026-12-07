#ifndef UART_H
#define UART_H

void UART_Init(void);
void UART_Tx(char ch);
char UART_Rx(void);
void UART_String(const char *str);
void UART_SendNumber(unsigned int num);
int UART_CharAvailable(void);

#endif
