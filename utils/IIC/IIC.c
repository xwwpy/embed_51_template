#include "Atmel/REGX52.H"
#include "IIC.h"
// 样板代码

#define SCL P1_1
#define SDA P1_0

/**
 * @brief 发射起始信号
 * 
 */
void IIC_send_initial_info() {
    // 先进入空闲状态
    SCL = 1;
    SDA = 1;
    SDA = 0; // 发送起始信号
    SCL = 0; // 准备发送数据 数据必须在低电平期间准备
}

void IIC_send_byte(uint8_t _data) {
    uint8_t i;
    for (i = 8; i > 0; i--) {
        // IIC规定发送一个字节的数据的时候，从高到低发送
        // uint8_t current_send_bit = ((1 << (i - 1)) & _data) > 0 ? 1: 0;
        // SDA = current_send_bit; // 发送一个数据位
        if ((_data & 0x80) == 0x00) { // 减少汇编的指令
            SDA = 0;
        } else {
            SDA = 1;
        }
        _data <<= 1;
        SCL = 1; // 置1进行读取
        SCL = 0; // 置0准备下一位数据
    }
}

bit IIC_receive_ack() {
    bit ack;
    SDA = 1; // 释放SDA数据线
    SCL = 1; // 置1进行读取
    ack = SDA; // 读取确认信号
    SCL = 0; // 置0准备下位数据
    return ack;
}

uint8_t IIC_receive_byte() {
    uint8_t i;
    uint8_t _data = 0;
    uint8_t cur_data;
    SDA = 1; // 释放SDA数据线
    for (i = 8; i > 0; i--) {
        SCL = 1; // 置1进行读取
        cur_data = SDA;
        _data |= (cur_data << (i - 1)); // 读取一个数据位
        SCL = 0; // 置0准备下位数据
    }
    return _data;
}

void IIC_send_ack(bit ack) {
    SDA = ack; // 发送ACK
    SCL = 1; // 置1进行读取
    SCL = 0; // 置0准备下位数据
}

// void IIC_send_nack() {
    // 由于发送设备需要释放SDA数据线，所以这里SDA已经是1了不需要再置1
    // SDA = 1; 发送NACK
    // SCL = 1; // 置1进行读取
    // SCL = 0; // 置0准备下位数据
// }

void IIC_send_stop() {
    SDA = 0; // 先置0 才能有停止信号
    SCL = 1; // 置1进行读取
    SDA = 1; // 发送停止信号
    
}
