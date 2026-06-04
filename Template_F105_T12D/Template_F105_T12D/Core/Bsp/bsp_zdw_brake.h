#ifndef __BSP_ZDW_BRAKE_H__
#define __BSP_ZDW_BRAKE_H__
#include "main.h"
#include "can.h"

// 定义刹车器数量
#define CAN_ZDW_BRAKE_NUM (1)
// 基础CAN ID
#define CAN_ZDW_BRAKE_CANID (0x121)
// CAN ID增量
#define CAN_ZDW_BRAKE_INCREMENT (0x02)

#define CAN_ZDW_BRAKE_CANCH (hcan1) // can通道
// 刹车器反馈数据结构体
typedef struct
{
	uint16_t position_value;  // 位置传感器数据
	uint16_t battery_voltage; // 电池电压
	uint16_t motor_current;	  // 电机电流
	uint16_t stall_flag;	  // 第一堵转标志位
	uint16_t error_code1;	  // 故障码1
	uint16_t error_code2;	  // 故障码2
} zdw_brake_feedback;

// 函数声明
void zdw_brake_get_feedback(CAN_RxHeaderTypeDef *head, uint8_t *data);
void zdw_brake_set_pressure(uint16_t val);
const zdw_brake_feedback *get_zdw_brake_data_point(void);
#endif
