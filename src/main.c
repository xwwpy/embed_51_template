#include "REG52.H"
// #include "type_def.h"
// #include "timer.h"
// #include "UART.h"
// #include "STRING.H"
#include "led.h"

// sbit led_1 = P2^0;
// sbit led_2 = P2^1;

// void task_0() {
//     led_1 = ~led_1;
// }

// void task_1() {
//     led_2 = ~led_2;
// }

void main(){

    led_init();
    start_scan();
    while (1) {
        
    }
}

