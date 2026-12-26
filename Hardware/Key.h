#ifndef __KEY_H
#define __KEY_H

#include "headfile.h"
void Key_Init(void);
void Key_pros(void);
void lcd_mode(void);

extern uint8_t play_tick;
extern volatile uint8_t key_tick;
extern uint8_t choose_key;
extern uint8_t time_flag;
extern uint8_t setting_flag;
extern uint8_t setting_choose;
extern uint8_t time_set;
extern uint8_t choice_flag;
extern uint8_t play_flag;
extern uint8_t play_choose;
extern uint8_t play_choice[7];
extern uint8_t miaobiao_flag;
extern uint8_t miaobiao_choose;
extern uint16_t tick_flag;
extern uint8_t led_flag;
extern uint8_t mpu_flag;
extern uint8_t biaoqing_flag;
extern uint8_t shui_flag;

extern uint8_t enter_anim_flag;
extern uint8_t enter_anim_choose;
extern int8_t enter_anim_offset;

#endif
