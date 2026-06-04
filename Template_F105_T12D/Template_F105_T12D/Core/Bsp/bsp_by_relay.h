#ifndef BSP_BY_RELAY_H
#define BSP_BY_RELAY_H
#include "main.h"


#define MOS12V_1_Pin GPIO_PIN_0
#define MOS12V_1_GPIO_Port GPIOC
#define MOS12V_2_Pin GPIO_PIN_1
#define MOS12V_2_GPIO_Port GPIOC
#define MOS12V_3_Pin GPIO_PIN_2
#define MOS12V_3_GPIO_Port GPIOC
#define MOS12V_4_Pin GPIO_PIN_3
#define MOS12V_4_GPIO_Port GPIOC
#define MOS12V_5_Pin GPIO_PIN_4
#define MOS12V_5_GPIO_Port GPIOC
#define MOS12V_6_Pin GPIO_PIN_5
#define MOS12V_6_GPIO_Port GPIOC


#define RELAY_1_H HAL_GPIO_WritePin(MOS12V_1_GPIO_Port, MOS12V_1_Pin, GPIO_PIN_SET)
#define RELAY_1_L HAL_GPIO_WritePin(MOS12V_1_GPIO_Port, MOS12V_1_Pin, GPIO_PIN_RESET)

#define RELAY_2_H HAL_GPIO_WritePin(MOS12V_2_GPIO_Port, MOS12V_2_Pin, GPIO_PIN_SET)
#define RELAY_2_L HAL_GPIO_WritePin(MOS12V_2_GPIO_Port, MOS12V_2_Pin, GPIO_PIN_RESET)

#define RELAY_3_H HAL_GPIO_WritePin(MOS12V_3_GPIO_Port, MOS12V_3_Pin, GPIO_PIN_SET)
#define RELAY_3_L HAL_GPIO_WritePin(MOS12V_3_GPIO_Port, MOS12V_3_Pin, GPIO_PIN_RESET)

#define RELAY_4_H HAL_GPIO_WritePin(MOS12V_4_GPIO_Port, MOS12V_4_Pin, GPIO_PIN_SET)
#define RELAY_4_L HAL_GPIO_WritePin(MOS12V_4_GPIO_Port, MOS12V_4_Pin, GPIO_PIN_RESET)

#define RELAY_5_H HAL_GPIO_WritePin(MOS12V_5_GPIO_Port, MOS12V_5_Pin, GPIO_PIN_SET)
#define RELAY_5_L HAL_GPIO_WritePin(MOS12V_5_GPIO_Port, MOS12V_5_Pin, GPIO_PIN_RESET)

#define RELAY_6_H HAL_GPIO_WritePin(MOS12V_6_GPIO_Port, MOS12V_6_Pin, GPIO_PIN_SET)
#define RELAY_6_L HAL_GPIO_WritePin(MOS12V_6_GPIO_Port, MOS12V_6_Pin, GPIO_PIN_RESET)







void by_relay_Init(void);	// 北峪继电器初始化

void by_relay_output(uint16_t relay_statee);    // 继电器输出控制
void H_Bridge_1_UP(void);
void H_Bridge_1_DOWN(void);
void H_Bridge_1_STOP(void);
void H_Bridge_2_UP(void);
void H_Bridge_2_DOWN(void);
void H_Bridge_2_STOP(void);
#endif // BSP_BY_RELAY_H
