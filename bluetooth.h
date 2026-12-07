#ifndef BLUETOOTH_H
#define BLUETOOTH_H

void Bluetooth_Init(void);
void Bluetooth_SendMessage(const char *message);
int Bluetooth_CommandAvailable(void);
char Bluetooth_ReadCommand(void);

#endif
