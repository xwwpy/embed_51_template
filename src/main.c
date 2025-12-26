#include "REG52.H"
#include "type_def.h"
// #include "timer.h"
#include "UART.h"
// #include "STRING.H"
#include "led.h"
// #include "UART.h"
#include "EEPROM.h"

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
static uint8_t _code[8] = {0x70, 0x88, 0x44, 0x22 , 0x44, 0x88, 0x70, 0x00};
static uint8_t read_code[8] = {0, 0, 0, 0, 0, 0, 0, 0};
void main(){
    uint8_t i = 0;
    ConfigUART(9600);
    set_UART_RECEIVE_CALLBACK(callback);
    EEPROM_write(0x00, _code, 8);
    EEPROM_read(0x00, read_code, 8);

    set_roll_array(read_code);
    led_init();
    start_scan();
    
    
    PS = 1;
    IPH |= 0x10; // UART 设置为最高优先级
    PT1 = 0;
    while (1) {
        // UART_SendByte(0x00);
        // UART_SendByte(0x00);
        // UART_SendByte(0x00);
        // for (; i < 8; i++) {
        //     UART_SendByte(read_code[i]);
        // }
        // i = 0;
        // Delay(1000);
    }
}

