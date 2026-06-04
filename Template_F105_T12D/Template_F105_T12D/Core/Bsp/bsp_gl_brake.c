#include "bsp_gl_brake.h"

// 制动电机数据存储
gl_brake_feedback gl_brake_fb[2] = { 0 };

static int16_t g_brake = 0;
// 获取制动电机反馈数据
void gl_brake_feedback_289_ch1(CAN_RxHeaderTypeDef *head, uint8_t *data) {
  gl_brake_fb[0].masterCylinderPressure = data[0] / 10.0f;   //主缸压力反馈
	gl_brake_fb[0].failure_code = ( (data[4]<<8) | data[5] );	// 故障码
}
void gl_brake_feedback_289_ch2(CAN_RxHeaderTypeDef *head, uint8_t *data) {
  gl_brake_fb[1].masterCylinderPressure = data[0] / 10.0f;   //主缸压力反馈
	gl_brake_fb[1].failure_code = ( (data[4]<<8) | data[5] );	// 故障码
}
/**
 * @brief 发送刹车器控制命令
 * @param can_channel: CAN通道
 * @param can_id: 刹车器CAN ID
 * @param Chassis_Mode: 底盘工作模式
 * @param Pressure: 目标压力值 (0-1000) 自动换算
 */
void gl_brake_set_pressure(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Mode, uint32_t pressure) {
    uint16_t val = 0;

    // 通过CAN发送继电器控制值
    CAN_TxHeaderTypeDef chassis_tx_message;
    uint8_t data[8] = { 0 };
    uint32_t send_mail_box;

    chassis_tx_message.StdId = 0x364;
    chassis_tx_message.IDE = CAN_ID_STD;
    chassis_tx_message.RTR = CAN_RTR_DATA;
    chassis_tx_message.DLC = 0x08;

		if(pressure != 0)
			pressure = pressure - (BRAKING_ACCELERATION_COEFFICIENT - (val % BRAKING_ACCELERATION_COEFFICIENT));
		if(pressure >1000)
			pressure = 1000;
		
		if((can_id == GL_BRAKE_CAN_SEND_ID1))
		{
			if(g_brake < 0)
				g_brake = 0;
			if(g_brake < pressure)
				g_brake += BRAKING_ACCELERATION_COEFFICIENT;
			else if(pressure == 0)
				g_brake = 0;
			else if(g_brake > pressure)
				g_brake -= BRAKING_DECELERATION_COEFFICIENT;			
		}
		
		
		
//	  val = g_brake * 100 / 1000; // 转换压力范围
		
#if BRAKING_SWITCH
	data[0] = (uint8_t)(g_brake *0.1f);
#else
	data[0] = (uint8_t)(pressure * 0.1f);
#endif		
		
		
		
//	data[0] = val;
    data[1] = 0x00;
    data[2] = 0;
    data[3] = 0;
    data[4] = 0;
    data[5] = 0;
    data[6] = 0;
    data[7] = 0;

    // 发送CAN消息，带超时处理
    uint32_t delay = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&can_channel) == 0) {
        if (HAL_GetTick() - delay > 20) {
            return;
        }
    };
    HAL_CAN_AddTxMessage(&can_channel, &chassis_tx_message, data, &send_mail_box);
}


const gl_brake_feedback *get_gl_brake_data_point(void) {
    return gl_brake_fb;
}
