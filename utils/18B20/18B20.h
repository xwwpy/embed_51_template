#ifndef __18B20_H__
#define __18B20_H__
#include "type_def.h"
#include "REG52.H"
#include "delay.h"
#define ROM_SEARCH_COMMAND 0xF0 // 搜索设备命令 识别和列出所有连接在总线上的18B20设备
#define ROM_READ_COMMAND 0x33 // 读取Rom命令 在单设备连接的时候，主机可以使用此命令直接读取设备的ROM代码
#define ROM_MATCH_COMMAND 0x55 // 匹配Rom命令 该命令后会跟随一个特定的64位ROM代码，用以选择总线上特定的设备进行通信
#define ROM_SKIP_COMMAND 0xCC // 跳过Rom命令 在单设备环境中跳过ROM步骤直接与设备通信
#define GET_TEMPERATURE_COMMAND 0x44 // 测温命令 启动温度测量并将温度数据转换位数字格式，接收到该命令后18B20会读取其内部的温度传感元件，将测量到的温度值转换为数字信号，并存储在内部的暂存器中，以便后续读取。完成上述操作后，18B20会自动恢复到低功耗状态。
#define READ_SCRATCHPAD_COMMAND 0xBE // 读数据命令 是用于读取18B20暂存器中存储的值。该命令会返回暂存器中的全部数据，共9个字节，温度值保存在前两个字节，所以一般情况下只需要接收前两个字节即可。
sbit DQ = P3^7;
float get_temperature();
#endif // !__18B20_H__