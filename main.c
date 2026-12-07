#include <LPC21xx.h>
#include "config.h"
#include "adc.h"
#include "bluetooth.h"
#include "delay.h"
#include "pump.h"
#include "uart.h"

int main(void)
{
    unsigned int raw;
    unsigned int moisture;
    unsigned char automatic_mode = 1;
    unsigned char pump_status = 0;
    char command;

    ADC_Init();
    Bluetooth_Init();
    Pump_Init();

    Bluetooth_SendMessage("Plant Watering System Started");
    Bluetooth_SendMessage("A=Auto, M=Manual, 1=Pump ON, 0=Pump OFF");

    while (1)
    {
        raw = ADC_Read();
        moisture = Moisture_Percentage(raw);

        /* Read one available Bluetooth command without blocking. */
        if (Bluetooth_CommandAvailable())
        {
            command = Bluetooth_ReadCommand();

            if (command == 'A' || command == 'a')
            {
                automatic_mode = 1;
                Bluetooth_SendMessage("Automatic Mode");
            }
            else if (command == 'M' || command == 'm')
            {
                automatic_mode = 0;
                Bluetooth_SendMessage("Manual Mode");
            }
            else if ((command == '1') && (!automatic_mode))
            {
                Pump_ON();
                pump_status = 1;
                Bluetooth_SendMessage("Manual Pump ON");
            }
            else if ((command == '0') && (!automatic_mode))
            {
                Pump_OFF();
                pump_status = 0;
                Bluetooth_SendMessage("Manual Pump OFF");
            }
        }

        if (automatic_mode)
        {
            if ((moisture < DRY_LIMIT) && (!pump_status))
            {
                Pump_ON();
                pump_status = 1;
                Bluetooth_SendMessage("Soil Dry: Pump ON");
            }
            else if ((moisture > WET_LIMIT) && pump_status)
            {
                Pump_OFF();
                pump_status = 0;
                Bluetooth_SendMessage("Soil Wet: Pump OFF");
            }
        }

        UART_String("Moisture: ");
        UART_SendNumber(moisture);
        UART_String("%  ADC: ");
        UART_SendNumber(raw);
        UART_String("\r\n");

        delay_ms(1000);
    }
}
