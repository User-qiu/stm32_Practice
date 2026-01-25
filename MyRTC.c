#include "stm32f10x.h"                  // Device header
#include <MyRTC.h>
#include <time.h>

//存储年月日、时分秒
//在c语言中十进制数前面，千万不要随意补0
uint16_t MyRTC_Time[] = {2025,4,17,17,38,10};




//这里LSE无法起振导致程序卡死在初始化函数中
//已将初始化函数替换为下述代码，使用LSI当作RTCCLK
//LSI无法由备用电源供电，故主电源掉电时，RTC走时会暂停


void MyRTC_Init(void)
{
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE);
	
	PWR_BackupAccessCmd(ENABLE);
	
	/*此处外部低速晶振无法打开*/
	
	
	//打开低速外部晶振
	//RCC_LSEConfig(RCC_LSE_ON);
	//等待LSE启动完成
	//while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) != SET);
	
	
	
	//打开低速内部晶振
	RCC_LSICmd(ENABLE);
	while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) != SET);
	
	
	//选择RTC时钟源
	RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
	//使能时钟
	RCC_RTCCLKCmd(ENABLE);
	
	//等待同步
	RTC_WaitForSynchro();
	//等待上次操作完成
	RTC_WaitForLastTask();

	

	//配置预分频器
	RTC_SetPrescaler(40000-1);
	RTC_WaitForLastTask();

	if(BKP_ReadBackupRegister(BKP_DR1) != 0xA5A5)
	{


		//配置时间
		//RTC_SetCounter(0);
		//RTC_WaitForSynchro();						//设置时间，调用此函数，全局数组里时间值刷新到RTC硬件电路
		
		//设置默认时间
		MyRTC_SetTime();

		//设置已设置时钟标志位
		BKP_WriteBackupRegister(BKP_DR1,0xA5A5);
	}		
	else
	{
		//RTC_WaitForSynchro();								//等待同步
		//RTC_WaitForLastTask();	
	}
}


//把数组的时间设置为秒数
void MyRTC_SetTime(void)
{
	/*定义秒计数器和日期时间的变量*/
	time_t time_cnt;
	struct tm time_data;
	
	/*写入结构体*/
	time_data.tm_year = MyRTC_Time[0] - 1900;	//减去偏移
	time_data.tm_mon = MyRTC_Time[1] - 1;		//减去偏移
	time_data.tm_mday = MyRTC_Time[2];
	time_data.tm_hour = MyRTC_Time[3];
	time_data.tm_min = MyRTC_Time[4];
	time_data.tm_sec = MyRTC_Time[5];
	
	/*转换为秒计数并写入RTC*/
	time_cnt = mktime(&time_data) - 8 * 60 * 60;//减去东八区的时差
	RTC_SetCounter(time_cnt);
	RTC_WaitForLastTask();						//等待操作完成
}


//读出秒计数器的值转化为时间
void MyRTC_ReadTime(void)
{
	
	/*定义秒计数器和日期时间的变量*/
	time_t time_cnt;
	struct tm time_data;
	
	
	/*读出秒计数器并转化为时间结构体*/
	time_cnt = RTC_GetCounter() + 8 * 60 * 60;	//加上东八区的时差
	time_data = *localtime(&time_cnt);
	
	/*写入时间*/
	MyRTC_Time[0] = time_data.tm_year + 1900;	//加上偏移
	MyRTC_Time[1] = time_data.tm_mon + 1;		//加上偏移
	MyRTC_Time[2] = time_data.tm_mday;
	MyRTC_Time[3] = time_data.tm_hour;
	MyRTC_Time[4] = time_data.tm_min;
	MyRTC_Time[5] = time_data.tm_sec;
	
}
