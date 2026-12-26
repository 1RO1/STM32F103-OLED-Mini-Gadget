#include "Key.h"

volatile uint8_t key_tick;
uint8_t play_tick;
void Key_Init(void)
{

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIOA_InitStructure;
	GPIOA_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIOA_InitStructure.GPIO_Pin = GPIO_Pin_4 |GPIO_Pin_6;
	GPIOA_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIOA_InitStructure);
}

uint8_t b1_data,b1_last=1,b2_data,b2_last=1,b3_data,b3_last=1;
uint8_t choose_key;
uint8_t setting_flag;
uint8_t setting_choose;
uint8_t time_flag=1;
uint8_t time_set;
uint8_t choice_flag;
uint8_t play_flag;
uint8_t play_choose;
uint8_t play_choice[7];
uint8_t miaobiao_flag;
uint8_t miaobiao_choose;
uint16_t tick_flag;
uint8_t led_flag;
uint8_t mpu_flag;
uint8_t biaoqing_flag;
uint8_t shui_flag;

typedef enum
{
	state_time=0,
	state_setting,
	state_menu,
	state_tick,
	state_led,
	state_mpu6050,
	state_biaoqing,
	state_shuipingyi,
}State_t;

static State_t state=state_time;

uint8_t enter_anim_flag = 0;
uint8_t enter_anim_choose = 0;
int8_t enter_anim_offset = 0;

