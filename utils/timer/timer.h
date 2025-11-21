#ifndef __TIMER0_H_
#define __TIMER0_H_
#include "type_def.h"
typedef void (*Task_Timer_0_callback)(void);
void Timer0_init();
void Timer0_init_0_1ms();
void Timer0_restart();
void Timer0_restart_0_1ms();
int8_t add_task_timer_0(uint16_t period, Task_Timer_0_callback task_callback, int16_t run_times);
void remove_task_timer_0(uint8_t task_id);
void Timer1_init();
void Timer1_restart();
#endif