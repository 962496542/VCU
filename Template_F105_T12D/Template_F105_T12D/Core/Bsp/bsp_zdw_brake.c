#include "bsp_zdw_brake.h"
#include "detect_task.h"

// 刹车器反馈数据存储数组
zdw_brake_feedback zdw_brake_fb[CAN_ZDW_BRAKE_NUM];

/**
 * @brief 解析接收到的刹车器CAN反馈数据
 * @param head: CAN接收头信息
 * @param data: 接收到的8字节数据
 */
void zdw_brake_get_feedback(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    if (head->IDE == CAN_ID_STD) // 检查是否为标准帧
    {
        // 遍历所有刹车器设备，匹配CAN ID
        for (size_t i = 0; i < CAN_ZDW_BRAKE_NUM; i++)
        {
            if (head->StdId == (CAN_ZDW_BRAKE_CANID + i * CAN_ZDW_BRAKE_INCREMENT))
            {
                zdw_brake_fb[i].position_value = (data[0] << 8) | data[1]; // 位置传感器数据
                zdw_brake_fb[i].battery_voltage = data[2];                 // 电池电压
                zdw_brake_fb[i].motor_current = data[3];                   // 电机电流
                zdw_brake_fb[i].stall_flag = data[5];                      // 第一堵转标志位
                zdw_brake_fb[i].error_code1 = data[6];                     // 故障码1
                zdw_brake_fb[i].error_code2 = data[7];                     // 故障码2
            }
			detect_hook(MOTOR_BRAKE1_TOE);
        }
    }
}
void zdw_brake_set_pressure(uint16_t val)
{
    // 范围转换为87-287
    val = 0x87 + val * 0x200 / 1000;

    CAN_TxHeaderTypeDef chassis_tx_message;

    uint8_t data[8] = {0};
    uint32_t send_mail_box;
    // 设置CAN消息头，每个电机有唯一的CAN ID
    chassis_tx_message.StdId = 0x120;
    chassis_tx_message.IDE = CAN_ID_STD;
    chassis_tx_message.RTR = CAN_RTR_DATA;
    chassis_tx_message.DLC = 0x08;

    // 构建CAN数据帧
    data[0] = (val >> 8) & 0xff;
    data[1] = val & 0xff;
    data[2] = 0x60; // 设置刹车值
    data[3] = 0;
    data[4] = 0x0;
    data[5] = 0;
    data[6] = 0;
    data[7] = 0;
    // 等待CAN发送邮箱可用，超时时间20ms
    uint32_t delay = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&CAN_ZDW_BRAKE_CANCH) == 0)
    {
        if (HAL_GetTick() - delay > 20)
        {
            return;
        }
    };
    HAL_CAN_AddTxMessage(&CAN_ZDW_BRAKE_CANCH, &chassis_tx_message, data, &send_mail_box);
}
const zdw_brake_feedback *get_zdw_brake_data_point(void)
{
    return zdw_brake_fb;
}
