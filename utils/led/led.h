#if !defined(__LED_H__)
#define __LED_H__

void set_roll_array(unsigned long matrix_source[8]);
void start_scan();
void led_init();
void set_whether_roll(bit val);
#endif 
