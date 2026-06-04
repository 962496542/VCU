#include "bsp_np_driver.h"
#include "detect_task.h"
// hg_driver_feedback hg_driver_fb[CAN_HG_DRIVER_NUM] = {0};

static uint8_t heart_beat = 0;            // 心跳信号
np_driver_feedback np_driver_fb[2] = {0}; // 南普电机反馈数据
/**
 * @brief 计算CAN消息的校验和
 * @param data 数据缓冲区
 * @param len 数据长度
 * @return 校验和值
 */
static uint8_t can_calculate_checksum(const uint8_t *data, uint8_t len)
{
    uint32_t checksum = 0;
    for (uint8_t i = 0; i < len; i++)
    {
        checksum += data[i];
    }
    return checksum ^ 0xFF;
}

/**
 * @brief 发送驱动控制命令
 * @param can_channel: CAN通道
 * @param can_id: 驱动器CAN ID
 * @param Chassis_Gear: 底盘档位
 * @param Pressure: 目标速度 [-10,10](km/h)
 * @param gear_ratio: 机械高低速档位 0 低速档, 1高速档
 */
void np_driver_set_speed(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Gear, float speed_kmh, uint8_t gear_ratio)
{
    CAN_TxHeaderTypeDef chassis_tx_message = {0};
    uint32_t send_mail_box = {0};
    int32_t speed_rpm = 0;
    chassis_tx_message.StdId = can_id;     // 刹车器控制命令ID
    chassis_tx_message.IDE = CAN_ID_STD;   // 标准帧
    chassis_tx_message.RTR = CAN_RTR_DATA; // 数据帧
    chassis_tx_message.DLC = 0x08;         // 数据长度8字节
    uint8_t data[8] = {0};

//    if (gear_ratio == 0) // 低速档
//    {
//        speed_rpm = SPEED_TO_RPM_LOW_SPEED(speed_kmh); // 低速档
//    }
//    else if (gear_ratio == 1)
//    {
//        speed_kmh = SPEED_TO_RPM_HIGHT_SPEED(speed_kmh); // 高速档
//    }
//    // 限制速度在设定范围内
//    if (speed_kmh >= SPEED_LIMIT)
//    {
//        speed_kmh = SPEED_LIMIT;
//    }
//    else if (speed_kmh <= REVERSE_SPEED_LIMIT)
//    {
//        speed_kmh = REVERSE_SPEED_LIMIT;
//    }

    data[0] = 0x00;
    switch (Chassis_Gear) // 驻车档
    {
    // case PARK: break;
    case Neutral:
        data[0] = 0xC8; // 空挡
        break;
    case Drive:
        data[0] = 0xC9;
        break; // 前进档
    case Reverse:
        data[0] = 0xCA;
        break; // 倒退档
    case Park:
        data[0] = 0x08;
        break; // 驻车档
    default:
        data[0] = 0x00;
        break;
    }
    data[1] = 0x00;           // 力矩模式低八位
    data[2] = 0x00;           // 力矩模式高八位
    data[3] = speed_rpm;      // 低八位
    data[4] = speed_rpm >> 8; // 高八位
    // data[5] = 0x00;           // 低速档
    if (gear_ratio == 1)
    {
        data[5] = 0x02; // 高速档
    }
    else
    {
        data[5] = 0x00; // 低速档
    }
    if (heart_beat >= 16)
        heart_beat = 0;
    else
        heart_beat++;
    data[6] = heart_beat << 4;                 // 生命信号
    data[7] = can_calculate_checksum(data, 7); // 校验和 sum(bytes[0..6])^0xff

    uint32_t delay = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&can_channel) == 0)
    {
        if (HAL_GetTick() - delay > 20)
        {
            return;
        }
    }
    HAL_CAN_AddTxMessage(&can_channel, &chassis_tx_message, data, &send_mail_box);
}

// 获取反馈
void np_driver_feedback_281(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    np_driver_fb[0].motor_enable = (data[0] >> 7) & 0x01;     // 电机使能状态
    np_driver_fb[0].motion_mode = (data[0] >> 4) & 0x03;      // 运动模式 (0-3)
    np_driver_fb[0].working_mode = (data[0] >> 2) & 0x03;     // 工作模式
    np_driver_fb[0].phase_current = (data[2] << 8) | data[1]; // 相电流实际值峰值 (A)
    np_driver_fb[0].actual_speed = (data[5] << 8) | data[4];  // 电机实际转速 (RPM)
}

void np_driver_feedback_291(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    np_driver_fb[0].DC_bus_voltage = (data[1] << 8) | data[0]; // 直流母线电压 (V)
    np_driver_fb[0].bus_current = (data[3] << 8) | data[2];    // 直流母线电流 (A)
    np_driver_fb[0].motor_temperature1 = data[4];              // 电机温度1 (℃)
    np_driver_fb[0].controller_temperature = data[5];          // 控制器温度 (℃)
}
void np_driver_feedback_2C1(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    np_driver_fb[0].error_code = (data[1] << 8) | data[0]; // 错误代码
    np_driver_fb[0].error_level = data[2];                 // 错误等级
}

// 第2台电机驱动器
void np_driver_feedback_381(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    np_driver_fb[1].motor_enable = (data[0] >> 7) & 0x01;     // 电机使能状态
    np_driver_fb[1].motion_mode = (data[0] >> 4) & 0x03;      // 运动模式 (0-3)
    np_driver_fb[1].working_mode = (data[0] >> 2) & 0x03;     // 工作模式
    np_driver_fb[1].phase_current = (data[2] << 8) | data[1]; // 相电流实际值峰值 (A)
    np_driver_fb[1].actual_speed = (data[5] << 8) | data[4];  // 电机实际转速 (RPM)
}

void np_driver_feedback_391(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    np_driver_fb[1].DC_bus_voltage = (data[1] << 8) | data[0]; // 直流母线电压 (V)
    np_driver_fb[1].bus_current = (data[3] << 8) | data[2];    // 直流母线电流 (A)
    np_driver_fb[1].motor_temperature1 = data[4];              // 电机温度1 (℃)
    np_driver_fb[1].controller_temperature = data[5];          // 控制器温度 (℃)
}
void np_driver_feedback_3C1(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    np_driver_fb[1].error_code = (data[1] << 8) | data[0]; // 错误代码
    np_driver_fb[1].error_level = data[2];                 // 错误等级
}

/**
 * @brief          获取南普电驱动器反馈数据指针
 * @param[in]      none
 * @retval         南普电驱动器反馈数据
 * @details        该函数返回当前南普电驱动器的反馈数据指针
 */
const np_driver_feedback *get_np_driver_data_point(void)
{
    return np_driver_fb;
}
