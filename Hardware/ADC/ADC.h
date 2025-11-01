#ifndef __ADC_H_
#define __ADC_H_


//ADC1 PA0引脚 ADC初始化
void My_ADC_Init(void);

//DMA转运出来的ADC转换出来的数据
extern uint16_t ADC_Value;

#endif
