#include "bsp_hg_driver.h"
#include "detect_task.h"
hg_driver_feedback hg_driver_fb[4] = {0};
static int32_t g_rpm = 0;      
// 海格电驱动器CAN ID列表
uint32_t hg_driver_canId_List[10][3] = {
    {0x0CF89A27, 0x10F8109A, 0x10F8108D},
    {0x0CF89027, 0x10F81090, 0x10F81083},
    {0x0CF88627, 0x10F81086, 0x10F81079},
    {0x0CF87C27, 0x10F8107C, 0x10F8106F},
    {0x0CF87227, 0x10F81072, 0x10F81065},
    {0x0CF86827, 0x10F81068, 0x10F8105B},
    {0x0CF85E27, 0x10F8105E, 0x10F81051},
    {0x0CF85427, 0x10F81054, 0x10F81047},
    {0x0CF84A27, 0x10F8104A, 0x10F8103D},
    {0x0CF84027, 0x10F81040, 0x10F81033}};

		/**
 * @brief 发送驱动控制命令
 * @param can_channel: CAN通道
 * @param can_id: 驱动器CAN ID
 * @param Chassis_Gear: 底盘档位
 * @param Pressure: 目标速度 [-10,10](km/h)
 * @param gear_ratio: 机械高低速档位 0 低速档, 1高速档
 */
