#include "oled.h"

/**
 * @brief 发射起始信号
 * 
 */
void OLED_IIC_send_initial_info() {
    // 先进入空闲状态
    OLED_SCL = 1;
    OLED_SDA = 1;
    OLED_SDA = 0; // 发送起始信号
    OLED_SCL = 0; // 准备发送数据 数据必须在低电平期间准备
}

void OLED_IIC_send_byte(uint8_t _data) {
    uint8_t i;
    for (i = 8; i > 0; i--) {
        // IIC规定发送一个字节的数据的时候，从高到低发送
        uint8_t current_send_bit = ((1 << (i - 1)) & _data) > 0 ? 1: 0;
        OLED_SDA = current_send_bit; // 发送一个数据位
        OLED_SCL = 1; // 置1进行读取
        OLED_SCL = 0; // 置0准备下一位数据
    }
}

bit OLED_IIC_receive_ack() {
    bit ack;
    OLED_SDA = 1; // 释放SDA数据线
    OLED_SCL = 1; // 置1进行读取
    ack = OLED_SDA; // 读取确认信号
    OLED_SCL = 0; // 置0准备下位数据
    return ack;
}

uint8_t OLED_IIC_receive_byte() {
    uint8_t i;
    uint8_t _data = 0;
    uint8_t cur_data;
    OLED_SDA = 1; // 释放SDA数据线
    for (i = 8; i > 0; i--) {
        OLED_SCL = 1; // 置1进行读取
        cur_data = OLED_SDA;
        _data |= (cur_data << (i - 1)); // 读取一个数据位
        OLED_SCL = 0; // 置0准备下位数据
    }
    return _data;
}

void OLED_IIC_send_ack(bit ack) {
    OLED_SDA = ack; // 发送ACK
    OLED_SCL = 1; // 置1进行读取
    OLED_SCL = 0; // 置0准备下位数据
}

void OLED_IIC_send_stop() {
    OLED_SDA = 0; // 先置0 才能有停止信号
    OLED_SCL = 1; // 置1进行读取
    OLED_SDA = 1; // 发送停止信号
    
}

void oled_write_data(uint8_t* bytes, uint8_t length) {
    OLED_IIC_send_initial_info();
    OLED_IIC_send_byte(OLED_ADDRESS); // 发送设备地址
    OLED_IIC_receive_ack(); // 接收ACK
    OLED_IIC_send_byte(OLED_DATA_CONTINUE_MODE); // 发送控制指令 co = 0, D/C# = 1
    OLED_IIC_receive_ack(); // 接收ACK
    while (length--) {
        OLED_IIC_send_byte(*bytes);
        OLED_IIC_receive_ack(); // 接收ACK
        bytes++;
    }
    OLED_IIC_send_stop();
}

void oled_write_command(uint8_t* command, uint8_t length) {
    OLED_IIC_send_initial_info();
    OLED_IIC_send_byte(OLED_ADDRESS); // 发送设备地址
    OLED_IIC_receive_ack(); // 接收ACK
    OLED_IIC_send_byte(OLED_COMMAND_CONTINUE_MODE);
    OLED_IIC_receive_ack(); // 接收ACK
    while (length--) {
        OLED_IIC_send_byte(*command);
        OLED_IIC_receive_ack(); // 接收ACK
        command++;
    }
    OLED_IIC_send_stop();
}

void clear_oled() {
    fill_oled(0);
}


void fill_oled(bit val) {
    uint16_t length = 128 * 8;
    // 设置寻址方式为垂直寻址
    oled_set_addressing_mode(OLED_VERTICAL_ADDRESSING_MODE);
    // 执行填充操作
    OLED_IIC_send_initial_info();
    OLED_IIC_send_byte(OLED_ADDRESS); // 发送设备地址
    OLED_IIC_receive_ack(); // 接收ACK
    OLED_IIC_send_byte(OLED_DATA_CONTINUE_MODE); // 发送控制指令 co = 0, D/C# = 1
    OLED_IIC_receive_ack(); // 接收ACK
    while (length--) {
        OLED_IIC_send_byte(val ? 0xff : 0x00);
        OLED_IIC_receive_ack(); // 接收ACK
    }
    OLED_IIC_send_stop();
}

