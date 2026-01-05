#ifndef __OLED_H__
#define __OLED_H__
#include "REG52.H"
#include "type_def.h"
#include "IIC.h"
#define OLED_ADDRESS 0x78
#define OLED_DATA_CONTINUE_MODE 0x40 // Co = 0, D/C# = 1
#define OLED_COMMAND_CONTINUE_MODE 0x00 // Co = 0, D/C# = 0
#define OLED_DATA_MODE 0xc0 // Co = 1, D/C# = 1
#define OLED_COMMAND_MODE 0x80 // Co = 1, D/C# = 0
sbit OLED_SCL = P1^7;
sbit OLED_SDA = P1^6;
/**
 * @brief 写入多个数据
 * 
 * @param bytes 数据
 * @param length 数据的长度
 */
void oled_write_data(uint8_t* bytes, uint8_t length);
/**
 * @brief 写入多个命令
 * 
 * @param command 命令
 * @param length 命令的长度
 */

void oled_write_command(uint8_t* command, uint8_t length);

/**
 * @brief OLED 初始化
 * 
 */
void oled_init();
void clear_oled();
void fill_oled(bit val);
#endif // !__OLED_H__