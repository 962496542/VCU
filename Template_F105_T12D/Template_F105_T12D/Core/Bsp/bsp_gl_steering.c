#include "bsp_gl_steering.h"
#include "detect_task.h"

gl_steering_feedback gl_steering_fb[CAN_GL_STEERING_NUM] = {0};

void gl_trreing_set_angle(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Mode, uint32_t angle)
{
    CAN_TxHeaderTypeDef chassis_tx_message;

    uint8_t data[8] = {0};
    uint32_t send_mail_box;
    chassis_tx_message.StdId = can_id;
    chassis_tx_message.IDE   = CAN_ID_STD;
    chassis_tx_message.RTR   = CAN_RTR_DATA;
    chassis_tx_message.DLC   = 0x08;

      // 人工驾驶模式下,默认第一个是手动专项
    if ((Chassis_Mode == Drive_Mode_Manual))
        data[0] = 0x00;  // 手动专项
    else
        data[0] = 0x01;  // 自动专项
		
    data[1] = (angle >> 8) & 0xff;
    data[2] = angle & 0xff;
    data[3] = 0x00;
    data[4] = 0x00;
    data[5] = 0x00;
    data[6] = 0x00;
    data[7] = 0x00;

    uint32_t delay = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&can_channel) == 0)
    {
        if (HAL_GetTick() - delay > 20)
        {
            return;
        }
    };
    HAL_CAN_AddTxMessage(&can_channel, &chassis_tx_message, data, &send_mail_box);
}

// 获取adc反馈数据
void gl_strreing_feedback_18f_ch1(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	int16_t        angle_temp       = 0;
	gl_steering_fb[0].mode          = (data[0] & 0x01) > 0 ? 1 : 0;  // 工作模式
	               angle_temp       = (data[2] | (data[1] << 8));    // 实际角度
	gl_steering_fb[0].angle         = angle_temp / 18.0f;
	gl_steering_fb[0].temperature   = data[6];
	gl_steering_fb[0].failure_level = data[7] & 0x07;                // 故障等级
	gl_steering_fb[0].failure_code  = (data[7] >> 3);                // 故障代码
}
void gl_strreing_feedback_18f_ch2(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	gl_steering_fb[1].mode = (data[0] & 0x01) > 0 ? 1 : 0;  // 工作模式

	gl_steering_fb[1].angle         = (data[2] | (data[1] << 8)) / 18.0f;  // 实际角度
	gl_steering_fb[1].temperature   = data[6];
	gl_steering_fb[1].failure_level = data[7] & 0x07;                      // 故障等级
	gl_steering_fb[1].failure_code  = (data[7] >> 3);                      // 故障代码
}
  /**
 * @brief          获取模拟量采集模块数据指针
 * @param[in]      none
 * @retval         模拟量采集模块
 * @details        返回当前模拟量数据的只读指针，供其他模块读取使用
 */
const gl_steering_feedback *get_gl_steering_data_point(void)
{
    return gl_steering_fb;
}
