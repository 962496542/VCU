#ifndef __BSP_GL_BRAKE_H__
#define __BSP_GL_BRAKE_H__
#include "main.h"
#include "can.h"
#define CAN_GL_CAN_BRAKE_NUM (1)

#define GL_BRAKE_CAN_SEND_ID1 (0x364) // 刹车器CAN ID1
#define CAN_GL_CAN_BRAKE_CANCH (hcan1) // can通道

//缓减速开关
#define BRAKING_SWITCH	0
// 加压系数
#define BRAKING_ACCELERATION_COEFFICIENT 10
// 减压系数
#define BRAKING_DECELERATION_COEFFICIENT 10


typedef struct
{

  float masterCylinderPressure;    // 主缸压力
  uint8_t brake_light_status; 				// 刹车灯状态
  uint8_t workingStatus;      				// 工作状态
  uint16_t failure_code;                	// 故障代码1
} gl_brake_feedback;

void gl_brake_set_pressure(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Mode, uint32_t pressure);	// 制动电机设置压力
void gl_brake_feedback_289_ch1(CAN_RxHeaderTypeDef *head, uint8_t *data);	// 制动电机获取反馈数据
void gl_brake_feedback_289_ch2(CAN_RxHeaderTypeDef *head, uint8_t *data);
const gl_brake_feedback* get_gl_brake_data_point(void) ;	// 获取制动电机反馈指针

#endif
