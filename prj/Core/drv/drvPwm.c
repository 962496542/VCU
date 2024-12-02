#include "drvPwm.h"


extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;

PWM_DEV_T pwmDev[NONE] = {
    {.timAttr = {GPIOA, GPIO_PIN_0, &htim2, TIM2, TIM_CHANNEL_1} },
    {.timAttr = {GPIOA, GPIO_PIN_1, &htim2, TIM2, TIM_CHANNEL_2} },
    {.timAttr = {GPIOA, GPIO_PIN_2, &htim2, TIM2, TIM_CHANNEL_3} },
    {.timAttr = {GPIOA, GPIO_PIN_3, &htim2, TIM2, TIM_CHANNEL_4} },
    {.timAttr = {GPIOA, GPIO_PIN_6, &htim3, TIM3, TIM_CHANNEL_1} },
    {.timAttr = {GPIOA, GPIO_PIN_7, &htim3, TIM3, TIM_CHANNEL_2} },
}; 

void pwmGetMaxMin(uint8_t ch, int16_t *max, int16_t *min)
{
    *max = pwmDev[ch].max;
    *min = pwmDev[ch].min;
}

void pwmSetPluse(uint8_t ch, int16_t pluse)
{
    __HAL_TIM_SetCompare(pwmDev[ch].timAttr.timHdlr, pwmDev[ch].timAttr.timCh, pluse);
}


void timGpioInit()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    for (size_t i = 0; i < NONE; i++)
    {
        if(pwmDev[i].status == 1)
        {
            GPIO_InitStruct.Pin = pwmDev[i].timAttr.pin;
            GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
            GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
            HAL_GPIO_Init(pwmDev[i].timAttr.gpioPort, &GPIO_InitStruct);            
        }
    }
}

void timMsInit()
{
    MX_TIM2_Init();
    MX_TIM3_Init();
}


void pwmInitByOpt(VCU_OPT_T * opt)
{
	int i = 0;
    uint8_t index;
	for(i=0; i < MOTOR_MAX_NUM; i++)
	{
        if(opt->motorOpt[i].enableStatus == 1 && opt->motorOpt[i].type == PWM_MOTOR) 
        {
            if(opt->motorOpt[i].ch != NONE)
            {
                index = opt->motorOpt[i].ch;
                pwmDev[index].status = 1;
                pwmDev[index].freq = opt->motorOpt[i].attr;
                pwmDev[index].max = opt->motorOpt[i].max;
                pwmDev[index].min = opt->motorOpt[i].min;
            }
        }
    }  
	for(i=0; i < PIN_PWM_NUM; i++) //´Ópa2¿ªÊ¼
	{
        index = i + 2;
        if(opt->pwmOpt[i].enableStatus == 1) 
        {
            pwmDev[index].status = 1;   
            pwmDev[index].freq = opt->pwmOpt[i].freq;
            pwmDev[index].max = opt->pwmOpt[i].max;
            pwmDev[index].min = opt->pwmOpt[i].min;
        }
    }     
    timMsInit();

}
