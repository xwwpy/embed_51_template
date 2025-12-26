#if !defined(__LED_H__)
#define __LED_H__
#include "REG52.H"
#include "timer.h"
#include "type_def.h"
void set_roll_array(uint8_t matrix_source[8]);
void start_scan();
void led_init();
void set_whether_roll(bit val);
#endif 
