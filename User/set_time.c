#include "set_time.h"

void setting_init(void)
{
	OLED_ShowImage(0,0,16,16,Return);

	if(choice_flag)
	{
				if(setting_choose<=3)
				{
					OLED_Printf(0,16,OLED_8X16,"年:%04d",MyRTC_Time[0]);
					OLED_Printf(0,32,OLED_8X16,"月:%02d",MyRTC_Time[1]);
					OLED_Printf(0,48,OLED_8X16,"日:%02d",MyRTC_Time[2]);

					if(!time_set)
					{
					uint8_t temp=16*setting_choose;
					OLED_ReverseArea(0,temp,16,16);
					}
					else
					{
					uint8_t temp=16*time_set;
					if(time_set==1)		OLED_ReverseArea(24,temp,32,16);
					else	OLED_ReverseArea(24,temp,16,16);
					}
				}
				else if(setting_choose>3&&setting_choose<=6)
				{
					OLED_Printf(0,16,OLED_8X16,"时:%02d",MyRTC_Time[3]);
					OLED_Printf(0,32,OLED_8X16,"分:%02d",MyRTC_Time[4]);
					OLED_Printf(0,48,OLED_8X16,"秒:%02d",MyRTC_Time[5]);

					if(!time_set)
					{
					uint8_t temp=16*setting_choose-48;
					OLED_ReverseArea(0,temp,16,16);
					}
					else
					{
					uint8_t temp=16*time_set-48;
					OLED_ReverseArea(24,temp,16,16);
					}
				}
	}
	else
	{
		OLED_Printf(0,16,OLED_8X16,"日期时间设置");
		if(!setting_choose)		OLED_ReverseArea(0,0,16,16);
		else	OLED_ReverseArea(0,16,96,16);

	}

}
