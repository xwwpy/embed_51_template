#include "REG52.H"
#include "type_def.h"
#include "timer.h"
#include "UART.h"
#include "STRING.H"

sbit led_1 = P2^0;
sbit led_2 = P2^1;

void task_0() {
    led_1 = ~led_1;
}

void task_1() {
    led_2 = ~led_2;
}

uint8_t buffer_capacity = 10; 
uint8_t buffer[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,};
char* to_be_check_command[] = {"on", "off"};
uint8_t buffer_size = 0;

void revceive_callback(int8_t _data) {
    if (buffer_size + 1 >= buffer_capacity) {
        return;
    }
    buffer[buffer_size] = _data;
    buffer_size += 1;
}

void resolve_multi_command() {
    char current_data[11];
    uint8_t i = 0;
    
    // 正确地将buffer中的数据复制到current_data中
    for (; i < buffer_size && i < 20; i++) {
        current_data[i] = buffer[i];
    }
    current_data[i] = '\0';
    buffer_size = 0;

    if (strcmp(current_data, to_be_check_command[0]) == 0) {
        UART_SendString("ok:led is on\n");
        P2 = 0;
    } else if (strcmp(current_data, to_be_check_command[1]) == 0) {
        UART_SendString("ok:led is off\n");
        P2 = 0xFF;
    } else {
        UART_SendString("error:command not found\n");
    }

}

void main(){
    Timer0_init_0_1ms();
    add_task_timer_0(500, task_0, -1);
    // add_task_timer_0(1000, task_1, -1);
    add_task_timer_0(10, add_time, -1);
    set_UART_RECEIVE_CALLBACK(revceive_callback);
    ConfigUART(9600);
    while (1) {
        if (whether_end_receive()) {
            resolve_multi_command();
        }
    }
}

