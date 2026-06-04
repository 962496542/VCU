#ifndef __BSP_GL_STEERING_H__
#define __BSP_GL_STEERING_H__

#include "main.h"
#include "can.h"
#define CAN_GL_STEERING_NUM (2)
#define GL_STEERING_CAN_SEND_ID1 (0X314)
#define GL_STEERING_CAN_SEND_ID2 (0X324)

#define GL_STEERING_CAN_FEEDBACK_ID1 (0x18f)
#define GL_STEERING_CAN_FEEDBACK_ID2 (0x19f)

typedef struct
{
	uint8_t mode;			  //	工作模式
	uint8_t failure_code;			  //	故障代码
	uint8_t failure_level;		  //	故障等级
	uint8_t temperature; //	过温
	float angle;			  // 实际角度
} gl_steering_feedback;		  // 转向机数据
void gl_trreing_set_angle(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Mode, uint32_t angle);
void gl_strreing_feedback_18f_ch1(CAN_RxHeaderTypeDef *head, uint8_t *data);
void gl_strreing_feedback_18f_ch2(CAN_RxHeaderTypeDef *head, uint8_t *data);
const gl_steering_feedback *get_gl_steering_data_point(void);
#endif
