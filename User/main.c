#include "stm32f10x.h"                  // Device header
#include "Serial.h"
#include "OLED.h"
#include "ADC.h"
#include "Filter.h"

//均值滤波
Mid_avg_filter_Struct mid = {0};

//中值滤波
low_pass_filter_t filter;

//我的仿制卡尔曼滤波
Q_Kalman_Filter_t Q_Kalman_Filter_Struct;

int main(void)
{
	
	OLED_Init();
	Serial_Init();
	My_ADC_Init();
	
	
	OLED_Clear();
	OLED_ShowString(1,1,"ADC = ",OLED_8X16);

	//未处理值
	float ADC_Value_Unhandle = 0;

	//均值滤波
	float Mid_Filter = 0;

	//低通滤波
	float Low_pass_filter = 0;
	Filter_Init_lowPass_alpha(&filter, 0.005f, 5);

	//我的仿制卡尔曼滤波
	float Q_Kalman_Filter = 0;
	Q_Kalman_Filter_Init(&Q_Kalman_Filter_Struct, 0.05f, 1.0f, 1.0f, 1.0f);

	

	while(1)
	{
		//原始值
		ADC_Value_Unhandle = (float)ADC_Value / 4096.0f * 3.3f;

		//均值滤波
		Mid_Filter =  Mid_avg_filter(&mid, ADC_Value_Unhandle);

		//低通滤波
		Low_pass_filter = Filter_Low_pass_filter(&filter, ADC_Value_Unhandle);

		//我的仿制卡尔曼滤波
		Q_Kalman_Filter = Q_Kalman_Filter_Calc(&Q_Kalman_Filter_Struct, ADC_Value_Unhandle);



		OLED_ShowFloatNum(50 , 1, ADC_Value_Unhandle, 3, 3, OLED_8X16);
		OLED_Update();

		
		Serial_Printf("%.3f, %.3f, %.3f, %.3f\n", ADC_Value_Unhandle, Mid_Filter, Low_pass_filter, Q_Kalman_Filter);

	}
	
}

