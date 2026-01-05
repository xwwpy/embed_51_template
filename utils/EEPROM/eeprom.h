#ifndef __EEPROM_H__
#define __EEPROM_H__
#include "REG52.H"
#include "type_def.h"
#include "Delay.h"
#include "IIC.h"
// void IIC_send_initial_info();
// void IIC_send_byte(uint8_t _data);
// bit IIC_receive_ack();
// uint8_t IIC_receive_byte();
// void IIC_send_ack(bit ack);
// void IIC_send_stop();
/**
 * @brief 发送多个字节
 * 
 * @param _addr 地址
 * @param _data 数据
 * @param len 数据的长度
 */
void EEPROM_write(uint8_t _addr, uint8_t _data[], uint8_t len);
/**
 * @brief 接收多个字节
 * 
 * @param _addr 地址
 * @param _data 接收的缓冲数组
 * @param len 接收的数据长度
 */
void EEPROM_read(uint8_t _addr, uint8_t cache[], uint8_t len);
#endif // !__EEPROM_H__
