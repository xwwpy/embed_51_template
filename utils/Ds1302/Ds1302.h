#ifndef __DS1302_H__
#define __DS1302_H__
#include "REG52.H"
#include "type_def.h"
#include "delay.h"
sbit IO = P3^4; // 数据端口
sbit CE = P3^5; // 使能端口
sbit SCLK = P3^6; // 时钟线

#define READ_SECOND 0x81 // 读秒
#define WRITE_SECOND 0x80 // 写秒

#define READ_MINUTE 0x83
#define WRITE_MINUTE 0x82

#define READ_HOUR 0x85
#define WRITE_HOUR 0x84

#define READ_DAY 0x87
#define WRITE_DAY 0x86

#define READ_MONTH 0x89
#define WRITE_MONTH 0x88

#define READ_WEEK 0x8B
#define WRITE_WEEK 0x8A

#define READ_YEAR 0x8D
#define WRITE_YEAR 0x8C

#define READ_WP 0x8F
#define WRITE_WP 0x8E

typedef struct{
    uint8_t year;
    uint8_t month;
    uint8_t day;
    uint8_t week;
    uint8_t hour;
    uint8_t am_pm;  // 0:AM 1:PM
    uint8_t hour_12_or_24; // 1:12 0:24
    uint8_t minute;
    uint8_t second;
} DateTime;

void set_DateTime(DateTime* dateTime);

void get_DateTime(DateTime* dateTime);

void Ds1302_Init();

#endif // !__DS1302_H__