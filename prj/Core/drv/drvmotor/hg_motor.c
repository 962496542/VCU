#include "hg_motor.h"
#include "chassis_task.h"
#include "cmsis_os.h"

extern CHASSIS_DEV_T chassisDev;

typedef struct 
{
    uint32_t sendId;
    uint32_t fbId;
}HG_MOTOR_ID;

HG_MOTOR_ID  HG_IdList[] = {
    {0x0CF89A27, 0x10F8109A},
    // {0x0CF88627, 0x10F8109A},
};


void HG_motorSet(MOTOR_INFO_T * info)
{
    uint8_t data[8] = {0};
    data[0] = 0x2a; //spped flag?
    data[1] = info->setInfo.gear;
    data[2] = (uint8_t)(info->setInfo.val & 0xff);
    data[3] = (uint8_t)((info->setInfo.val >> 8) &0xff);
    data[4] = 0;
    data[5] = 0;
    data[6] = 0x89;
    data[7] = 0x78;

    can_msg_send_ext(info->opt.canCh, info->opt.canId, data);
}

void HG_motorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg)
{
    MOTOR_T * motor = NULL;
    for (size_t i = 0; i < sizeof(HG_IdList)/sizeof(HG_MOTOR_ID); i++)
    {
        if(HG_IdList[i].fbId == canId)
        {
            motor = getMotorByCanId(&chassisDev, HG_IdList[i].sendId);
            break;
        }
    }
    if(motor != NULL)
    {
        if((msg[0]&0x03) == 0x01)
            motor->info.fbInfo.gear  = 0x55;
        else if((msg[0]&0x03) == 0x02)
            motor->info.fbInfo.gear  = 0xAA;
        else 
            motor->info.fbInfo.gear  = 0x00;        
        motor->info.fbInfo.state = msg[1]&0x03;
        motor->info.fbInfo.err = msg[3];            
        motor->info.fbInfo.speed = (msg[4] | ((int16_t)msg[5]<<8));
        motor->info.fbInfo.timestamp = xTaskGetTickCount();
    }
}

void HG_addRecvCallBack(uint8_t index, uint32_t canId)
{
    for (size_t i = 0; i < sizeof(HG_IdList)/sizeof(HG_MOTOR_ID); i++)
    {
        if(HG_IdList[i].sendId == canId)
        {
            addCanRecvCallback(index,HG_IdList[i].fbId,HG_motorGet);
        }
    } 
}


