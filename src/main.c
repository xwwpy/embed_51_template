#include "REG52.H"
// #include "type_def.h"
// #include "UART.h"
// #include "led.h"
// #include "EEPROM.h"
#include "timer.h"
#include "oled.h"
// void callback(uint8_t _data) {
//     set_whether_roll(_data);
// }
// static uint8_t _code[8] = {0x70, 0x88, 0x44, 0x22 , 0x44, 0x88, 0x70, 0x00};
// static uint8_t read_code[8] = {0, 0, 0, 0, 0, 0, 0, 0};
// void main(){
//     uint8_t i = 0;
//     ConfigUART(9600);
//     set_UART_RECEIVE_CALLBACK(callback);
//     EEPROM_write(0x00, _code, 8);
//     EEPROM_read(0x00, read_code, 8);

//     set_roll_array(read_code);
//     led_init();
//     start_scan();
    
    
//     PS = 1;
//     // UART 设置为最高优先级
//     set_UART_MAX_Proprity();
//     oled_init();
//     while (1) {
//         // UART_SendByte(0x00);
//         // UART_SendByte(0x00);
//         // UART_SendByte(0x00);
//         // for (; i < 8; i++) {
//         //     UART_SendByte(read_code[i]);
//         // }
//         // i = 0;
//         // Delay(1000);
//     }
// }


uint8_t flag = 0;

void reverse_oled() {
    fill_oled(flag);
    flag = !flag;
}


void main() {
    oled_init();
    Timer0_init_0_1ms();
    add_task_timer_0(10000, reverse_oled, -1);
    while (1) {
        // 主循环
    }
}