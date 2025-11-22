#ifndef __UART_H_
#define __UART_H_
#include "type_def.h"
typedef void (*UART_SEND_CALLBACK)(uint8_t);
typedef void (*UART_RECEIVE_CALLBACK)(uint8_t);
void ConfigUART(unsigned int baud);
void UART_SendByte(unsigned char val);
void UART_SendString(char *str);
void add_time();
bit whether_end_receive();
void set_UART_RECEIVE_CALLBACK(UART_RECEIVE_CALLBACK callback);
void set_UART_SEND_CALLBACK(UART_SEND_CALLBACK callback);
#endif