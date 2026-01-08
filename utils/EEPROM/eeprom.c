#include "eeprom.h"
// EEPROM I2C SCL和SDA数据引脚定义
/**
 * @brief 发射起始信号
 * 
 */
sbit EEPROM_SCL = P2^1;
sbit EEPROM_SDA = P2^0;
#define EEPROM_READ_ADDR 0xA1
#define EEPROM_WRITE_ADDR 0xA0
void EEPROM_IIC_send_initial_info() {
    // 先进入空闲状态
    EEPROM_SCL = 1;
    EEPROM_SDA = 1;
    EEPROM_SDA = 0; // 发送起始信号
    EEPROM_SCL = 0; // 准备发送数据 数据必须在低电平期间准备
}

void EEPROM_IIC_send_byte(uint8_t _data) {
    uint8_t i;
    for (i = 8; i > 0; i--) {
        // IIC规定发送一个字节的数据的时候，从高到低发送
        if ((_data & 0x80) == 0x00) { // 减少汇编的指令
            EEPROM_SDA = 0;
        } else {
            EEPROM_SDA = 1;
        }
        _data <<= 1;
        EEPROM_SCL = 1; // 置1进行读取
        EEPROM_SCL = 0; // 置0准备下一位数据
    }
}

bit EEPROM_IIC_receive_ack() {
    bit ack;
    EEPROM_SDA = 1; // 释放SDA数据线
    EEPROM_SCL = 1; // 置1进行读取
    ack = EEPROM_SDA; // 读取确认信号
    EEPROM_SCL = 0; // 置0准备下位数据
    return ack;
}

uint8_t EEPROM_IIC_receive_byte() {
    uint8_t i;
    uint8_t _data = 0;
    uint8_t cur_data;
    EEPROM_SDA = 1; // 释放SDA数据线
    for (i = 8; i > 0; i--) {
        EEPROM_SCL = 1; // 置1进行读取
        cur_data = EEPROM_SDA;
        _data |= (cur_data << (i - 1)); // 读取一个数据位
        EEPROM_SCL = 0; // 置0准备下位数据
    }
    return _data;
}

void EEPROM_IIC_send_ack(bit ack) {
    EEPROM_SDA = ack; // 发送ACK
    EEPROM_SCL = 1; // 置1进行读取
    EEPROM_SCL = 0; // 置0准备下位数据
}

void EEPROM_IIC_send_stop() {
    EEPROM_SDA = 0; // 先置0 才能有停止信号
    EEPROM_SCL = 1; // 置1进行读取
    EEPROM_SDA = 1; // 发送停止信号
}


void EEPROM_write(uint8_t _addr, uint8_t _data[], uint8_t len) {
    uint8_t current_page = _addr >> 4; // 当前页
    uint8_t current_byte = _addr % 16; // 当前字节位置
    // 发送起始信号
    EEPROM_IIC_send_initial_info();
    // 发送地址并且指定为写操作
    EEPROM_IIC_send_byte(EEPROM_WRITE_ADDR);
    if (EEPROM_IIC_receive_ack()){
        
    }
    EEPROM_IIC_send_byte(_addr); // 发送地址
    if (EEPROM_IIC_receive_ack()) {
        
    }
    while (len--) {

        EEPROM_IIC_send_byte(*_data); // 发送数据

        if (EEPROM_IIC_receive_ack()) {

        }
        _data++;
        if (current_byte == 15 && len > 0) {
            // 换页
            current_page++;
            current_byte = 0;
            if (current_page == 0x0F) {
                current_page = 0; // 到达末尾后从头开始写
            }
            EEPROM_IIC_send_stop();
            // 等待写周期
            Delay(6);
            EEPROM_write(current_page * 16, _data, len);
            return;
        }
        current_byte++;
    }
    EEPROM_IIC_send_stop();
    // 等待写周期
    Delay(6);
}



void EEPROM_read(uint8_t _addr, uint8_t cache[], uint8_t len) {
    uint8_t i = 0;
    // 发送起始信号
    EEPROM_IIC_send_initial_info();
    // 发送地址并且指定为写操作 将内部读指针指向该地址
    EEPROM_IIC_send_byte(EEPROM_WRITE_ADDR);
    // 接收确认信号
    if (EEPROM_IIC_receive_ack()) {
        
    }
    EEPROM_IIC_send_byte(_addr);
    // 接收确认信号
    if (EEPROM_IIC_receive_ack()) {

    }
    // 重新发送起始信号 不需要在此之前发送停止信号
    EEPROM_IIC_send_initial_info();
    // 发送地址并且指定为读操作
    EEPROM_IIC_send_byte(EEPROM_READ_ADDR);
    if (EEPROM_IIC_receive_ack()) {
        
    }
    for (; i < len; i++) {
        cache[i] = EEPROM_IIC_receive_byte();
        EEPROM_IIC_send_ack(i == len - 1 ? 1: 0);
    }
    EEPROM_IIC_send_stop();
}