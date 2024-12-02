#include "motor.h"
#include "chassis_task.h"
#include "hg_motor.h"
#include "gl_motor.h"
#include "teemo_motor.h"
#include "pwmMotor.h"

extern CHASSIS_DEV_T chassisDev;




// PWM_MOTOR = 0,
// HG_DRV,
// GL_TURN,
// GL_BREAK,
// TEEMO_BREAK,
MOTOR_T  motorList[] = {
    {.info.type=PWM_MOTOR,.set = PWM_MotorSet},
    {.info.type=HG_DRV, .set = HG_motorSet, .registerGet = HG_addRecvCallBack},
    {.info.type=GL_TURN, .set = GL_turnMotorSet, .registerGet = GLturn_addRecvCallBack},
    {.info.type=GL_BREAK, .set = GL_brakeMotorSet, .registerGet = GLbrake_addRecvCallBack},
    {.info.type=TEEMO_BREAK, .set = TEEMO_motorSet, .registerGet = TEEMO_addRecvCallBack},
};

MOTOR_T * findMotorByType(Motor_CH_T type)
{
    for (size_t i = 0; i < sizeof(motorList)/sizeof(MOTOR_T); i++)
    {
        if(motorList[i].info.type == type)
            return &motorList[i];
    }
    return NULL;
}




