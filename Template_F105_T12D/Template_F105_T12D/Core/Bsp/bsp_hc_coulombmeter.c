#include "bsp_hc_coulombmeter.h"

// 电池状态信息
battery_t battery_info[3] = { 0 };

/**
 * @brief 解析接收到的库仑计CAN 4A1报文数据
 * @param head: CAN接收头信息
 * @param data: 接收到的8字节数据
 */
void hc_coulombmeter_feedback_4A1(CAN_RxHeaderTypeDef* head, uint8_t* data) {
	if (0xA5 == data[0]) {
			battery_info[STARTER_BATTERY].SOC = data[1]; // 电量剩余百分比
			battery_info[STARTER_BATTERY].voltage = (uint16_t)(data[2] << 8 | data[3]) / 100.0f; // 电池电压，单位V
			battery_info[STARTER_BATTERY].remaining_capacity = ((int32_t)(data[4] << 24) | (data[5] << 16) | (data[6] << 8) | data[7]) / 1000.0f; // 电池电流，单位A,精度1mA 负值放电,正值充电  
	}
	else {
			battery_info[STARTER_BATTERY].current = ((int32_t)(data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3]) / 1000.0f; // 电池电流，单位A,精度1mA 负值放电,正值充电
			battery_info[STARTER_BATTERY].Remaining_time = (uint32_t)((data[4] << 16) | (data[5] << 8) | (data[6])); // 剩余时间，单位s
	}
	// 充电状态
	battery_info[STARTER_BATTERY].charging = battery_info[STARTER_BATTERY].current > 0 ? 1:0;
}


void power_battery_feedback_18FF28F4_ch1(CAN_RxHeaderTypeDef* head, uint8_t* data){
	battery_info[POWER_BATTERY_1].charging = ((data[0] >> 1) & 0x01);	// 电池充电状态 0未充电，1充电中
	battery_info[POWER_BATTERY_1].SOC = data[1];		   // SOC百分比
	battery_info[POWER_BATTERY_1].current = -(((data[3] << 8) | data[2]) - 5000) / 10.0f; // 放电电流
	battery_info[POWER_BATTERY_1].voltage = ((data[5] << 8) | data[4]) / 10.0f; // 当前电压
	battery_info[POWER_BATTERY_1].failure_level = data[6];                // 故障等级
	battery_info[POWER_BATTERY_1].failure_code = data[7];                 // 故障代码
}

void power_battery_feedback_18FF28F4_ch2(CAN_RxHeaderTypeDef* head, uint8_t* data){
	battery_info[POWER_BATTERY_2].charging = ((data[0] >> 1) & 0x01);	// 电池充电状态 0未充电，1充电中
	battery_info[POWER_BATTERY_2].SOC = data[1];		   // SOC百分比
	battery_info[POWER_BATTERY_2].current = -(((data[3] << 8) | data[2]) - 5000) / 10.0f; // 放电电流
	battery_info[POWER_BATTERY_2].voltage = ((data[5] << 8) | data[4]) / 10.0f; // 当前电压
	battery_info[POWER_BATTERY_2].failure_level = data[6];                // 故障等级
	battery_info[POWER_BATTERY_2].failure_code = data[7];                 // 故障代码
}

// 
void power_battery_feedback_100_ch1(CAN_RxHeaderTypeDef* head, uint8_t* data){
	battery_info[POWER_BATTERY_1].voltage = ( data[0] << 8 ) | data[1];
	int16_t current_temp  = ( data[2] << 8 ) | data[3];	
	battery_info[POWER_BATTERY_1].current = current_temp < 0 ? -current_temp:current_temp; 
	battery_info[POWER_BATTERY_1].charging = current_temp > 0 ? 1:0;
}
void power_battery_feedback_101_ch1(CAN_RxHeaderTypeDef* head, uint8_t* data)
{
	battery_info[POWER_BATTERY_1].SOC = ( data[4] << 8 ) | data[5];	// soc
}

// 获取电池数据指针
const battery_t* get_battery_data_point(void) {
    return battery_info;
}
