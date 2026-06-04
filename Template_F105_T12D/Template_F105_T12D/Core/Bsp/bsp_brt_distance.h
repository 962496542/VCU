#ifndef __DISTANCE_H__
#define __DISTANCE_H__
#include "main.h"
#include "can.h"


#define CAN_DISTANCE_CH (hcan2)	//距离传感器can通道
#define CAN_DISTANCE_NUM  (4) 	//距离传感器数量

#define CAN_DISTANCE_BASE_ID  (0x05) //距离传感器的基址 分布顺序50左前、51左后、52右前、52右后

void BriterDistance_distance_to_zero(); // 将所右传感器位置数据标零
void brt_dictance_feedback_05(CAN_RxHeaderTypeDef *head, uint8_t *data);// 获取当前距离
const float *get_distance_point(void);// 获取当前数据指针

#endif