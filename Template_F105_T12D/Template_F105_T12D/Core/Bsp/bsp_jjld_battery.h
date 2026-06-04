#ifndef __BSP_JJLD_BATTERY_H__
#define __BSP_JJLD_BATTERY_H__

#include "main.h"
#include "can.h"
#define CAN_JJLD_BATTERY_NUM (1)

#define CAN_JJLD_BATTERY_CANID (0x18FF28F4)
#define CAN_JJLD_BATTERY_INCREMENT (0x10)

typedef struct
{

	uint8_t charger_connected;			// 充电器是否连接
	uint8_t charging_status;			// 电池充电状态
	uint8_t under_voltage_status;		// 电池组亏电状态
	uint8_t ready_status;				// 电池组就绪状态
	uint8_t discharge_contactor_status; // 放电接触器状态
	uint8_t charge_contactor_status;	// 充电接触器状态
	uint8_t soc_percentage;				// SOC百分比
	int16_t pack_current;				// 电池组充放电电流
	int16_t pack_voltage;				// 电池组充放电总电压
	uint8_t capacity;					//	电池容量
	uint8_t voltage;					//	当前电压
	uint8_t current;					//	放电电流
	// uint8_t warning;					//	警告
	// 电池故障等级 00：无故障 01：1级故障（严重故障立即停车）
	// 						 02：2级故障（普通故障，限速50%）
	//						 03：3级故障（报警故障，报警）
	uint8_t err_level;	 //	故障等级
	uint8_t err_code;	 //	故障代码
} jjld_battery_feedback; // 电池数据

void jjld_battery_feedback_18FF28F4(CAN_RxHeaderTypeDef *head, uint8_t *data);
const jjld_battery_feedback *get_jjld_battery_data_point(void);

#endif // __BSP_JJLD_BATTERY_H__
