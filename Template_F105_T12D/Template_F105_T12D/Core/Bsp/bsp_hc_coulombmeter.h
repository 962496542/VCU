// 佛山宏晟电子 库仑计
#ifndef __BSP_HC_COULOMBMETER_H__
#define __BSP_HC_COULOMBMETER_H__
#include "main.h"
#include "can.h"

#define HC_COULOMBMETER_CAN_SEND_ID1 0X4A1
#define HC_COULOMBMETER_CAN_SEND_ID2 0X4B1
#define HC_COULOMBMETER_CAN_SEND_ID3 0X4C1



#define STARTER_BATTERY 0 // 启动电池索引
#define POWER_BATTERY_1 1 // 动力电池1索引
#define POWER_BATTERY_2 2 // 动力电池2索引


// 刹车器反馈数据结构体
typedef struct
{
	uint8_t SOC;//电量剩余百分比
	float voltage;// 电池电压，单位V,精度0.01V
	float current;// 电池电流，单位A,精度1mA 负值放电,正值充电
	float remaining_capacity;//剩余电量，单位mAh
	uint32_t Remaining_time;//剩余时间，单位s
	uint8_t charging;	// 充电状态
	uint8_t failure_level;	// 故障等级
	uint8_t failure_code;		// 故障码
} battery_t;

void power_battery_feedback_100_ch1(CAN_RxHeaderTypeDef* head, uint8_t* data);
void power_battery_feedback_101_ch1(CAN_RxHeaderTypeDef* head, uint8_t* data);
void hc_coulombmeter_feedback_4A1(CAN_RxHeaderTypeDef* head, uint8_t* data); // 解析库仑计CAN 4A1报文数据
void power_battery_feedback_18FF28F4_ch1(CAN_RxHeaderTypeDef* head, uint8_t* data);
void power_battery_feedback_18FF28F4_ch2(CAN_RxHeaderTypeDef* head, uint8_t* data);
const battery_t* get_battery_data_point(void);// 获取电池状态信息数据指针
#endif
