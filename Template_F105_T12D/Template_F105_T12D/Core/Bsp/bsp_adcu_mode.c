#include "bsp_adcu_mode.h"

// adcu数据存储结构体
static adcu_mode_t adcu_mode_data[1] = { 0 };
/**
 * @brief          车辆运动控制帧
 * @param[in]     head: CAN消息头
 * @param[in]     data: CAN消息数据
 * @retval         none
 */
void adcu_get_data_20A(CAN_RxHeaderTypeDef* head, uint8_t* data) {
	adcu_mode_data->ADCU_canEnable = data[0] & 0x01;	// can控制使能
	adcu_mode_data->ADCU_speedKmh = (data[1] | (data[2] << 8)) * 0.1f;	// 速度km/h *0.1 换算
	adcu_mode_data->ADCU_angle = (int16_t)(data[3] | (data[4] << 8)) * -0.1f;	// 角度
	adcu_mode_data->ADCU_brake = data[5];	// 制动压力百分比
	adcu_mode_data->ADCU_gear = data[6] & 0x0F;	// 档位
	adcu_mode_data->ADCU_stop = (data[7]) & 0x01;	// 急停控制
	adcu_mode_data->ADCU_reset = (data[7] >> 1) & 0x01;	// 复位控制
}

/**
 * @brief          车辆灯光与电器控制帧
 * @param[in]     head: CAN消息头
 * @param[in]     data: CAN消息数据
 * @retval         none
 */
void adcu_get_data_20B(CAN_RxHeaderTypeDef* head, uint8_t* data) {
	adcu_mode_data->ADCU_leftLight = data[0] & 0x01;	// 左转灯
	adcu_mode_data->ADCU_rightLight = (data[0] >> 1) & 0x01;	// 右转灯
	adcu_mode_data->ADCU_reversingLight = (data[0] >> 2) & 0x01;	// 倒车灯
	adcu_mode_data->ADCU_brakeLight = (data[0] >> 3) & 0x01;	// 刹车灯
	adcu_mode_data->ADCU_lowBeam = (data[0] >> 4) & 0x01;	// 近光灯
	adcu_mode_data->ADCU_horn = (data[0] >> 5) & 0x01;	// 喇叭
	adcu_mode_data->ADCU_powerSwitch = (data[0] >> 6) & 0x01;	// 电源开关
	adcu_mode_data->ADCU_electromagnetic = (data[0] >> 7) & 0x01;	// 电磁阀
}

/**
 * @brief          车辆灯光与电器控制帧
 * @param[in]     head: CAN消息头
 * @param[in]     data: CAN消息数据
 * @retval         none
 */
void adcu_get_data_20C(CAN_RxHeaderTypeDef* head, uint8_t* data) {
	adcu_mode_data->ADCU_hazardLights = data[0] & 0x01;	// 双闪灯
}

/**
 * @brief          获取ADCU数据指针
 * @param[in]     none
 * @retval         adcu_mode_t类型的指针，指向ADCU数据存储结构体
 */
const adcu_mode_t* get_adcu_mode_data_point(void) {
	return &adcu_mode_data[0];
}