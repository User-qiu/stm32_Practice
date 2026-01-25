#include "DHT22.h"


/**
* @brief:设置为输出模式
*/
void DHT22_Pin_Output()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = DHT22_PIN;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}


/**
* @brief:设置为输入模式
*/
void DHT22_Pin_Intput()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = DHT22_PIN;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}


/**
* @brief:起始位
*/
void DHT22_ONE_WIRE_Start(void)
{
	DHT22_Pin_Output();
	GPIO_WriteBit(GPIOB,DHT22_PIN,Bit_RESET);
	DHT22_Delay_us(1000);
	GPIO_WriteBit(GPIOB,DHT22_PIN,Bit_SET);
	DHT22_Delay_us(30);
	DHT22_Pin_Intput();
}

/**
* @brief:回应
*/
void DHT22_ONE_WIRE_Response(void)
{
	DHT22_Delay_us(40);
	//判断是否为低电平
	if(GPIO_ReadInputDataBit(GPIOB,DHT22_PIN) == Bit_RESET)
	{
		DHT22_Delay_us(80);
		//判断是否为高电平
		if(GPIO_ReadInputDataBit(GPIOB,DHT22_PIN) == Bit_SET)
		{
			//传感器回应信号
		}
		//等待高电平结束
		while(GPIO_ReadInputDataBit(GPIOB,DHT22_PIN) == Bit_SET);	
	}
}

/**
* @brief:读取一个字节的数据
*/
uint8_t DHT22_ReadByteData(void)
{
	uint8_t i,j;
	for(j = 0;j < 8; j++)
	{
		//等待低电平结束，低电平代表1bit开始
		while(GPIO_ReadInputDataBit(GPIOB,DHT22_PIN) == Bit_RESET); 
		//延时50us后若是低电平则代表数据是0,反之为1
		DHT22_Delay_us(50);
		if(GPIO_ReadInputDataBit(GPIOB,DHT22_PIN) == 0)
		{ 
            //读出0
			i &= ~(1 << (7 - j));
		}
		else
		{ //读出 1
			i |= ( 1 << (7 - j));
		}
		//变为低电平时退出循环，开始下一bit的数据接收
		while(GPIO_ReadInputDataBit(GPIOB,DHT22_PIN)); 
	}
	return i;
}

/**
* @brief:获取温湿度数据
*/
void DHT22_GetData(uint16_t *Temp,uint16_t *Hum)
{
	uint8_t Hum_byte1,Hum_byte2,Temp_byte1,Temp_byte2;
	uint8_t Sum,check_Sum;
	
	DHT22_ONE_WIRE_Start();
	DHT22_ONE_WIRE_Response();
	
    //32位，先读湿度的高低位，再读温度的高低位，最后读取校验值
	Hum_byte1 = DHT22_ReadByteData();
	Hum_byte2 = DHT22_ReadByteData();
	Temp_byte1 = DHT22_ReadByteData();
	Temp_byte2 = DHT22_ReadByteData();
	Sum = DHT22_ReadByteData();
 
	//校验返回的结果
	check_Sum = (uint8_t)(Hum_byte1 + Hum_byte2 + Temp_byte1 + Temp_byte2);
	
	//如果校验的结果正确
	if(Sum == check_Sum)
	{
		*Temp = (Temp_byte1 << 8) | Temp_byte2;
		*Hum = (Hum_byte1 << 8) | Hum_byte2;
	}

}



