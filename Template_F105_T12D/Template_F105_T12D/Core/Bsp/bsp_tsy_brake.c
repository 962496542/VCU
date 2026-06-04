#include "bsp_tsy_brake.h"

// 刹车器反馈数据存储数组
tsy_brake_feedback tsy_brake_fb[2] = {0};
/**
 * @brief 发送刹车器控制命令
 * @param can_channel: CAN通道
 * @param can_id: 刹车器CAN ID
 * @param Chassis_Mode: 底盘工作模式
 * @param Pressure: 目标压力值 (0-1000) 自动换算为0-100
 */
void tsy_brake_set_pressure(CAN_HandleTypeDef can_channel, uint16_t can_id, uint8_t Chassis_Mode, uint32_t pressure)
{
    CAN_TxHeaderTypeDef chassis_tx_message;
	
    uint32_t send_mail_box;
	
    chassis_tx_message.StdId = can_id;     // 刹车器控制命令ID
    chassis_tx_message.IDE = CAN_ID_STD;   // 标准帧
    chassis_tx_message.RTR = CAN_RTR_DATA; // 数据帧
    chassis_tx_message.DLC = 0x08;         // 数据长度8字节
	
    uint8_t data[8] = {0};

    data[0] = 0x01; // 使能信号控制字节，固定为1
    // 刹车器工作模式设置

    // Pressure: 目标压力值，范围0-1000，对应0-100%
    if (pressure > 1000)
    {
        pressure = 1000;
    }
    pressure /= 10; // 转换为0-100
    // 根据底盘模式设置刹车器工作模式和目标压力
    if (Chassis_Mode == Drive_Mode_Manual)
    {
        data[1] = 2; // 踏板模式
        data[2] = 0;
    }
    else // 0-线控模式，1-排气模式，2-踏板模式
    {
        data[1] = 0;        // 线控模式
        data[2] = pressure; // 低字节
    }
    // 排气模式
    // else
    // {
    //     data[1] = 0x01;  // 1-排气模式
    //     data[2] = 0;
    // }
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
    }
    HAL_CAN_AddTxMessage(&can_channel, &chassis_tx_message, data, &send_mail_box);
    //    if (can_channel == 2)
    //    {
    //        uint32_t delay = HAL_GetTick();
    //        while (HAL_CAN_GetTxMailboxesFreeLevel(&CAN_CHANNEL_2) == 0)
    //        {
    //            if (HAL_GetTick() - delay > 20)
    //            {
    //                return;
    //            }
    //        }
    //        HAL_CAN_AddTxMessage(&CAN_CHANNEL_2, &chassis_tx_message, data, &send_mail_box);
    //    }
    //    else
    //    {
    //        uint32_t delay = HAL_GetTick();
    //        while (HAL_CAN_GetTxMailboxesFreeLevel(&CAN_CHANNEL_1) == 0)
    //        {
    //            if (HAL_GetTick() - delay > 20)
    //            {
    //                return;
    //            }
    //        }
    //        HAL_CAN_AddTxMessage(&CAN_CHANNEL_1, &chassis_tx_message, data, &send_mail_box);
    //    }
}
/**
 * @brief 解析接收到的刹车器CAN142报文数据
 * @param head: CAN接收头信息
 * @param data: 接收到的8字节数据
 */
void tsy_brake_feedback_142(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    // 解析数据字节0: 工作模式和故障状态
    tsy_brake_fb[0].system_status = data[0] & 0x03;               // 系统故障状态
    tsy_brake_fb[0].DBS_TravelInitFlag = (data[0] >> 2) & 0x01;   // 行程零位初始化成功标志位
    tsy_brake_fb[0].DBS_PressureInitFlag = (data[0] >> 3) & 0x01; // 压力零位初始化成功标志位
    tsy_brake_fb[0].DBS_Park_Warning = (data[0] >> 6) & 0x03;     // 长时间刹车警告信号

    tsy_brake_fb[0].DBSWorkMode = (data[1]); // 工作模式

    tsy_brake_fb[0].MasterCylinderPress = data[3];     // 当前实际主缸压力反馈
    tsy_brake_fb[0].PedalOpening = data[4];            // 踏板开度反馈
    tsy_brake_fb[0].DBS_Ref_Iq = data[5];              // 实际电流
    tsy_brake_fb[0].PedalFkag = (data[6] >> 7) & 0x01; // 踏板是否接入
}
/**
 * @brief 解析接收到的刹车器CAN143报文数据
 * @param head: CAN接收头信息
 * @param data: 接收到的8字节数据
 */
void tsy_brake_feedback_143(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    tsy_brake_fb[0].FaultCode = data[2] << 16 | data[1] << 8 | data[0]; // 故障代码
    tsy_brake_fb[0].WaringCode1 = data[3];                              // 143警告代码
}
/**
 * @brief 解析接收到的刹车器CAN144报文数据
 * @param head: CAN接收头信息
 * @param data: 接收到的8字节数据
 */
void tsy_brake_feedback_144(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    tsy_brake_fb[0].WaringCode2 = data[1] << 8 | data[0]; // 144警告代码
    tsy_brake_fb[0].PcbTemperature = data[3];             // 温度
    tsy_brake_fb[0].InputVoltage = data[4];               // 输入电压
}

// 获取刹车器数据指针
const tsy_brake_feedback *get_tsy_brake_data_point(void)
{
    return tsy_brake_fb;
}
