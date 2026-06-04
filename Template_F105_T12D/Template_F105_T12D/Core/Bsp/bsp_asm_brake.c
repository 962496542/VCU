#include "bsp_asm_brake.h"

// 制动电机数据存储
asm_brake_feedback asm_brake_fb = {0};

// 获取制动电机反馈数据
void asm_brake_get_feedback(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    if (head->IDE == CAN_ID_STD)
    {
        for (size_t i = 0; i < CAN_ASM_CAN_BRAKE_NUM; i++)
        {
            if (head->StdId == (CAN_ASM_CAN_BRAKE_CANID + i * 0x02))
            {
                asm_brake_fb.brakePedalPosition = data[0];               // 制动踏板开度
                asm_brake_fb.brakeStatus = (data[1] >> 2) & 0x01;        // 刹车状态
                asm_brake_fb.workingStatus = (data[1] >> 4) & 0x0F;      // 工作状态
                asm_brake_fb.brakeTravel = data[2];                      // 制动踏板行程
                asm_brake_fb.brakePedalPressed = (data[3] >> 6) &0x04; // 制动踏板是否被踩下
                asm_brake_fb.faultCode1 = data[4];                       // 故障代码1
                asm_brake_fb.faultCode2 = data[5];                       // 故障代码2
                asm_brake_fb.masterCylinderPressure = data[6];           // 主缸压力
            }
            else if (head->StdId == 0x290)
            {
                asm_brake_fb.temperature = data[0];               // 温度
                asm_brake_fb.lineControlPressure = data[1];       // 线控压力指令值
                asm_brake_fb.lineControlPressureTravel = data[2]; // 线控压力行程值
                asm_brake_fb.faultLevel = data[6];                // 故障等级
            }
        }
    }
}

void asm_brake_set_pressure(uint16_t val)
{
		val = val * 60 / 1000;	//转换压力范围
    // 通过CAN发送继电器控制值
    CAN_TxHeaderTypeDef chassis_tx_message;
    uint8_t data[8] = {0};
    uint32_t send_mail_box;

    chassis_tx_message.StdId = 0x364;
    chassis_tx_message.IDE = CAN_ID_STD;
    chassis_tx_message.RTR = CAN_RTR_DATA;
    chassis_tx_message.DLC = 0x08;

    // 发送前8位继电器状态
    data[0] = val;
		
		// 使能
		if(0 == val)
			data[1] = 0x00;
		else
			data[1] = 0x01;
		
    data[2] = 0;
    data[3] = 0;
    data[4] = 0;
    data[5] = 0;
    data[6] = 0;
    data[7] = 0;

    // 发送CAN消息，带超时处理
    uint32_t delay = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&CAN_ASM_CAN_BRAKE_CANCH) == 0)
    {
        if (HAL_GetTick() - delay > 20)
        {
            return;
        }
    };
    HAL_CAN_AddTxMessage(&CAN_ASM_CAN_BRAKE_CANCH, &chassis_tx_message, data, &send_mail_box);
}
const asm_brake_feedback *get_ams_brake_data_point(void){
	return &asm_brake_fb;
}