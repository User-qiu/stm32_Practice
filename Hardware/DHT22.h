#ifndef _DHT22_H_
#define _DHT22_H_


#include "stm32f10x.h"
#include "Delay.h"

//定义使用的端口
#define DHT22_PIN GPIO_Pin_12

#define DHT22_Delay_us(x) Delay_us(x)


void DHT22_Pin_Output(void);
void DHT22_Pin_Input(void);

void DHT22_ONE_WIRE_Start(void);
void DHT22_ONE_WIRE_Response(void);

uint8_t DHT22_ReadByteData(void);
void DHT22_GetData(uint16_t *Temp,uint16_t *Hum);


#endif
