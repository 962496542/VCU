#ifndef __BSP_ZS_RELAY_H__
#define __BSP_ZS_RELAY_H__

#include "main.h"
#include "can.h"

#define CAN_ZS_CAN_REKAY_NUM (1)

#define CAN_ZS_CAN_REKAY_CANCH (hcan1) // can通道
#define CAN_ZS_CAN_REKAY_CANID (0x390) // 自动读取输入数值
#define DEVICE_INCREMENT 0x02          // 设备ID增量

typedef enum
{
	
  left_led = 1,   // 左转灯
  right_led,      // 右转灯
	reversing_light,// 倒车灯or倒车喇叭	
  brake_light,    // 刹车灯	
  low_beam,       // 近光灯
	horn,						// 喇叭	
	reservation,		// 预留
  electromagnetic, 	// 电磁刹	

  LED_TYPE_LENGHT,    // 结构体长度
} LED_TYPE_T;

void zs_canRelay_feedback_390(CAN_RxHeaderTypeDef *head, uint8_t *data);
void zs_canRelay_output(uint16_t val);
uint8_t getRelayState_zs(uint8_t relayBit);
void canSwSetSingle(uint8_t index, uint8_t val);
void setSingle(uint16_t val);      // 设置继电器组状态
uint16_t getSingle(void);              // 获取继电器组状态
const uint16_t *get_zs_can_relay_data_point(void);
uint8_t getGearState_zs(void);                          // 人工驾驶模式下获取档位状态
uint8_t getRelayBit(uint16_t relay, uint8_t relayBit);  // 获取双字节中第n位状态
uint8_t getRelaySwSingleBit(uint8_t relayBit);          // 获取继电器下发状态
#endif
