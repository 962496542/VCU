#ifndef __BSP_ZS_ADC_H__
#define __BSP_ZS_ADC_H__

#include "main.h"
#include "can.h"
// #include "chassis_task.h"
// typedef struct{
//	uint8_t CAN_DEVICE_NUM;
//	uint32_t CAN_DEVICE_ID;
// }device;

#define CAN_ZS_ADC_NUM (1)

#define CAN_ZS_ADC_CAN_ID (0x301)

typedef struct
{
	uint16_t adc_ch1; //	通道1
	uint16_t adc_ch2; //	通道2
	uint16_t adc_ch3; //	通道3
	uint16_t adc_ch4; //	通道4
} zs_adc_feedback;

void zs_adc_get_feedback(CAN_RxHeaderTypeDef *head, uint8_t *data); // 获取通道数据
float zs_adc_toPercentage(uint8_t index, uint8_t ch);				// 将设备通道数据转换为百分比
const zs_adc_feedback *get_zs_adc_data_point(void);					// 获取模拟量采集模块数据指针
#endif
