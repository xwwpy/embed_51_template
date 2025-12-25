#include "Atmel/REGX52.H"
#include "timer.h"
#include "type_def.h"

#define RCK P3_5
#define SCK P3_6
#define SER P3_4

// TOOD 需要改进
unsigned char max_row = 8; // 最大16位
unsigned int each_frame_live_time = 64; // 每一帧的显示时间 最好是8的倍数
unsigned int each_interrupt_come_time = 1; // 0.1ms
unsigned char whether_need_roll = 1; // 当为非0值时说明需要滚动否则不滚动


unsigned int matrix_code[8] = {0x70, 0x88, 0x44, 0x23, 0x44, 0x88, 0x70, 0x00};
// unsigned long matrix_code[8] = {0x50080, 0x3093E, 0x1C62A, 0x18E3E, 0x30900, 0x70EAA, 0x3DFBE, 0x30FAA};
// 0代表没有点亮 1 代表点亮

// idx 从高位索引0开始计数 max_bits 代表最高有几位
unsigned char get_idx_val_from_unsigned_int(unsigned long orign, unsigned char idx, unsigned char max_bits){
	unsigned long res_and = 1;
	unsigned char i = 0;
	for (;i < max_bits - 1 - idx; i++){
		res_and <<= 1;
	}
	return (res_and & orign) != 0;
}


void _74HC595_WriteByte(unsigned char val) {
	unsigned char cnt = 0;
	for (;cnt <= 7; cnt++){
		SER = val & (0x80 >> cnt); // 非零即1 首先传递高位
		SCK = 1; // 传递上升沿
		SCK = 0; // 清零
	}
	RCK = 1; // 产生上升沿
	RCK = 0; // 清零
}

void column_scan() {
	static unsigned int cnt = 0;
	static unsigned char column_idx = 0; // 当前扫描到哪一列
	static unsigned char frame_idx = 0; // 这个即为每次调用此列扫描时最上层的所在行数的索引
	unsigned int update_frame_time = (int) (each_frame_live_time / each_interrupt_come_time);
		
	unsigned char SER_val = 0; // 传送给74HC595的值
	// 开始计算当前帧的SER_val值
	unsigned char i = 0;
	unsigned char real_row_idx = frame_idx; // 起始行索引是当前的frame_idx
	unsigned char P0_xor_val = 1;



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


void set_roll_array(unsigned long matrix_source[8]) {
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