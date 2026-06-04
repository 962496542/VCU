#include "bsp_zs_relay.h"

// 继电器输入数据存储
uint16_t zs_canRelay_fb = 0;
uint16_t relaySwSingle = 0;	// 需要设置的继电器状态

// 按位设置
void canSwSetSingle(uint8_t index, uint8_t val) // index:1-16  val 0-1
{
    if (val == 0)
    {
        relaySwSingle = relaySwSingle & ~(1 << (index - 1)); // 清除对应位
    }
    else
    {
        relaySwSingle = relaySwSingle | (1 << (index - 1)); // 设置对应位
    }
}

// 按双字设置
void setSingle(uint16_t val)
{
	relaySwSingle = val;
}

// 获取继电器状态
uint16_t getSingle()
{
	return relaySwSingle;
}



// 获取继电器反馈数据
void zs_canRelay_feedback_390(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	zs_canRelay_fb = ((data[1] << 8) | data[0]);
}

void zs_canRelay_output(uint16_t val)
{
    // 通过CAN发送继电器控制值
    CAN_TxHeaderTypeDef chassis_tx_message;
    uint8_t data[8] = {0};
    uint32_t send_mail_box;

    chassis_tx_message.StdId = 0x190;
    chassis_tx_message.IDE = CAN_ID_STD;
    chassis_tx_message.RTR = CAN_RTR_DATA;
    chassis_tx_message.DLC = 0x08;

    // 发送前8位继电器状态
    data[0] = relaySwSingle;
    data[1] = relaySwSingle >> 8;
    data[2] = 0;
    data[3] = 0;
    data[4] = 0;
    data[5] = 0;
    data[6] = 0;
    data[7] = 0;

    // 发送CAN消息，带超时处理
    uint32_t delay = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&CAN_ZS_CAN_REKAY_CANCH) == 0)
    {
        if (HAL_GetTick() - delay > 20)
        {
            return;
        }
    };
    HAL_CAN_AddTxMessage(&CAN_ZS_CAN_REKAY_CANCH, &chassis_tx_message, data, &send_mail_box);
}
// 获取继电器x口状态
// index ：几号继电器组  relayBit 继电器组中的第几个(1-16)
uint8_t getRelayState_zs(uint8_t relayBit)
{
	uint16_t temp = 0;
	uint8_t flag = 0;
	relayBit = relayBit < 1 ? 1:relayBit;
	temp = zs_canRelay_fb & (1 << (relayBit - 1));
	flag = temp > 0 ? 1:0;
	return flag;
}
// 人工驾驶模式下获取车载旋钮档位状态
uint8_t getGearState_zs(void)
{
    uint8_t gear_state = 0;
    gear_state = zs_canRelay_fb & 0x0f; // 获取第前4位位
    return gear_state;
}

uint8_t getRelayBit(uint16_t relay, uint8_t relayBit)
{
	uint16_t temp = 0;
	uint8_t flag = 0;
	relayBit = relayBit < 1 ? 1:relayBit;
	temp = relay & (1 << (relayBit - 1));
	flag = temp > 0 ? 1:0;
	return flag;
}

// 获取继电器下发的Y的第几位
uint8_t getRelaySwSingleBit(uint8_t relayBit)
{
	uint16_t temp = 0;
	uint8_t flag = 0;
	relayBit = relayBit < 1 ? 1:relayBit;
	temp = relaySwSingle & (1 << (relayBit - 1));
	flag = temp > 0 ? 1:0;
	return flag;
}
