#ifndef __UART_H_
#define __UART_H_
#include "REG52.H"
#include "type_def.h"
#include "constants.h"
#include "null.h"
sfr IPH = 0xB7; // ÖÐ¶Ï¼Ä´æÆ÷
// #include "string.h"
typedef void (*UART_SEND_CALLBACK)(uint8_t);
typedef void (*UART_RECEIVE_CALLBACK)(uint8_t);
void ConfigUART(uint16_t baud);
void UART_SendByte(uint8_t val);
void UART_SendString(char *str);
void add_time();
bit whether_end_receive();
void set_UART_RECEIVE_CALLBACK(UART_RECEIVE_CALLBACK callback);
void set_UART_SEND_CALLBACK(UART_SEND_CALLBACK callback);
void set_UART_MAX_Proprity();
#endif