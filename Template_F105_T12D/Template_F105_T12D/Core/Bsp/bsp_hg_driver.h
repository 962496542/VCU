#ifndef __BSP_HG_DRIVER_H__
#define __BSP_HG_DRIVER_H__

#include "main.h"
#include "can.h"
#define CAN_HG_DRIVER_NUM (1)

// 缓启动开关
#define ACCELERATION_SWITCH 1
// 加速度系数
#define ACCELERATION_COEFFICIENT 10
// 减速度系数
#define DECELERATION_COEFFICIENT 10	// 减速度系数

#define SPEED_LIMIT 30.0f		  // 驱动器速度限制(km/h)

#define REVERSE_SPEED_LIMIT -3.0f //  驱动器倒车速度限制(km/h)


#define HG_DRIVE_CAN_SEND_ID1 0x0CF89A27
#define HG_DRIVE_CAN_SEND_ID2 0x0CF89027
#define HG_DRIVE_CAN_SEND_ID3 0x0CF88627
#define HG_DRIVE_CAN_SEND_ID4 0x0CF87C27
#define CAN_HG_CAN_DRIVER_CANCH (hcan1) // can通道

typedef struct
{
	uint8_t mode;				  // 工作模式
	uint8_t throttle;			  // 油门开度
	uint8_t fault_code;			  // 故障代码
	short motor_speed;			  // 电机转速
	short voltage;				  // 电池电压
	short motor_current;		  // 电机电流
	short motor_temperature;	  // 电机温度
	short controller_temperature; // 控制器温度
	uint8_t warning;			  //	警告
	uint8_t over_temperature;	  //	过温
	short angle;				  // 实际角度
} hg_driver_feedback;			  // 驱动电机反馈数据

void hg_driver_set_speed(CAN_HandleTypeDef can_channel, uint32_t can_id, uint8_t Chassis_Gear, float speed_kmh, uint8_t gear_ratio);

void hg_driver_feedback_10F8109A(CAN_RxHeaderTypeDef *head, uint8_t *data);
void hg_driver_feedback_10F8108D(CAN_RxHeaderTypeDef *head, uint8_t *data);

void hg_driver_feedback_10F81090(CAN_RxHeaderTypeDef *head, uint8_t *data);
void hg_driver_feedback_10F81083(CAN_RxHeaderTypeDef *head, uint8_t *data);

void hg_driver_feedback_10F81086(CAN_RxHeaderTypeDef *head, uint8_t *data);
void hg_driver_feedback_10F81079(CAN_RxHeaderTypeDef *head, uint8_t *data);

void hg_driver_feedback_10F8107C(CAN_RxHeaderTypeDef *head, uint8_t *data);
void hg_driver_feedback_10F8106F(CAN_RxHeaderTypeDef *head, uint8_t *data);


const hg_driver_feedback *get_hg_driver_data_point(void);
#endif
