#include "REG52.H"
#include "type_def.h"
// #include "timer.h"
// #include "UART.h"
// #include "STRING.H"
#include "led.h"
#include "UART.h"

// sbit led_1 = P2^0;
// sbit led_2 = P2^1;

// void task_0() {
//     led_1 = ~led_1;
// }

// void task_1() {
//     led_2 = ~led_2;
// }
sfr IPH = 0xB7;
void callback(uint8_t _data) {
    set_whether_roll(_data);
}
void main(){

    led_init();
    start_scan();
    ConfigUART(9600);
    set_UART_RECEIVE_CALLBACK(callback);
    
    PS = 1;
    IPH |= 0x10; // UART 设置为最高优先级
    PT1 = 0;
    while (1) {
        
    }
}

