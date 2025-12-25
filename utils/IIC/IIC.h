#ifndef __IIC_H_
#define __IIC_H_
#include "type_def.h"
void IIC_send_initial_info();
void IIC_send_byte(uint8_t _data);
bit IIC_receive_ack();
uint8_t IIC_receive_byte();
void IIC_send_ack(bit ack);
void IIC_send_stop();
#endif 
