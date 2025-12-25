#include "Atmel/REGX52.H"
#include "timer.h"
#include "type_def.h"

#define RCK P3_5
#define SCK P3_6
#define SER P3_4

// TOOD 需要改进
uint8_t max_row = 8; // 最大16位
uint16_t each_frame_live_time = 8; // 每一帧的显示时间 最好是8的倍数 最小是8
uint16_t each_interrupt_come_time = 1; // 0.1ms
bit whether_need_roll = 1; // 当为非0值时说明需要滚动否则不滚动

uint16_t matrix_code[8] = {0x70, 0x88, 0x44, 0x23, 0x44, 0x88, 0x70, 0x00};
// uint32_t matrix_code[8] = {0x50080, 0x3093E, 0x1C62A, 0x18E3E, 0x30900, 0x70EAA, 0x3DFBE, 0x30FAA};
// 0代表没有点亮 1 代表点亮

// idx 从高位索引0开始计数 max_bits 代表最高有几位
uint8_t get_idx_val_from_unsigned_int(uint32_t orign, uint8_t idx, uint8_t max_bits){
	uint32_t res_and = 1;
	uint8_t i = 0;
	for (;i < max_bits - 1 - idx; i++){
		res_and <<= 1;
	}
	return (res_and & orign) != 0;
}


void _74HC595_WriteByte(uint8_t val) {
	uint8_t cnt = 0;
	for (;cnt <= 7; cnt++){
		SER = val & (0x80 >> cnt); // 非零即1 首先传递高位
		SCK = 1; // 传递上升沿
		SCK = 0; // 清零
	}
	RCK = 1; // 产生上升沿
	RCK = 0; // 清零
}

void set_whether_roll(bit val) {
	whether_need_roll = val;
}
void column_scan() {
	static uint16_t cnt = 0;
	static uint8_t column_idx = 0; // 当前扫描到哪一列
	static uint8_t frame_idx = 0; // 这个即为每次调用此列扫描时最上层的所在行数的索引
	uint16_t update_frame_time = (int) (each_frame_live_time / each_interrupt_come_time);
		
	uint8_t SER_val = 0; // 传送给74HC595的值
	// 开始计算当前帧的SER_val值
	uint8_t i = 0;
	uint8_t real_row_idx = frame_idx; // 起始行索引是当前的frame_idx
	uint8_t P0_xor_val = 1;



	// 更新计数变量
	cnt++;
	
		// 当每一帧的的时间到达时切换下一帧
	if (cnt == update_frame_time - 1){
		cnt = 0; // 必须要在这里进行置零，如果把下面的条件与上面的条件进行合并才清零，那么就不能第一时间反应是否可以滚动状态的改变
		// 只有当cnt溢出并在此达到update_frame_time - 1时才能跟据新的状态进行滚动
		if (whether_need_roll != 0) {
				frame_idx ++;
				if (frame_idx == max_row){
					frame_idx = 0;
				}
				// 恢复初始状态
				column_idx = 0;
		}
		
	}

	
	for (i = 0; i < 8; i++){  // 根据当前实际显示的列 找到数组对应列每一行的值 来构建SER_val的值
		SER_val += get_idx_val_from_unsigned_int(matrix_code[column_idx], real_row_idx, max_row);
		if (i != 7){ // 这里在最后一次循环中不应该进行移位，如果移位了之后会导致数据错乱
			SER_val <<= 1;
		}
		real_row_idx ++;
		if (real_row_idx >= max_row) { // 如果当行索引大于（修了很久的bug）等于最大的行数值时说明实际需要取的索引是real_row_idx - max_row  
			real_row_idx -= max_row;
		}
	}

	_74HC595_WriteByte(SER_val); // 使能LED显示屏的对应的行
	P0 = 0xFF; // 消影

	// 计算选择第column_idx列时P0的值
	for (i = column_idx; i < 7; i++) {
		P0_xor_val <<= 1;
	}

	P0 = P0 ^ P0_xor_val;

	column_idx ++;
	if (column_idx == 8) {
		column_idx = 0;
	}
	
}


void set_roll_array(uint32_t matrix_source[8]) {
    uint8_t i = 0;
    for (; i < 8; i++) {
        matrix_code[i] = matrix_source[i];
    }
}

void led_init() {
    SCK = 0;
	RCK = 0;
}

void start_scan() {
    Timer0_init_0_1ms();
    add_task_timer_0(1, column_scan, -1);
}