void hg_driver_set_speed(CAN_HandleTypeDef can_channel, uint32_t can_id, uint8_t Chassis_Gear, float speed_kmh, uint8_t gear_ratio)
{
    CAN_TxHeaderTypeDef chassis_tx_message = {0};
    uint32_t send_mail_box = {0};
    int32_t speed_rpm = 0;
    chassis_tx_message.ExtId = can_id;     // 刹车器控制命令ID
    chassis_tx_message.IDE = CAN_ID_EXT;   // 标准帧
    chassis_tx_message.RTR = CAN_RTR_DATA; // 数据帧
    chassis_tx_message.DLC = 0x08;         // 数据长度8字节
    uint8_t data[8] = {0};

//		if(speed_kmh < 0)
//			speed_kmh = -speed_kmh;
    // 限制速度在设定范围内
		
		data[0] = 0x2A;
		switch(Chassis_Gear)
		{
			case Park:data[1] = 0x08; break;
			case Reverse:
			data[1] = 0x0E; 
			if (speed_kmh <= REVERSE_SPEED_LIMIT)	// 后退速度限制
			{
				speed_kmh = REVERSE_SPEED_LIMIT;
			}
			break;
			case Neutral:data[1] = 0x08; break;
			case Drive: data[1] = 0x0D;	
			if (speed_kmh >= SPEED_LIMIT)	// 前进速度限制
				speed_kmh = SPEED_LIMIT;
			break;
			default:data[1] = 0x08;break;
		}
		
		// 高低速
    if (gear_ratio == 0) // 低速档
    {
			speed_rpm = SPEED_TO_RPM_LOW_SPEED(speed_kmh); // 低速档
    }
    else if (gear_ratio == 1)
    {
			speed_rpm = SPEED_TO_RPM_HIGHT_SPEED(speed_kmh); // 高速档
    }

		// 设置冗余范围
		if(speed_rpm != 0)
			speed_rpm = speed_rpm + (ACCELERATION_COEFFICIENT - (speed_rpm % ACCELERATION_COEFFICIENT));
		else
			data[1] = 0x08;
		//		else if(speed_rpm < 50)
//			speed_rpm = 0;
		
		if(can_id == HG_DRIVE_CAN_SEND_ID1)
		{
			if(g_rpm < 0)
				g_rpm = 0;
			if(g_rpm < speed_rpm)
				g_rpm += ACCELERATION_COEFFICIENT;
			else if(speed_rpm == 0)
				g_rpm = 0;
			else if(g_rpm > speed_rpm)
				g_rpm -= DECELERATION_COEFFICIENT;			
		}

#if ACCELERATION_SWITCH
    data[2] = g_rpm & 0xFF;        // 目标速度低8位
    data[3] = (g_rpm >> 8) & 0xFF; // 目标速度高8位
#else
    data[2] = speed_rpm & 0xFF;        // 目标速度低8位
    data[3] = (speed_rpm >> 8) & 0xFF; // 目标速度高8位
#endif

    data[4] = 0;
    data[5] = 0;
    data[6] = 0;
    data[7] = 0;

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
		
// 驱动器反馈1_1
void hg_driver_feedback_10F8109A(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[0].fault_code = data[3];                   // 故障代码
	hg_driver_fb[0].motor_speed = (data[5] << 8) | data[4]; // 电机速度
}
// 驱动器反馈1_2
void hg_driver_feedback_10F8108D(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[0].voltage = (data[0] | (data[1] << 8));                // 电池电压
	hg_driver_fb[0].motor_current = (data[2] | (data[3] << 8));          // 电机电流
	hg_driver_fb[0].motor_temperature = (data[4] | (data[5] << 8));      // 电机温度
	hg_driver_fb[0].controller_temperature = (data[6] | (data[7] << 8)); // 控制器温度
}
// 驱动器反馈2_1
void hg_driver_feedback_10F81090(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[1].fault_code = data[3];                   // 故障代码
	hg_driver_fb[1].motor_speed = (data[5] << 8) | data[4]; // 电机速度
}
// 驱动器反馈2_2
void hg_driver_feedback_10F81083(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[1].voltage = (data[0] | (data[1] << 8));                // 电池电压
	hg_driver_fb[1].motor_current = (data[2] | (data[3] << 8));          // 电机电流
	hg_driver_fb[1].motor_temperature = (data[4] | (data[5] << 8));      // 电机温度
	hg_driver_fb[1].controller_temperature = (data[6] | (data[7] << 8)); // 控制器温度
}
// 驱动器反馈3_1
void hg_driver_feedback_10F81086(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[2].fault_code = data[3];                   // 故障代码
	hg_driver_fb[2].motor_speed = (data[5] << 8) | data[4]; // 电机速度
}
// 驱动器反馈3_2
void hg_driver_feedback_10F81079(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[2].voltage = (data[0] | (data[1] << 8));                // 电池电压
	hg_driver_fb[2].motor_current = (data[2] | (data[3] << 8));          // 电机电流
	hg_driver_fb[2].motor_temperature = (data[4] | (data[5] << 8));      // 电机温度
	hg_driver_fb[2].controller_temperature = (data[6] | (data[7] << 8)); // 控制器温度
}
// 驱动器反馈4_1
void hg_driver_feedback_10F8107C(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[3].fault_code = data[3];                   // 故障代码
	hg_driver_fb[3].motor_speed = (data[5] << 8) | data[4]; // 电机速度
}

// 驱动器反馈4_2
void hg_driver_feedback_0x10F8106F(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	hg_driver_fb[3].voltage = (data[0] | (data[1] << 8));                // 电池电压
	hg_driver_fb[3].motor_current = (data[2] | (data[3] << 8));          // 电机电流
	hg_driver_fb[3].motor_temperature = (data[4] | (data[5] << 8));      // 电机温度
	hg_driver_fb[3].controller_temperature = (data[6] | (data[7] << 8)); // 控制器温度
}
/// @brief 设置海格电驱动器速度
/// @param index 设备索引
/// @param val 速度值
//void hg_driver_set_speed(uint8_t index, short val)
//{
//    CAN_TxHeaderTypeDef chassis_tx_message;

//    uint8_t data[8] = {0};
//    uint32_t send_mail_box;
//    chassis_tx_message.ExtId = hg_driver_canId_List[index][0];
//    chassis_tx_message.IDE = CAN_ID_EXT;
//    chassis_tx_message.RTR = CAN_RTR_DATA;
//    chassis_tx_message.DLC = 0x08;

//    if (val > 0)
//    {
//        data[1] = 0x0d;
//    }
//    else if (val == 0)
//    {
//        data[1] = 0x08;
//    }
//    else
//    {
//        val = -val;
//        data[1] = 0x0e;
//    }

//    data[0] = 0x2a;
//    data[2] = val;
//    data[3] = val >> 8;

//    data[4] = 0;
//    data[5] = 0;
//    data[6] = 0;
//    data[7] = 0;

//    uint32_t delay = HAL_GetTick();
//    while (HAL_CAN_GetTxMailboxesFreeLevel(&CAN_HG_CAN_DRIVER_CANCH) == 0)
//    {
//        if (HAL_GetTick() - delay > 20)
//        {
//            return;
//        }
//    };
//    HAL_CAN_AddTxMessage(&CAN_HG_CAN_DRIVER_CANCH, &chassis_tx_message, data, &send_mail_box);
//}

/**
 * @brief          获取海格电驱动器反馈数据指针
 * @param[in]      none
 * @retval         海格电驱动器反馈数据
 * @details        该函数返回当前海格电驱动器的反馈数据指针
 */
const hg_driver_feedback *get_hg_driver_data_point(void)
{
    return hg_driver_fb;
}
