// #include "REG52.H"
// #include "type_def.h"
// #include "UART.h"
// #include "led.h"
// #include "EEPROM.h"
// #include "timer.h"
#include "oled.h"
#include "Delay.h"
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


void main() {
    uint8_t i = 0;
    uint8_t j = 0;
    oled_init();
    // for (; j < 4; j++) {
    //     for (i = 0; i < 16; i++) {
    //         oled_default_write_char('A', j, i);
    //     }
    // }
    // oled_default_show_string_with_no_cut_better(0, 0, "1234567890", 10);
    // oled_default_show_number_with_no_cut_better(10, 1, 1234567890, 10);
    // oled_default_show_string_with_no_cut_better(0, 2, "12345678910111213141516", 23);
    oled_show_number(0, 3, -1234567890, 10);
    Delay(1000);
    oled_display_off();
    Delay(1000);
    oled_display_on();
    Delay(1000);
    oled_set_display_mod(1);
    Delay(1000);
    oled_set_display_mod(0);
    while (1) {
        // 主循环
    }
}
