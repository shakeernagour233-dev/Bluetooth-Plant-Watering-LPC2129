#ifndef ADC_H
#define ADC_H

void ADC_Init(void);
unsigned int ADC_Read(void);
unsigned int Moisture_Percentage(unsigned int raw);

#endif