void Key_pros(void)
{
	static uint8_t key_quit = 0;
	if((uint8_t)(key_tick - key_quit) < 20)	return;
	key_quit=key_tick;

	b1_data=GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1);
	b2_data=GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6);
	b3_data=GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4);

	if(time_flag)
	{
		if(b1_data&&!b1_last)			choose_key^=1;

		if(b2_data&&!b2_last)			choose_key^=1;

		if(b3_data&&!b3_last&&choose_key)
		{
			play_flag=0;
			setting_flag=1;
			time_flag=0;
		}

		else	if(b3_data&&!b3_last&&!choose_key)
		{
			play_flag=1;
			setting_flag=0;
			time_flag=0;
		}
	}

	else if(setting_flag)
	{
		if(choice_flag)
		{
				if(!time_set)
				{
					if(b1_data&&!b1_last)
					{
						setting_choose++;
						if(setting_choose>6)	setting_choose=0;
					}

					if(b2_data&&!b2_last)
					{
						setting_choose--;
						if(setting_choose>6)	setting_choose=6;
					}
				}

				else
				{
					if(b1_data&&!b1_last)
					{
						MyRTC_Time[time_set-1]++;
						if(MyRTC_Time[1]>12)		MyRTC_Time[1]=1;
						if(MyRTC_Time[2]>31)		MyRTC_Time[2]=1;
						if(MyRTC_Time[3]>23)		MyRTC_Time[3]=0;
						if(MyRTC_Time[4]>59)		MyRTC_Time[4]=0;
						if(MyRTC_Time[5]>59)		MyRTC_Time[5]=0;
					}

					if(b2_data&&!b2_last)
					{
						MyRTC_Time[time_set-1]--;
						if(MyRTC_Time[1]<1)		MyRTC_Time[1]=12;
						if(MyRTC_Time[2]<1)		MyRTC_Time[2]=31;
						if(MyRTC_Time[3]>23)		MyRTC_Time[3]=23;
						if(MyRTC_Time[4]>59)		MyRTC_Time[4]=59;
						if(MyRTC_Time[5]>59)		MyRTC_Time[5]=59;
					}
				}

				if(b3_data&&!b3_last&&setting_choose&&!time_set)
				{
						time_set=setting_choose;
				}

				else if(b3_data&&!b3_last&&time_set)
				{
						setting_choose=time_set;
						time_set=0;
				}

				else	if(b3_data&&!b3_last&&!setting_choose)
				{
					choice_flag=0;
				}
		}
		else
		{
				if(b1_data&&!b1_last)
				{
					setting_choose++;
					if(setting_choose>1)	setting_choose=0;
				}

				if(b2_data&&!b2_last)
				{
					setting_choose--;
					if(setting_choose>1)	setting_choose=1;
				}
				if(b3_data&&!b3_last&&setting_choose)
				{
						choice_flag=1;
						setting_choose=1;
				}
				else	if(b3_data&&!b3_last&&!setting_choose)
				{
					time_flag=1;
					setting_flag=0;
					MyRTC_SetTime();
				}
		}
	}

	else if(play_flag)
	{

			if(!enter_anim_flag)
			{
				if(b1_data&&!b1_last)
				{
					play_choose++;
					if(play_choose>6)	play_choose=0;
				}

				if(b2_data&&!b2_last)
				{
					play_choose--;
					if(play_choose>6)	play_choose=6;
				}

				if(b3_data&&!b3_last&&play_choose)
				{
					enter_anim_flag = 1;
					enter_anim_choose = play_choose;
					enter_anim_offset = 0;

				}

				else	if(b3_data&&!b3_last&&!play_choose)
				{
					play_flag=0;
					setting_flag=0;
					time_flag=1;
				}
			}
		}

	else if(miaobiao_flag)
	{
		if(b1_data&&!b1_last)
		{
			miaobiao_choose++;
			if(miaobiao_choose>3)	miaobiao_choose=0;
		}

		if(b2_data&&!b2_last)
		{
			miaobiao_choose--;
			if(miaobiao_choose>3)	miaobiao_choose=3;
		}

		if(b3_data&&!b3_last&&miaobiao_choose)
		{
			if(miaobiao_choose==1)	tick_flag=1;
			else	if(miaobiao_choose==2)	tick_flag=0;
			else	if(miaobiao_choose==3)
			{
				hour_tick=0;
				minu_tick=0;
				sec_tick=0;
			}
		}

		if(b3_data&&!b3_last&&!miaobiao_choose)
		{
			play_choice[1]=0;
			miaobiao_flag=0;
			play_flag=1;
			setting_flag=0;
			time_flag=0;
			miaobiao_choose=0;
			tick_flag=0;
			hour_tick=0;
			minu_tick=0;
			sec_tick=0;
		}

	}

	else if(led_flag)
	{
		if(b1_data&&!b1_last)
		{
			led_flag++;
			if(led_flag>3)	led_flag=1;
		}

		if(b2_data&&!b2_last)
		{
			led_flag--;
			if(led_flag<1)	led_flag=3;
		}

		if(b3_data&&!b3_last&&led_flag!=1)
		{
			if(led_flag==2)		LED1_OFF();
			else if(led_flag==3)		LED1_ON();
		}

		else	if(b3_data&&!b3_last&&led_flag==1)
		{
			led_flag=0;
			play_flag=1;
			setting_flag=0;
			time_flag=0;
			play_choice[3]=0;
		}
	}
	else if(mpu_flag)
	{

		if(b3_data&&!b3_last&&mpu_flag)
		{
			mpu_flag=0;
			play_flag=1;
			setting_flag=0;
			time_flag=0;
			play_choice[2]=0;
		}

	}

	else if(biaoqing_flag)
	{
		if(b3_data&&!b3_last&&biaoqing_flag)
		{
			biaoqing_flag=0;
			play_flag=1;
			setting_flag=0;
			time_flag=0;
			play_choice[5]=0;
		}
	}
	else if(shui_flag)
	{
		if(b3_data&&!b3_last&&shui_flag)
		{
			shui_flag=0;
			play_flag=1;
			setting_flag=0;
			time_flag=0;
			play_choice[4]=0;
		}
	}
	b1_last=b1_data;
	b2_last=b2_data;
	b3_last=b3_data;
}

void lcd_mode(void)
{
	if(setting_flag)
	{
		setting_init();
	}
	else if(time_flag)
	{
		time_read_init();
	}
	else if(play_flag)
	{
		play_plat();
	}
	else if(miaobiao_flag)
	{
		miaobiao_plat();
	}
	else if(led_flag)
	{
		LED_plat();
	}
	else if(mpu_flag)
	{
		MPU6050_Calculation();
		Show_MPU6050_UI();
	}
	else if(biaoqing_flag)
	{
		biaoqing_plat();
	}
	else if(shui_flag)
	{
	Show_Gradienter_UI();
	}
	else
	{
		for(int i=0;i<7;i++)
		{
			if(play_choice[i])
			{
				if(i==1)	miaobiao_flag=1;
				else if(i==2)	mpu_flag=1;
				else if(i==3)	led_flag=1;
				else if(i==4)	shui_flag=1;
				else if(i==5)	biaoqing_flag=1;

			}
		}
	}

}