void oled_set_addressing_mode(uint8_t mode) {
    uint8_t cmds[2] = {OLED_SET_ADDRESSING_MODE, 0};
    cmds[1] = mode;
    oled_write_command(cmds, 2);
}

void oled_set_column_address(uint8_t start, uint8_t end)
{
    // TODO 检查参数合法性
    uint8_t cmds[3] = {OLED_SET_COLUMN_ADDRESS, 0, 0};
    cmds[1] = start;
    cmds[2] = end;
    oled_write_command(cmds, 3);
}

void oled_set_page_address(uint8_t start, uint8_t end) {
    // TODO 检查参数合法性
    uint8_t cmds[3] = {OLED_SET_PAGE_ADDRESS, 0, 0};
    cmds[1] = start;
    cmds[2] = end;
    oled_write_command(cmds, 3);
}

void oled_set_column_start_address_higher_nibble(uint8_t col) {
    uint8_t cmd = 0x10 | (col & 0x07);
    oled_write_command(&cmd, 1);
}

void oled_set_start_page_address(uint8_t page) {
    uint8_t cmd = 0xB0 | (page & 0x07);
    oled_write_command(&cmd, 1);
}

void oled_set_column_start_address_lower_nibble(uint8_t col) {
    uint8_t cmd = 0x00 | (col & 0x0F);
    oled_write_command(&cmd, 1);
}

void oled_set_column_remap(uint8_t remap) {
    uint8_t cmd;
    if (remap == 0) {
        cmd = OLED_SET_COLUMN_REMAP_DEFAULT;
    } else {
        cmd = OLED_SET_COLUMN_REMAP_REMAP;
    }
    oled_write_command(&cmd, 1);
}

void oled_set_row_scan_direction(uint8_t remap) {
    uint8_t cmd;
    if (remap == 0) {
        cmd = OLED_SET_ROW_SCAN_DEFAULT_DIRECTION;
    } else {
        cmd = OLED_SET_ROW_REVERSE_SCAN_DIRECTION;
    }
    oled_write_command(&cmd, 1);
}

void oled_set_display_mod(uint8_t mode) {
    uint8_t cmd;
    if (mode == 0) {
        cmd = OLED_SET_DISPLAY_MODE_DEFAULT;
    } else {
        cmd = OLED_SET_DISPLAY_MODE_REVERSE;
    }
    oled_write_command(&cmd, 1);
}


void oled_display_on() {
    uint8_t cmd = OLED_DISPLAY_ON;
    oled_write_command(&cmd, 1);
}

void oled_display_off() {
    uint8_t cmd = OLED_DISPLAY_OFF;
    oled_write_command(&cmd, 1);
}

void oled_enable_charge_pump() {
    uint8_t cmds[2] = {OLED_CHARGE_PUMP_ENABLE};
    oled_write_command(cmds, 2);
}


/**
 * @brief 批量写入数据 只适用于水平寻址模式和垂直寻址模式
 * @param bytes 数据指针
 * @param r_len 行数
 * @param c_len 列数
 * @param start_p_x 起始列
 * @param start_p_y 起始行
 */
void oled_write_datas(uint8_t* bytes, uint8_t r_len, uint8_t c_len, uint8_t start_p_x, uint8_t start_p_y) {
    // 设置列地址和页地址
    oled_set_column_address(start_p_x, start_p_x + c_len - 1);
    oled_set_page_address(start_p_y, start_p_y + r_len - 1);
    oled_write_data(bytes, r_len * c_len);
}

/**
 * @brief 默认字符写入 适用于水平寻址模式和垂直寻址模式
 * @param c 字符
 * @param p_x 显示的起始列
 * @param p_y 显示的起始行
 */
void oled_default_write_char(uint8_t chr, uint8_t p_x, uint8_t p_y) {
    
}

void oled_init() {
    uint8_t init_command[] = {
        OLED_DISPLAY_OFF, // 关闭显示
        OLED_SET_ROW_REVERSE_SCAN_DIRECTION, // 设置行重映射
        OLED_SET_COLUMN_REMAP_REMAP, // 设置列重映射
        OLED_CHARGE_PUMP_ENABLE, // 启用充电泵 两个命令
        OLED_DISPLAY_ON // 打开显示
    };
    oled_write_command(init_command, 6);
    clear_oled();
}