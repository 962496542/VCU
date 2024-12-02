#include "gl_motor.h"
#include "chassis_task.h"
#include "cmsis_os.h"

extern CHASSIS_DEV_T chassisDev;

typedef struct 
{
    uint32_t sendId;
    uint32_t fbId;
}GL_TURN_MOTOR_ID;

GL_TURN_MOTOR_ID  GL_turnIdList[] = {
    {0x314, 0x18F},
    {0x324, 0x19F},
};


void GL_turnMotorSet(MOTOR_INFO_T * info)
{
    uint8_t data[8] = {0};
    data[0] = info->setInfo.flag;   //     
    data[1] = (uint8_t)(info->setInfo.val) & 0xff;
    data[2] = (uint8_t)(info->setInfo.val>>8) & 0xff;

    can_msg_send_std(info->opt.canCh, info->opt.canId, data);
}

void GL_turnMotorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg)
{
    MOTOR_T * motor = NULL;
    for (size_t i = 0; i < sizeof(GL_turnIdList)/sizeof(GL_TURN_MOTOR_ID); i++)
    {
        if(GL_turnIdList[i].fbId == canId)
        {
            motor = getMotorByCanId(&chassisDev, GL_turnIdList[i].sendId);
            break;
        }
    }
    if(motor != NULL)
    {       
        motor->info.fbInfo.state = msg[0];
        motor->info.fbInfo.angle = (msg[2]|((int16_t)msg[1]<<8));;            
        motor->info.fbInfo.timestamp = xTaskGetTickCount();
    }
}

typedef struct 
{
    uint32_t sendId;
    uint32_t fbId;
}GL_BRAKE_MOTOR_ID;

GL_BRAKE_MOTOR_ID  GL_brakeIdList[] = {
    {0x364, 0x289},
};


void GL_brakeMotorSet(MOTOR_INFO_T * info)
{
    uint8_t data[8] = {0};
    data[0] = (uint8_t)info->setInfo.val;   //
    data[1] = 0x1;

    can_msg_send_std(info->opt.canCh, info->opt.canId, data);
}


void GL_brakeMotorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg)
{
    MOTOR_T * motor = NULL;
    for (size_t i = 0; i < sizeof(GL_brakeIdList)/sizeof(GL_BRAKE_MOTOR_ID); i++)
    {
        if(GL_brakeIdList[i].fbId == canId)
        {
            motor = getMotorByCanId(&chassisDev, GL_brakeIdList[i].sendId);
            break;
        }
    }
    if(motor != NULL)
    {       
        motor->info.fbInfo.state = msg[0];
        motor->info.fbInfo.angle = (msg[2]|((int16_t)msg[1]<<8));;            
        motor->info.fbInfo.timestamp = xTaskGetTickCount();
    }
}

void GLturn_addRecvCallBack(uint8_t index, uint32_t canId)
{
    for (size_t i = 0; i < sizeof(GL_turnIdList)/sizeof(GL_TURN_MOTOR_ID); i++)
    {
        if(GL_turnIdList[i].sendId == canId)
        {
            addCanRecvCallback(index,GL_turnIdList[i].fbId,GL_turnMotorGet);
        }
    }      
}

void GLbrake_addRecvCallBack(uint8_t index, uint32_t canId)
{
    for (size_t i = 0; i < sizeof(GL_brakeIdList)/sizeof(GL_BRAKE_MOTOR_ID); i++)
    {
        if(GL_brakeIdList[i].sendId == canId)
        {
            addCanRecvCallback(index,GL_brakeIdList[i].fbId,GL_brakeMotorGet);
        }
    } 
}
