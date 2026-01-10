#ifndef __1WIRE_H__
#define __1WIRE_H__
#include "REG52.H"
#include "type_def.h"
#include "delay.h"
/**
 * @brief 初始化
 * 
 * @return bit 1代表设备存在，0代表设备不存在
 */
bit one_wire_init();
void one_wire_send_byte(uint8_t data);
uint8_t one_wire_read_byte();
#endif // !__1WIRE_H__