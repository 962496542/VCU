#include "bsp_by_relay.h"

void by_relay_Init(void) // 对继电器初始化
{
	GPIO_InitTypeDef GPIO_InitStructure;
	__HAL_RCC_GPIOC_CLK_ENABLE();
	GPIO_InitStructure.Pin = MOS12V_1_Pin | MOS12V_2_Pin | MOS12V_3_Pin | MOS12V_4_Pin | MOS12V_5_Pin | MOS12V_6_Pin;
	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP; //
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;

	HAL_GPIO_Init(GPIOC, &GPIO_InitStructure);
}

void H_Bridge_1_UP()
{
	RELAY_2_H;
	RELAY_1_L;
}
void H_Bridge_1_DOWN()
{
	RELAY_2_L;
	RELAY_1_H;
}
void H_Bridge_1_STOP()
{
	RELAY_1_L;
	RELAY_2_L;
}

void H_Bridge_2_UP()
{
	RELAY_3_H;
	RELAY_4_L;
}

void H_Bridge_2_DOWN()
{
	RELAY_3_L;
	RELAY_4_H;
}
void H_Bridge_2_STOP()
{
	RELAY_3_L;
	RELAY_4_L;
}

void by_relay_output(uint16_t relay_statee)
{
	if (relay_statee & 0x01)
		RELAY_1_H;
	else
		RELAY_1_L;

	if (relay_statee & 0x02)
		RELAY_2_H;
	else
		RELAY_2_L;

	if (relay_statee & 0x04)
		RELAY_3_H;
	else
		RELAY_3_L;

	if (relay_statee & 0x08)
		RELAY_4_H;
	else
		RELAY_4_L;

	if (relay_statee & 0x10)
		RELAY_5_H;
	else
		RELAY_5_L;

	if (relay_statee & 0x20)
		RELAY_6_H;
	else
		RELAY_6_L;
}