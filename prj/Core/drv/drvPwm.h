#ifndef __DRV_PWM_H__
#define __DRV_PWM_H__

#include "main.h"
#include "tim.h"
#include "can_opt.h"

typedef enum
{
    PA0 = 0,
    PA1,
    PA2,
    PA3,
    PA6,
    PA7,
    NONE,
}Motor_PWMCH_T;

typedef struct 
{
    GPIO_TypeDef * gpioPort;
    uint16_t  pin;
    TIM_HandleTypeDef * timHdlr;
    TIM_TypeDef * timPort;
    uint32_t  timCh;

}TIM_ATTR_T;


typedef struct 
{
    TIM_ATTR_T timAttr;
    uint8_t status;
    uint8_t freq;
    uint8_t max;
    uint8_t min;
}PWM_DEV_T;

extern PWM_DEV_T pwmDev[NONE];

extern void timGpioInit(void);
extern void pwmInitByOpt(VCU_OPT_T * opt);
extern void pwmSetPluse(uint8_t ch, int16_t pluse);
extern void pwmGetMaxMin(uint8_t ch, int16_t *max, int16_t *min);
#endif
