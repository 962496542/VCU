#ifndef __BSP_ADCU_MODE_H__
#define __BSP_ADCU_MODE_H__
#include "main.h"
#include "can.h"
#include "detect_task.h"
typedef struct {
	uint8_t ADCU_canEnable;	// can控制使能
	float ADCU_speedKmh;// 速度km/h
	float ADCU_angle;// 角度 左转正,右转负

	uint8_t ADCU_brake;//制动压力百分比
	uint8_t ADCU_gear;// 档位
	uint8_t ADCU_stop;// 急停控制
	uint8_t ADCU_reset;// 复位控制

	uint8_t ADCU_leftLight;// 左转灯
	uint8_t ADCU_rightLight;// 右转灯
	uint8_t ADCU_reversingLight;// 倒车灯
	uint8_t ADCU_brakeLight;// 刹车灯
	uint8_t ADCU_lowBeam;// 近光灯
	uint8_t ADCU_horn;// 喇叭
	uint8_t ADCU_powerSwitch;// 电源开关
	uint8_t ADCU_electromagnetic;// 电磁阀
	uint8_t ADCU_hazardLights;// 双闪灯
} adcu_mode_t;

void adcu_get_data_20A(CAN_RxHeaderTypeDef *head, uint8_t *data); // 获取ADCU数据
void adcu_get_data_20B(CAN_RxHeaderTypeDef *head, uint8_t *data); // 获取ADCU数据
//void adcu_get_data_201(CAN_RxHeaderTypeDef* head, uint8_t* data);
//void adcu_get_data_202(CAN_RxHeaderTypeDef* head, uint8_t* data);
//void adcu_get_data_203(CAN_RxHeaderTypeDef* head, uint8_t* data);
const adcu_mode_t* get_adcu_mode_data_point(void);                // 获取ADCU数据指针

#endif
