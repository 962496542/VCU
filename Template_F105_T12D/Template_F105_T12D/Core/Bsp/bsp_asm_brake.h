#ifndef __BSP_ASM_BRAKE_H__
#define __BSP_ASM_BRAKE_H__
#include "main.h"
#include "can.h"
#define CAN_ASM_CAN_BRAKE_NUM (1)

#define CAN_ASM_CAN_BRAKE_CANCH (hcan1) // can通道
#define CAN_ASM_CAN_BRAKE_CANID (0x289) // 自动读取输入数值
#define DEVICE_INCREMENT 0x02           // 设备ID增量

typedef struct
{

  uint16_t temperature;               // 温度
  uint16_t masterCylinderPressure;    // 主缸压力
  uint16_t faultLevel;                // 故障等级
  uint16_t faultCode1;                // 故障代码1
  uint16_t faultCode2;                // 故障代码2
  uint8_t brakePedalPressed;          // 制动踏板是否被踩下
  uint8_t brakePedalPosition;         // 制动踏板开度
  uint8_t brakeTravel;                // 制动行程
  uint8_t brakeStatus;                // 刹车状态 无刹车 刹车中
  uint8_t workingStatus;              // 工作状态
  uint16_t lineControlPressure;       // 线控压力指令值
  uint16_t lineControlPressureTravel; // 线控压力行程值
} asm_brake_feedback;

void asm_brake_get_feedback(CAN_RxHeaderTypeDef *head, uint8_t *data);	// 制动电机获取反馈数据
void asm_brake_set_pressure(uint16_t val);	// 制动电机设置压力
const asm_brake_feedback *get_ams_brake_data_point(void);	// 获取制动电机反馈指针

#endif
