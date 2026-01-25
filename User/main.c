#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "DHT22.h"
#include "serial.h"
#include "MyRTC.h"

uint16_t Temp,Hum;

int main(void)
{
	
	Serial_Init();
	MyRTC_Init();
	Serial_Printf("start testing...\r\n");
	
	
	BKP_WriteBackupRegister(BKP_DR1,0x0000);		//抹去RTC初始化位
	MyRTC_Time[0] = 2025;MyRTC_Time[1] = 11;MyRTC_Time[2] = 18;
	MyRTC_Time[3] = 12;MyRTC_Time[4] = 55;MyRTC_Time[5] = 59;
	MyRTC_SetTime();
	
	while(1)
	{
		DHT22_GetData(&Temp, &Hum);
		Serial_Printf("T:%.2f,H:%.2f,L:%ld",(double)Temp / 10,(double)Hum / 10,RTC_GetCounter() + 8 * 60 * 60);
		Delay_ms(2500);
	}
	
}

