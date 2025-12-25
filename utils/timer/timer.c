#include "Atmel/REGX52.H"
#include "timer.h"

#define MAX_TASK_NUM 4

typedef struct {
	uint16_t period; // 多久执行一次 单位0.1ms
	uint16_t current_time; // 当前计数
	uint8_t enable; // 是否启用
	int16_t run_times; // 运行次数 -1为无限次
	Task_Timer_0_callback task; // 回调函数
} Task_Timer_0;
static Task_Timer_0 tasks[MAX_TASK_NUM];

static uint8_t delete_queue[MAX_TASK_NUM] = {0, 0, 0, 0};

static uint8_t task_num = 0;

void Timer0_init(){
	TMOD &= 0xF0; // 恢复后低4位为0
	TMOD |= 0x01; // 使用模式1 并且是使用内部系统时钟作为输入
	TH0 = 0xFC;  // 定时1ms
	TL0 = 0x66;
	TR0 = 1; // 允许定时器0运行
	ET0 = 1; // 启用定时器0
	EA = 1; // 启用中断的总开关
}

void Timer0_init_0_1ms() { 
	TMOD |= 0x01;
	TH0 = 0xFF;  // 定时0.1ms
	TL0 = 0xA3;
	TR0 = 1;
	ET0 = 1;
	EA = 1;
}

int8_t add_task_timer_0(uint16_t period, Task_Timer_0_callback task_callback, int16_t run_times) {
	Task_Timer_0 task;
	if (task_num >= MAX_TASK_NUM) return -1;
	task.period = period;
	task.current_time = 0;
	task.enable = 1;
	task.task = task_callback;
	task.run_times = run_times;
	tasks[task_num] = task;
	task_num++;
	return task_num - 1;
}

void remove_task_timer_0(uint8_t task_id) {
	tasks[task_id].enable = 0;
}

void Timer0_restart_0_1ms() {
	TH0 = 0xFF;
	TL0 = 0xA3;
	TF0 = 0; // 清除定时器0的标志位
}

void Timer0_restart() {
	TH0 = 0xFC;
	TL0 = 0x66;
	TF0 = 0;
}

void Timer1_init() {
	TMOD &= 0x0F; // 恢复后高4位为0
	TMOD |= 0x10; // 使用模式1 
	TH1 = 0xFC; // 定时1ms
	TL0 = 0x66;
	TR1 = 1; // 允许定时器1运行
	ET1 = 1; // 	启用定时器1
	EA = 1; // 启用中断的总开关
}

void Timer1_restart() {
	TH1 = 0xFC;
	TL1 = 0x16;
	TF1 = 0;
}

void delete_task() { 
	uint8_t i = 0;
	uint8_t j = 0;
	for (;i < task_num; i++) {
		if (delete_queue[i]) { // 如果需要删除
			for (j = i; j < task_num - 1; j++) { // 删除任务
				tasks[j] = tasks[j + 1];
			}
			task_num--; // 任务数量减1
			delete_queue[i] = 0; // 删除完成
		}
	}
}

void TIM0_Handler() interrupt TIM0_VECTOR {
	uint8_t i = 0;
	Task_Timer_0* current_task;
	Timer0_restart_0_1ms();
	for (; i < task_num; i++) {
		current_task = &tasks[i];
		if (current_task->enable) { // 只有当启用的时候才执行
			current_task->current_time++; // 计时
			if (current_task->current_time >= current_task->period) { // 如果计数达到period则执行
				if (current_task->run_times > 0){
					current_task->current_time = 0; // 重置计时
					current_task->task(); // 执行任务
					current_task->run_times--;
					if (current_task->run_times == 0) { // 如果运行次数达到0则删除任务
						current_task->enable = 0;
						delete_queue[i] = 1;
					}
				} else if (current_task->run_times == -1){
					current_task->current_time = 0; // 重置计数
					current_task->task(); // 执行任务
				}
			}
		} else { 
			// 放入删除队列
			delete_queue[i] = 1;
		}
	}
	delete_task(); // 删除任务
}
