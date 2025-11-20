#include "REG52.H"
#include "type_def.h"
#include "timer.h"
#include "UART.h"

sbit led_1 = P2^0;
sbit led_2 = P2^1;

void task_0() {
    led_1 = ~led_1;
}

void task_1() {
    led_2 = ~led_2;
}



void revceive_callback(int8_t _data) {
    UART_SendByte(_data);
}


void main(){
    Timer0_init_0_1ms();
    add_task_timer_0(500, task_0, 100);
    add_task_timer_0(1000, task_1, 100);
    set_UART_RECEIVE_CALLBACK(revceive_callback);
    ConfigUART(9600);
    while (1) {
        
    }
}
