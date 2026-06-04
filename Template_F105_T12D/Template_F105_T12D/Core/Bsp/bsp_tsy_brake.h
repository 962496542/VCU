#ifndef __BSP_TSY_BRAKE_H__
#define __BSP_TSY_BRAKE_H__
#include "main.h"
#include "can.h"

#define TSY_BRAKE_CAN_SEND_ID1 0X154
#define TSY_BRAKE_CAN_SEND_ID2 0X164
// 刹车器反馈数据结构体
typedef struct
{
	uint8_t system_status;		  // 系统故障状态
	uint8_t DBS_TravelInitFlag;	  // 行程零位初始化成功标志位
	uint8_t DBS_PressureInitFlag; // 压力零位初始化成功标志位
	uint8_t DBS_Park_Warning;	  // 长时间刹车警告信号  正常工作；1：刹车时间超过5分钟。
	uint8_t DBSWorkMode;		  // 工作模式 0：线控模式，1：排气模式，2：踏板模式，5：故障模式（电流开环） 6：故障模式（停机）
	uint8_t MasterCylinderPress;  // 当前实际主缸压力反馈
	uint8_t PedalOpening;		  // 踏板开度反馈
	uint8_t DBS_Ref_Iq;			  // 实际电流
	uint8_t PedalFkag;			  // 踏板反馈状态0 踏板未连接 1踏板插入
	uint32_t FaultCode;			  // 故障代码
	uint8_t WaringCode1;		  // 143警告代码
	uint8_t WaringCode2;		  // 144警告代码
	uint8_t PcbTemperature;		  // 温度
	uint8_t InputVoltage;		  // 输入电压
} tsy_brake_feedback;

void tsy_brake_set_pressure(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Mode, uint32_t pressure); // 发送控制命令
void tsy_brake_feedback_142(CAN_RxHeaderTypeDef *head, uint8_t *data);										// 反馈报文1
void tsy_brake_feedback_143(CAN_RxHeaderTypeDef *head, uint8_t *data);										// 反馈报文2
void tsy_brake_feedback_144(CAN_RxHeaderTypeDef *head, uint8_t *data);										// 反馈报文3
const tsy_brake_feedback *get_tsy_brake_data_point(void);													// 获取刹车器数据指针
#endif
