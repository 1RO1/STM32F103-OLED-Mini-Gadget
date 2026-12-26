#include "headfile.h"

int main(void)
{

	program_init();
	MyRTC_SetTime();

	while (1)
	{
		OLED_Clear();

		main_pros();
		OLED_Update();
	}
}
