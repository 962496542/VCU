#include "teemo_motor.h"
#include "chassis_task.h"
#include "cmsis_os.h"

extern CHASSIS_DEV_T chassisDev;

typedef struct 
{
    uint32_t sendId;
    uint32_t fb1Id;
    uint32_t fb2Id;
}TEEMO_MOTOR_ID;

TEEMO_MOTOR_ID  TEEMO_IdList[] = {
    {0X154, 0X142, 0x143},
};


void TEEMO_motorSet(MOTOR_INFO_T * info)
{
    uint8_t data[8] = {0};
    data[0] = info->setInfo.flag;   //
    data[1] = (uint8_t)(info->setInfo.val) & 0xff;
    data[1] = (uint8_t)(info->setInfo.val>>8) & 0xff;

    can_msg_send_std(info->opt.canCh, info->opt.canId, data);
}

void TEEMO_motorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg)
{
    MOTOR_T * motor = NULL;
    int i;
    for ( i = 0; i < sizeof(TEEMO_IdList)/sizeof(TEEMO_MOTOR_ID); i++)
    {
        if(TEEMO_IdList[i].fb1Id == canId || TEEMO_IdList[i].fb2Id == canId)
        {
            motor = getMotorByCanId(&chassisDev, TEEMO_IdList[i].sendId);
            break;
        }
    }
    if(motor != NULL)
    {
        if(TEEMO_IdList[i].fb1Id == canId)
        {

        }
        else if(TEEMO_IdList[i].fb2Id == canId)
        {

        }
    }
}


void TEEMO_addRecvCallBack(uint8_t index, uint32_t canId)
{
    for (size_t i = 0; i < sizeof(TEEMO_IdList)/sizeof(TEEMO_MOTOR_ID); i++)
    {
        if(TEEMO_IdList[i].sendId == canId)
        {
            addCanRecvCallback(index,TEEMO_IdList[i].fb1Id,TEEMO_motorGet);
            addCanRecvCallback(index,TEEMO_IdList[i].fb2Id,TEEMO_motorGet);
        }
    } 
}
