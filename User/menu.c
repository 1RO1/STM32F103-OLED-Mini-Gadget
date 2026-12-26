#include "menu.h"

void program_init(void)
{
	OLED_Init();
	MyRTC_Init();
	Timer_Init();
	Key_Init();
	LED_Init();
	MPU6050_Init();
	MyI2C_Init();
}

void time_read_init(void)
{
	MyRTC_ReadTime();

	char text[20];
	sprintf(text,"%02d:%02d:%02d",MyRTC_Time[3],MyRTC_Time[4],MyRTC_Time[5]);
	OLED_ShowString(16,16,text,OLED_12X24);

	sprintf(text,"%04d:%02d:%02d",MyRTC_Time[0],MyRTC_Time[1],MyRTC_Time[2]);
	OLED_ShowString(0,0,text,OLED_6X8);

	OLED_ShowString(0,48,"菜单",OLED_8X16);
	OLED_ReverseArea(0,48,32,16);
	OLED_ShowString(96,48,"设置",OLED_8X16);

	if(choose_key==1)
	{
	OLED_ReverseArea(0,48,32,16);
	OLED_ReverseArea(96,48,32,16);
	}

}

void main_pros(void)
{
	Key_pros();
	lcd_mode();
}
