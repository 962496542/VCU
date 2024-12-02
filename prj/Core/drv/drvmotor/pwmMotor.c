#include "pwmMotor.h"
#include "chassis_task.h"
#include "cmsis_os.h"
#include "drvPwm.h"

void PWM_MotorSet(MOTOR_INFO_T * info)
{
    pwmSetPluse(info->opt.pwmCh, info->setInfo.val);
}


