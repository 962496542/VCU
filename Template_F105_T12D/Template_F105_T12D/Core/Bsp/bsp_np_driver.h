#ifndef __BSP_NP_DRIVER_H__
#define __BSP_NP_DRIVER_H__

#include "main.h"
#include "can.h"


#define NP_DRIVE_CAN_SEND_ID1 0x101
#define NP_DRIVE_CAN_SEND_ID2 0x201
/**
 * @brief 电机驱动器状态结构体
 * 对应MCU_MSG1消息格式
 */
typedef struct {
	uint8_t  motor_enable;    // 电机使能状态 (0=停止, 1=启动)
	uint8_t  motion_mode;     // 运动模式 (0-3)
	uint8_t  working_mode;    // 工作模式
	float    phase_current;   // 相电流实际值峰值 (A)
	int16_t  actual_speed;    // 电机实际转速 (RPM)
	uint16_t DC_bus_voltage;  // 直流母线电压 (V)
	int16_t bus_current;      // 直流母线电流 (A)
	int8_t motor_temperature1; // 电机温度1 (℃)
	int8_t controller_temperature; // 控制器温度 (℃)
	uint16_t error_code;      // 错误代码
	uint8_t error_level;      // 错误等级
} np_driver_feedback;

void np_driver_set_speed(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Gear, float speed_kmh, uint8_t gear_ratio);
void np_driver_feedback_281(CAN_RxHeaderTypeDef *head, uint8_t *data);
void np_driver_feedback_291(CAN_RxHeaderTypeDef *head, uint8_t *data);
void np_driver_feedback_2C1(CAN_RxHeaderTypeDef *head, uint8_t *data);
void np_driver_feedback_381(CAN_RxHeaderTypeDef *head, uint8_t *data);
void np_driver_feedback_391(CAN_RxHeaderTypeDef *head, uint8_t *data);
void np_driver_feedback_3C1(CAN_RxHeaderTypeDef *head, uint8_t *data);
const np_driver_feedback *get_np_driver_data_point(void);
#endif
