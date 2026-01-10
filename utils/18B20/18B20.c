#include "18B20.h"
#include "oled.h"

bit one_wire_init() {
    bit res;
    DQ = 0; // 拉低DQ
    Delay480us(); // 延时480us
    DQ = 1; // 释放DQ 等待接收从设备的回复信号
    Delay60us(); // 等待从设备拉低DQ
    res = ~DQ;
    Delay420us(); // 满足设备要求的最小时长
    return res;
}

uint8_t one_wire_read_byte() {
    uint8_t res = 0;
    uint8_t i = 0;
    for (; i < 8; i++) {        
        DQ = 0; // 拉低DQ 准备读取数据
        DQ = 1; // 释放DQ 以便从设备发送数据
        Delay10us(); // 延时等待从设备成功的拉高DQ或者是维持DQ
        res >>= 1;
        if (DQ == 1) {
            res |= 0x80; // 从低位开始读取
        }
        Delay50us(); // 满足最低要求的读取时长
    }
    return res;
}

void one_wire_send_byte(uint8_t _data) {
    bit cur;
    uint8_t i = 0;
    for (; i < 8; i++) {        
        cur = _data & 0x01; // 获取当前位 先取低位
        DQ = 0; // 拉低DQ 等待1us让从设备可以识别到
        _data >>= 1;
        DQ = cur; // 释放DQ或者继续维持低电平 51单片机执行一条语句大概需要1.08us
        Delay60us(); // 从设备会在15us到60us之间读取数据
        DQ = 1; // 释放DQ
    }
}


float get_temperature() {
    uint8_t ls_temperature = 0;
    uint8_t ms_temperature = 0;
    float temperature = 0;
    uint8_t i = 0;
    if (one_wire_init()) { // 初始化成功
        one_wire_send_byte(ROM_SKIP_COMMAND); // 跳过ROM
        one_wire_send_byte(GET_TEMPERATURE_COMMAND); // 启动温度转换
    } else {
        return -1;
    }
    
    if (one_wire_init()) { // 初始化成功
        one_wire_send_byte(ROM_SKIP_COMMAND); // 跳过ROM
        one_wire_send_byte(READ_SCRATCHPAD_COMMAND); // 读取数据
        ls_temperature = one_wire_read_byte(); // 读取第一个字节 默认12位分辨率
        ms_temperature = one_wire_read_byte(); // 读取第二个字节
        temperature += (ms_temperature << 4) | (ls_temperature >> 4); // 得到整数值
        ls_temperature = ls_temperature & 0x0F; // 获取小数位
        temperature += ls_temperature * 0.0625; // 添加小数位
    } else {
        return -1;
    }
    return temperature;
}