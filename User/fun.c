#include "fun.h"

uint16_t temp;
uint8_t hour_tick,minu_tick,sec_tick;

void play_plat(void)
{

	if(temp < 48 * play_choose) temp += 4;
	else if(temp > 48 * play_choose) temp -= 4;

	int y_offset = enter_anim_offset;

	OLED_ShowImage(40, 8 + y_offset, 48, 48, frame);

	for(uint8_t i = 0; i < 7; i++)
	{
		int x = 48 + 48 * i - temp;
		int y = 16 + y_offset;
		OLED_ShowImage(x, y, 32, 32, Menu_photo[i]);
	}

	if(enter_anim_flag)
	{

		if(enter_anim_offset > -32) enter_anim_offset -= 2;
		else
		{

			play_choice[enter_anim_choose] = 1;
			play_flag = 0;
			setting_flag = 0;
			time_flag = 0;

			enter_anim_flag = 0;
			enter_anim_offset = 0;
		}
	}
}

void miaobiao_plat(void)
{
		OLED_ShowImage(0,0,16,16,Return);

		char text[20];
		sprintf(text,"%02d:%02d:%02d",hour_tick,minu_tick,sec_tick);
		OLED_ShowString(16,16,text,OLED_12X24);

		OLED_ShowString(0,48,"开始",OLED_8X16);
		OLED_ShowString(48,48,"停止",OLED_8X16);
		OLED_ShowString(96,48,"清除",OLED_8X16);

		if(!miaobiao_choose)		OLED_ReverseArea(48*miaobiao_choose,0,16,16);
		else	OLED_ReverseArea(48*(miaobiao_choose-1),48,32,16);
}

void LED_plat(void)
{
		OLED_ShowImage(0,0,16,16,Return);
		OLED_Printf(28,32,OLED_12X24,"OFF ON");
		if(led_flag==1)	OLED_ReverseArea(0,0,16,16);
		else	if(led_flag==2)	OLED_ReverseArea(28,32,36,24);
		else	if(led_flag==3)	OLED_ReverseArea(76,32,24,24);
}

int16_t ax,ay,az,gx,gy,gz;
float roll_g,pitch_g,yaw_g;
float roll_a,pitch_a;
float Roll,Pitch,Yaw;
float a=0.9;
float Delta_t=0.005;
double pi=3.1415927;

void MPU6050_Calculation(void)
{
	Delay_ms(5);
	MPU6050_GetData(&ax,&ay,&az,&gx,&gy,&gz);

	roll_g  = Roll  + gx * Delta_t;
	pitch_g = Pitch + gy * Delta_t;
	yaw_g   = Yaw   + gz * Delta_t;

	pitch_a = atan2(-ax, az) * 180 / pi;
	roll_a  = atan2( ay, az) * 180 / pi;

	Roll  = a * roll_g  + (1 - a) * roll_a;
	Pitch = a * pitch_g + (1 - a) * pitch_a;
	Yaw   = yaw_g;
}

void Show_MPU6050_UI(void)
{
	OLED_ShowImage(0,0,16,16,Return);
	OLED_Printf(0,16,OLED_8X16,"Roll: %.2f",Roll);
	OLED_Printf(0,32,OLED_8X16,"Pitch:%.2f",Pitch);
	OLED_Printf(0,48,OLED_8X16,"Yaw:  %.2f",Yaw);
	OLED_ReverseArea(0,0,16,16);
}

void biaoqing_plat(void)
{
		OLED_ShowImage(16,8,48,24,eyebrow[0]);
		OLED_ShowImage(64,8,48,24,eyebrow[1]);
		OLED_ShowImage(40,32,48,24,mouth);
}

void Show_Gradienter_UI(void)
{
	MPU6050_Calculation();
	float dx = -Roll;
	float dy = Pitch;
	if (dx > 24.0f) dx = 24.0f;
	if (dx < -24.0f) dx = -24.0f;
	if (dy > 24.0f) dy = 24.0f;
	if (dy < -24.0f) dy = -24.0f;
	OLED_DrawCircle(64,32,30,0);
	OLED_DrawCircle((int16_t)(64 + dx),(int16_t)(32 + dy),4,1);
}
