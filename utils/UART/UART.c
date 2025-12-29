#include "UART.h"

static UART_RECEIVE_CALLBACK receive_callback = NULL;

static UART_SEND_CALLBACK send_callback = NULL;
static bit byte_is_sending = 0; // 是否正在发送数据 0 代表未在发送，1代表正在发送
static bit byte_is_receiving = 0; // 是否正在接收数据
static uint8_t time_after_receive = 0; // 串口接收数据后，等待一定时间，如果还没有数据，则认为接收完成
static uint8_t max_wait_time = 10; // 默认等待1ms
/**
* @brief 串口初始化
* @param baud 目标的波特率 支持最大值为28800
*/
void ConfigUART(uint16_t baud){
	// 对于模式1默认是使用定时器1，并且必须为定时器1的模式2
	SCON = 0x50; // 配置串行控制寄存器为模式1 并且开启接收数据的开关
	PCON &= 0x7F; // 设置SMOD为0 即对定时器的溢出率进行二分频
	TMOD &= 0x0F; // 恢复高4位为0
	TMOD |= 0x20; // 使用8位自动重载模式 即当TL1溢出时，会直接置为为TH1的值，使用模式1的好处是不需要使用中断来重置初始值
	TH1 = 256 - (MAX_FREQUENCY / 12 / 32) / baud; // 计算波特率
	TL1 = TH1;
	ET1 = 0; // 关闭定时器1中断
	TR1 = 1; // 定时器1开始计时
	EA = 1; // 使能总中断
	ES = 1; // UART 中断使能
	TI = 0; // 清除发送完成标志
	RI = 0; // 清除接收完成标志
}

/**
* @brief 要发送的数据
*/

void UART_SendByte(uint8_t val)
{
	byte_is_sending = 1; // 设置正在发送数据
	SBUF = val; // 装载数据
	while (byte_is_sending); // 等待数据发送完毕 
}

/**
 * @brief 增加时间，应该添加到定时器的任务队列中去
 * 
 */
void add_time() {
	if (byte_is_receiving) {
		time_after_receive++;
	}
}
/**
 * @brief 检测当前是否接收完毕，只有当之前为接收状态，并且等待的时间超过了
 * 最大的等待时间，则认为接收完毕
 * 
 * @return bit 是否接收完毕
 */
bit whether_end_receive() {
	if (time_after_receive >= max_wait_time && byte_is_receiving) {
		byte_is_receiving = 0;
		time_after_receive = 0;
		return 1;
	}
	return 0;
}

/**
 * @brief 发送字符串
 * 
 * @param str 
 */
void UART_SendString(char *str) {
	while (*str != '\0') {
		UART_SendByte(*str);
		str++;
	}
}

void set_UART_RECEIVE_CALLBACK(UART_RECEIVE_CALLBACK callback) {
	receive_callback = callback;
}

void set_UART_SEND_CALLBACK(UART_SEND_CALLBACK callback) {
	send_callback = callback;
}

void UART_Interrupt() interrupt UART0_VECTOR {
	if (RI) { // 如果是接收数据中断
		if (receive_callback != NULL) { // 如果有回调函数
			receive_callback(SBUF); // 调用回调函数
		}
		RI = 0; // 必须通过软件进行复位
		time_after_receive = 0; // 清零接收间隔时间
		byte_is_receiving = 1; // 收到数据之后，设置为接收状态
		return;
	} else if (TI) { // 如果是发送数据中断
		if (send_callback != NULL) { // 如果有回调函数
			send_callback(SBUF); // 调用回调函数
		}
		byte_is_sending = 0;
		TI = 0;
	}
}

/**
 * @brief 设置UART为最高优先级
 * 
 */
void set_UART_MAX_Proprity() {
	IPH |= 0x10; 
    PT1 = 0;
}



// 解析命令参考代码
// uint8_t buffer_capacity = 10; 
// uint8_t buffer[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,};
// char* to_be_check_command[] = {"on", "off"};
// uint8_t buffer_size = 0;

// void revceive_callback(int8_t _data) {
//     if (buffer_size + 1 >= buffer_capacity) {
//         return;
//     }
//     buffer[buffer_size] = _data;
//     buffer_size += 1;
// }

// void resolve_multi_command() {
//     char current_data[11];
//     uint8_t i = 0;
    
//     // 正确地将buffer中的数据复制到current_data中
//     for (; i < buffer_size && i < 20; i++) {
//         current_data[i] = buffer[i];
//     }
//     current_data[i] = '\0';
//     buffer_size = 0;

//     if (strcmp(current_data, to_be_check_command[0]) == 0) {
//         UART_SendString("ok:led is on\n");
//         P2 = 0;
//     } else if (strcmp(current_data, to_be_check_command[1]) == 0) {
//         UART_SendString("ok:led is off\n");
//         P2 = 0xFF;
//     } else {
//         UART_SendString("error:command not found\n");
//     }

// }


// Timer0_init_0_1ms();
    // add_task_timer_0(500, task_0, -1);
    // // add_task_timer_0(1000, task_1, -1);
    // add_task_timer_0(10, add_time, -1);
    // set_UART_RECEIVE_CALLBACK(revceive_callback);
    // ConfigUART(9600);
    // while (1) {
    //     if (whether_end_receive()) {
    //         resolve_multi_command();
    //     }
    // }