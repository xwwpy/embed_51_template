#include "Ds1302.h"
// TODO 时间乱码

void Ds1302_write_data(uint8_t cmd, uint8_t _data) {
    uint8_t i;
    CE = 1; // 使能
    for (i = 0; i < 7; i++) {
        IO = cmd & 0x01;
        cmd = cmd >> 1;
        SCLK = 1; // 产生上升沿 传递数据
        SCLK = 0; // 产生下降沿 方便传输下一位数据
    }
    IO = 1; // 发送第八位数据，固定为1
    SCLK = 1; // 产生上升沿 传递数据
    SCLK = 0; // 产生下降沿
    for (i = 0; i < 8; i++) {
        IO = _data & 0x01;
        _data = _data >> 1;
        SCLK = 1; // 产生上升沿
        SCLK = 0; // 产生下降沿
    }
    CE = 0;
}

uint8_t Ds1302_read_data(uint8_t cmd) {
    uint8_t i;
    uint8_t res = 0x00;
    CE = 1; // 使能
    for (i = 0; i < 8; i++) {
        IO = cmd & 0x01;
        cmd = cmd >> 1;
        SCLK = 1; // 产生上升沿 传递数据
        SCLK = 0; // 产生下降沿 方便传输下一位数据
    }

    if (IO == 1) {
        res |= 0x80;
    }
    for (i = 0; i < 7; i++) { // 读取数据
        SCLK = 1; // 产生上升沿
        SCLK = 0; // 产生下降沿
        res = res >> 1;
        if (IO == 1) {
            res |= 0x80;
        }
    }
    CE = 0;
    return res;
}

void set_DateTime(DateTime *dateTime) {
    // 关闭写保护
    uint8_t byte;
    Ds1302_write_data(WRITE_WP, 0x00);
    byte = (dateTime->year % 10) | ((dateTime->year / 10) << 4);
    Ds1302_write_data(WRITE_YEAR, byte); 
    byte = (dateTime->month % 10) | ((dateTime->month / 10) << 4);
    Ds1302_write_data(WRITE_MONTH, byte & 0x1F);
    byte = (dateTime->day % 10) | ((dateTime->day / 10) << 4);
    Ds1302_write_data(WRITE_DAY, byte & 0x3F);
    byte = (dateTime->hour % 10) | ((dateTime->hour / 10) << 4);
    if (dateTime->hour_12_or_24) {
        byte &= 0x1F;
        byte |= 0x80; // 12小时制
        if (dateTime->am_pm) { // 12小时制
            byte |= 0x20; // pm
        } else {
            byte |= 0x00; // am
        }
    } else {
        byte &= 0x3F;
    }
    Ds1302_write_data(WRITE_HOUR, byte);
    byte = (dateTime->minute % 10) | ((dateTime->minute / 10) << 4);
    Ds1302_write_data(WRITE_MINUTE, byte & 0x7F); 
    byte = (dateTime->second % 10) | ((dateTime->second / 10) << 4);
    Ds1302_write_data(WRITE_SECOND, byte & 0x7F); // 取7位 并且最高位为0开启计时
    byte = (dateTime->week % 10) | ((dateTime->week / 10) << 4);
    Ds1302_write_data(WRITE_WEEK, byte & 0x07);
    Ds1302_write_data(WRITE_WP, 0x80); // 开启写保护
}

void get_DateTime(DateTime* dateTime) {
    uint8_t byte;
    byte = Ds1302_read_data(READ_YEAR);
    dateTime->year = (byte & 0x0F) + (byte >> 4) * 10; // 获取年
    byte = Ds1302_read_data(READ_MONTH);
    dateTime->month = (byte & 0x0F) + (byte >> 4) * 10; // 获取月
    byte = Ds1302_read_data(READ_DAY);
    dateTime->day = (byte & 0x0F) + (byte >> 4) * 10; // 获取日
    byte = Ds1302_read_data(READ_WEEK);
    dateTime->week = (byte & 0x07); // 获取星期
    byte = Ds1302_read_data(READ_HOUR);
    if (byte & 0x80 != 0x00) { // 12小时制
        dateTime->hour_12_or_24 = 1;
        dateTime->hour = (byte & 0x0F) + ((byte & 0x10) >> 4) * 10;     
        if (byte & 0x20 != 0x00) { // 12小时制
            dateTime->am_pm = 1; // pm
        } else {
            dateTime->am_pm = 0; // am
        }
    } else { // 24小时制
        dateTime->hour_12_or_24 = 0;
        dateTime->hour = (byte & 0x0F) + ((byte & 0x30) >> 4) * 10;
    }
    byte = Ds1302_read_data(READ_MINUTE);
    dateTime->minute = (byte & 0x0F) + (byte >> 4) * 10; // 获取分
    byte = Ds1302_read_data(READ_SECOND) & 0x7F;
    dateTime->second = (byte & 0x0F) + (byte >> 4) * 10; // 获取秒
}

void Ds1302_Init() {
    CE = 0;
    SCLK = 0;
}
