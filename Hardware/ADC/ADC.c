#include "stm32f10x.h"                  // Device header

//负责存储DMA转运出来的ADC转换出来的数据
uint16_t ADC_Value;


void My_ADC_Init(void)
{
	/*打开ADC和GPIO口时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	//配置ADC时钟
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	/*配置GPIO口*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;	//模拟输入模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	/*使用DMA转运数据*/
	//通道选择与配置
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
	
	
	/*初始化ADC*/
	ADC_InitTypeDef ADC_InitStruct;
	ADC_InitStruct.ADC_Mode = ADC_Mode_Independent;	                     //ADC工作方式
	ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;	                //数据对齐方式
	ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//ADC触发方式
	ADC_InitStruct.ADC_ContinuousConvMode = ENABLE;	                    //是否连续转换
	ADC_InitStruct.ADC_ScanConvMode = DISABLE;	                        //是否扫描模式
	ADC_InitStruct.ADC_NbrOfChannel = 1;	                            //通道数目，这个是指定在扫描模式下，总共会用到几个通道
	ADC_Init(ADC1,&ADC_InitStruct);
	
	//中断和看门狗
	
	/*<-----------------加入DMA转运------------------------------------>*/
	
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);//DMA是AHB总线的设备，所以要用AHB开启时钟的函数
	
	/*DMA初始化*/
	DMA_InitTypeDef DMA_InitStructure;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;	            //外设站点的起始地址
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;	//外设站点的数据宽度
	DMA_InitStructure.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;	    //外设站点是否自增
	DMA_InitStructure.DMA_MemoryBaseAddr     = (uint32_t)&ADC_Value;	        //存储器站点的起始地址
	DMA_InitStructure.DMA_MemoryDataSize     = DMA_MemoryDataSize_HalfWord;	    //存储器站点的数据宽度
	DMA_InitStructure.DMA_MemoryInc          = DMA_MemoryInc_Disable;	        //存储器站点是否自增
	DMA_InitStructure.DMA_DIR                = DMA_DIR_PeripheralSRC;	        //DIR(Direction)，传输方向
	DMA_InitStructure.DMA_BufferSize         = 1;	                            //BufferSize，缓存区大小，其实就是传输计数器
	DMA_InitStructure.DMA_Mode               = DMA_Mode_Circular;	            //Mode，传输模式，其实就是是否使用自动重装
	DMA_InitStructure.DMA_M2M                = DMA_M2M_Disable;             	//M2M，选择是否软件触发
	DMA_InitStructure.DMA_Priority           = DMA_Priority_Medium;	            //Priority，优先级，这个按照参数要求，给一个优先级就行了
	DMA_Init(DMA1_Channel1,&DMA_InitStructure);
	
	/*DMA使能*/
	DMA_Cmd(DMA1_Channel1,ENABLE);
	
	/*<-----------------DMA转运部分完成------------------------------------>*/
	
	//开启ADC到DMA的触发通道
	ADC_DMACmd(ADC1,ENABLE);	//DMACmd，这个是用于开启DMA输出信号的
	
	
	//使能ADC
	ADC_Cmd(ADC1,ENABLE);
	
	/*开启之后对ADC校准*/
	ADC_ResetCalibration(ADC1);//启动复位校准
	while(ADC_GetResetCalibrationStatus(ADC1) == SET);	//等待ADC复位校准完成
	ADC_StartCalibration(ADC1);	//启动开始校准
	while(ADC_GetCalibrationStatus(ADC1) == SET);	//等待校准完成
	
	
	/*当ADC触发之后，ADC连续转换，DMA循环转运，此处是连续触发ADC，连续DMA转运*/
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);	//软件触发ADC转换
	
}
