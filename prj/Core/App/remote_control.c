/**
  ****************************(C) COPYRIGHT 2022 康沃瑞****************************
  * @file       remote_control.c/h
  * @brief      遥控器处理，遥控器是通过类似SBUS的协议传输，利用DMA传输方式节约CPU
  *             资源，利用串口空闲中断来拉起处理函数，同时提供一些掉线重启DMA，串口
  *             的方式保证热插拔的稳定性。
  * @note       
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     Aug-9-2022     CWR              1. done
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ****************************(C) COPYRIGHT 2022 康沃瑞****************************
  */

#include "remote_control.h"
#include "usart.h"
#include "cmsis_os.h"
#include "string.h"
#include "detect_task.h"
#include "string.h"
#include "drvPwm.h"

//遥控器出错数据上限
#define RC_CHANNAL_ERROR_VALUE 1800

extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_rx;

extern UART_HandleTypeDef huart3;
extern DMA_HandleTypeDef hdma_usart3_rx;


//取正函数
static int16_t RC_abs(int16_t value);

/**
  * @brief          remote control protocol resolution
  * @param[in]      sbus_buf: raw data point
  * @param[out]     rc_ctrl: remote control data struct point
  * @retval         none
  */
/**
  * @brief          遥控器协议解析
  * @param[in]      sbus_buf: 原生数据指针
  * @param[out]     rc_ctrl: 遥控器数据指
  * @retval         none
  */

static void ibus_to_rc(volatile const uint8_t *sbus_buf, RC_ctrl_t *rc_ctrl);

static void sbus_to_rc(volatile const uint8_t *sbus_buf, RC_ctrl_t *rc_ctrl);	



void rcThroBrake(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(inputData > 50)
	{
		dev->thro = inputData*(dev->driveMotor[0].info.opt.max - dev->driveMotor[0].info.opt.min)/1000;
		dev->brake = 0;
	}
	else if(inputData < -50)
	{
		dev->thro = 0;
		dev->brake = -inputData*(dev->brakeMotor[0].info.opt.max - dev->brakeMotor[0].info.opt.min)/1000;
	}
	else
	{
		dev->brake = 0;
		dev->thro = 0;
	}
}

void rcThro(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(inputData > 50)
	{
		dev->gear = 0x5;//前进
		dev->thro = inputData*(dev->driveMotor[0].info.opt.max - dev->driveMotor[0].info.opt.min)/1000;
	}
	else if(inputData < -50)
	{
		dev->gear = 0x6;//后退
		dev->thro = inputData*(dev->driveMotor[0].info.opt.max - dev->driveMotor[0].info.opt.min)/1000;		
	}
	else
	{
		dev->thro = 0;		
	}
	
}

void rcBrake(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(inputData < -50)
	{
		dev->brake = -inputData*(dev->brakeMotor[0].info.opt.max - dev->brakeMotor[0].info.opt.min)/1000;
	}
	else
	{
		dev->brake = 0;
	}
}

void rcTurn(int16_t inputData, CHASSIS_DEV_T *dev)
{
	dev->angle = inputData*(dev->turnMotor[0].info.opt.max - dev->turnMotor[0].info.opt.min)/2000;
	dev->turnFlag = 0x1;
}

void rcPwmSet(uint8_t ch, int16_t inputData, CHASSIS_DEV_T *dev)
{
	int16_t val = 0,max,min;
	
	pwmGetMaxMin(ch, &max, &min);
	if(inputData > 50)
		val = inputData*(max- min)/2000;

	pwmSetPluse(ch, val);
}

void rcPA2PWM(int16_t inputData, CHASSIS_DEV_T *dev)
{
	rcPwmSet(2, inputData, dev);
}

void rcPA3PWM(int16_t inputData, CHASSIS_DEV_T *dev)
{
	rcPwmSet(3, inputData, dev);
}

void rcPA6PWM(int16_t inputData, CHASSIS_DEV_T *dev)
{
	rcPwmSet(4, inputData, dev);
}

void rcPA7PWM(int16_t inputData, CHASSIS_DEV_T *dev)
{
	rcPwmSet(5, inputData, dev);
}

RC_CH_CallBackFun chCallBackList[] = {
	NULL,
	rcThroBrake,
	rcThro,
	rcBrake,
	rcTurn,
	rcPA2PWM,
	rcPA3PWM,
	rcPA6PWM,
	rcPA7PWM,
};


void rcSwDirection(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(switch_is_up(inputData))
	{
		dev->gear = 0x5;
	}
	else if(switch_is_down(inputData))
	{
		dev->gear = 0x6;
	}
}

void rcSwPC0(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(switch_is_up(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET);
	}
	else if(switch_is_down(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET);
	}
}

void rcSwPC1(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(switch_is_up(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET);
	}
	else if(switch_is_down(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET);
	}
}

void rcSwPC2(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(switch_is_up(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	else if(switch_is_down(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_SET);
	}
}

void rcSwPC3(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(switch_is_up(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_RESET);
	}
	else if(switch_is_down(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_SET);
	}
}

void rcSwPC4(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(switch_is_up(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_RESET);
	}
	else if(switch_is_down(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET);
	}
}


void rcSwPC5(int16_t inputData, CHASSIS_DEV_T *dev)
{
	if(switch_is_up(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET);
	}
	else if(switch_is_down(inputData))
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
	}
}


RC_CH_CallBackFun swCallBackList[] = {
	NULL,
	rcSwDirection,   //前进后退档切换
	rcSwPC0,
	rcSwPC1,
	rcSwPC2,
	rcSwPC3,
	rcSwPC4,
	rcSwPC5,
};

RC_CH_CallBackFun varCallBackList[] = {
	NULL,
};


//remote control data 
//遥控器控制变量
RC_ctrl_t rc_ctrl;
extern CHASSIS_DEV_T chassisDev;

void rcHandle(void)
{
	for (size_t i = 0; i < 4; i++)
	{
		if(rc_ctrl.swCallBack[i] != NULL)
			rc_ctrl.swCallBack[i](rc_ctrl.rc.s[i], &chassisDev);
	}	
	for (size_t i = 0; i < 4; i++)
	{
		if(rc_ctrl.chCallBack[i] != NULL)
			rc_ctrl.chCallBack[i](rc_ctrl.rc.ch[i], &chassisDev);
	}

	for (size_t i = 0; i < 2; i++)
	{
		if(rc_ctrl.varCallBack[i] != NULL)
			rc_ctrl.varCallBack[i](rc_ctrl.rc.var[i], &chassisDev);
	}	

}

void rcInitByOpt(VCU_OPT_T * opt)
{
	rc_ctrl.chMax[0] = opt->rcOpt.chMaxOpt;
	rc_ctrl.chMax[1] = opt->rcOpt.ch1MaxOpt;
	rc_ctrl.chMax[2] = rc_ctrl.chMax[0];
	rc_ctrl.chMax[3] = rc_ctrl.chMax[1];

	rc_ctrl.chMin[0] = opt->rcOpt.chMinOpt;
	rc_ctrl.chMin[1] = opt->rcOpt.ch1MinOpt;
	rc_ctrl.chMin[2] = rc_ctrl.chMin[0];
	rc_ctrl.chMin[3] = rc_ctrl.chMin[1];

	for (size_t i = 0; i < 4; i++)
	{
		rc_ctrl.chOffest[i] = (rc_ctrl.chMin[i] + rc_ctrl.chMax[i])/2;
		rc_ctrl.chCallBack[i] = chCallBackList[opt->rcOpt.chTypeOpt[i]];
		rc_ctrl.swCallBack[i] = swCallBackList[opt->rcOpt.swTypeOpt[i]];
	}

	for (size_t i = 0; i < 2; i++)
	{
		rc_ctrl.varCallBack[i] = varCallBackList[opt->rcOpt.varTypeOpt[i]];
	}	

	rc_ctrl.swDown = opt->rcOpt.swDownOpt;
	rc_ctrl.swUp = opt->rcOpt.swUpOpt;
	rc_ctrl.swMid = opt->rcOpt.swMidOpt;

	rc_ctrl.varMax = opt->rcOpt.varMaxOpt;
	rc_ctrl.varMin = opt->rcOpt.varMinOpt;
	
	
}


void RC_unable(void)
{
    __HAL_UART_DISABLE(&huart1);
}
void RC_restart(uint16_t dma_buf_num)
{
    __HAL_UART_DISABLE(&huart1);
    __HAL_DMA_DISABLE(&hdma_usart1_rx);

    hdma_usart1_rx.Instance->CNDTR = dma_buf_num;

    __HAL_DMA_ENABLE(&hdma_usart1_rx);
    __HAL_UART_ENABLE(&huart1);

}


/**
  * @brief          get remote control data point
  * @param[in]      none
  * @retval         remote control data point
  */
/**
  * @brief          获取遥控器数据指针
  * @param[in]      none
  * @retval         遥控器数据指针
  */
const RC_ctrl_t *get_remote_control_point(void)
{
    return &rc_ctrl;
}


//判断遥控器数据是否出错，
uint8_t RC_data_is_error(void)
{
    //使用了go to语句 方便出错统一处理遥控器变量数据归零
    if (RC_abs(rc_ctrl.rc.ch[0]) > RC_CHANNAL_ERROR_VALUE)
    {
        goto error;
    }
    if (RC_abs(rc_ctrl.rc.ch[1]) > RC_CHANNAL_ERROR_VALUE)
    {
        goto error;
    }
    if (RC_abs(rc_ctrl.rc.ch[2]) > RC_CHANNAL_ERROR_VALUE)
    {
        goto error;
    }
    if (RC_abs(rc_ctrl.rc.ch[3]) > RC_CHANNAL_ERROR_VALUE)
    {
        goto error;
    }
    if (rc_ctrl.rc.s[0] == 0)
    {
        goto error;
    }
    if (rc_ctrl.rc.s[1] == 0)
    {
        goto error;
    }
	rc_ctrl.err = 0;
    return 0;

error:
    rc_ctrl.rc.ch[0] = 0;
    rc_ctrl.rc.ch[1] = 0;
    rc_ctrl.rc.ch[2] = 0;
    rc_ctrl.rc.ch[3] = 0;
    rc_ctrl.rc.s[0] = RC_SW_DOWN;
    rc_ctrl.rc.s[1] = RC_SW_DOWN;
    rc_ctrl.rc.s[2] = RC_SW_DOWN;
    rc_ctrl.rc.s[3] = RC_SW_DOWN;		
	rc_ctrl.err = 1;
    return 1;
}

void slove_RC_lost(void)
{
    RC_restart(SBUS_RX_BUF_NUM);
}
void slove_data_error(void)
{
    RC_restart(SBUS_RX_BUF_NUM);
}


//取正函数
static int16_t RC_abs(int16_t value)
{
    if (value > 0)
    {
        return value;
    }
    else
    {
        return -value;
    }
}


void rcRawToData(RC_ctrl_t *rc_ctrl)
{
	for (size_t i = 0; i < 4; i++)
	{
		rc_ctrl->rc.ch[i] = (rc_ctrl->raw.ch[i] - rc_ctrl->chOffest[i])*1000/(rc_ctrl->chOffest[i]-rc_ctrl->chMin[i]);  //最终通道值的范围为-1000~1000
		// if(rc_ctrl->rc.ch[i] > -20 && rc_ctrl->rc.ch[i] < 20)//忽视微小变动
		// {
		// 	rc_ctrl->rc.ch[i] = 0;
		// }
	}
	for (size_t i = 0; i < 4; i++)
	{
		if(rc_ctrl->raw.s[i] == rc_ctrl->swUp)
			rc_ctrl->rc.s[i] = RC_SW_UP;
		else if(rc_ctrl->raw.s[i] == rc_ctrl->swDown)
			rc_ctrl->rc.s[i] = RC_SW_DOWN;
		else if(rc_ctrl->raw.s[i] == rc_ctrl->swMid)
			rc_ctrl->rc.s[i] = RC_SW_MID;
		else
			rc_ctrl->err = 2;
	}	

}

/**
  * @brief          remote control protocol resolution
  * @param[in]      sbus_buf: raw data point
  * @param[out]     rc_ctrl: remote control data struct point
  * @retval         none
  */
/**
  * @brief          遥控器协议解析
  * @param[in]      sbus_buf: 原生数据指针
  * @param[out]     rc_ctrl: 遥控器数据指
  * @retval         none
  */

static void ibus_to_rc(volatile const uint8_t *sbus_buf, RC_ctrl_t *rc_ctrl)
{
    if (sbus_buf == NULL || rc_ctrl == NULL)
    {
        return;
    }  
		
	uint16_t sum = 0;
	for(int i=0; i<30; i++)
		sum += sbus_buf[i];
	sum ^= 0xFFFF;
	if((sbus_buf[0]==0x20&&sbus_buf[1]==0x40)&&(((uint8_t)sum == sbus_buf[30])&&((uint8_t)(sum>>8)==sbus_buf[31])))
	{
		rc_ctrl->raw.ch[0]  = ((int16_t)sbus_buf[2]  | (((int16_t)sbus_buf[3] & 0x0F) << 8 )) & 0x0FFF;
    	rc_ctrl->raw.ch[1]  = ((int16_t)sbus_buf[4]  | (((int16_t)sbus_buf[5] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->raw.ch[2]  = ((int16_t)sbus_buf[6]  | (((int16_t)sbus_buf[7] & 0x0F) << 8 )) & 0x0FFF;
    	rc_ctrl->raw.ch[3]  = ((int16_t)sbus_buf[8]  | (((int16_t)sbus_buf[9] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->raw.s[0]   = ((int16_t)sbus_buf[10] | (((int16_t)sbus_buf[11] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->raw.s[1]   = ((int16_t)sbus_buf[12] | (((int16_t)sbus_buf[13] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->raw.s[2]   = ((int16_t)sbus_buf[14] | (((int16_t)sbus_buf[15] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->raw.s[3]   = ((int16_t)sbus_buf[16] | (((int16_t)sbus_buf[17] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->raw.var[0] = ((int16_t)sbus_buf[18] | (((int16_t)sbus_buf[19] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->raw.var[1] = ((int16_t)sbus_buf[20] | (((int16_t)sbus_buf[21] & 0x0F) << 8 )) & 0x0FFF;
		
		rcRawToData(rc_ctrl);

	}

	RC_data_is_error();
		
}

static void sbus_to_rc(volatile const uint8_t *sbus_buf, RC_ctrl_t *rc_ctrl)
{
    if (sbus_buf == NULL || rc_ctrl == NULL)
    {
        return;
    }
   
//    rc_ctrl->rc.ch[0] = (sbus_buf[0] | (sbus_buf[1] << 8)) & 0x07ff;        //!< Channel 0
		
	rc_ctrl->raw.ch[2] = ((int16_t)sbus_buf[1] >> 0 | ((int16_t)sbus_buf[2] << 8 )) & 0x07FF;  															 //!< Channel 1
	rc_ctrl->raw.ch[1] = ((int16_t)sbus_buf[2] >> 3 | ((int16_t)sbus_buf[3] << 5 )) & 0x07FF; 																 //!< Channel 2
	rc_ctrl->raw.ch[0] =	((int16_t)sbus_buf[3] >> 6 | ((int16_t)sbus_buf[4] << 2 ) | (int16_t)sbus_buf[5] << 10 ) & 0x07FF; 	 //!< Channel 3
	rc_ctrl->raw.ch[3] = ((int16_t)sbus_buf[5] >> 1 | ((int16_t)sbus_buf[6] << 7 )) & 0x07FF;																 //!< Channel 4
	rc_ctrl->raw.s[0] =	((int16_t)sbus_buf[6] >> 4 | ((int16_t)sbus_buf[7] << 4 )) & 0x07FF;      													//!< SWA	
	rc_ctrl->raw.s[1] =	((int16_t)sbus_buf[7] >> 7 | ((int16_t)sbus_buf[8] << 1 ) | (int16_t)sbus_buf[9] << 9 ) & 0x07FF;   //!< SWB
	rc_ctrl->raw.s[2] =	((int16_t)sbus_buf[9] >> 2 | ((int16_t)sbus_buf[10] << 6 )) & 0x07FF;																//!< SWC
	rc_ctrl->raw.s[3] =	((int16_t)sbus_buf[10] >> 5 | ((int16_t)sbus_buf[11] << 3 )) & 0x07FF;															//!< SWD
	rc_ctrl->raw.var[0] = ((int16_t)sbus_buf[12] << 0 | ((int16_t)sbus_buf[13] << 8 )) & 0x07FF;
	rc_ctrl->raw.var[1] = ((int16_t)sbus_buf[13] >> 3 | ((int16_t)sbus_buf[14] << 5 )) & 0x07FF;	
	
	
	
	rcRawToData(rc_ctrl);		
		
	RC_data_is_error();
		
}



void  iBusCallBack(uint8_t *data, uint32_t len)
{
  if(len == IBUS_FRAME_LENGTH)
  {
    ibus_to_rc(data, &rc_ctrl);
  }
}

void  sBusCallBack(uint8_t *data, uint32_t len)
{
  if(len == SBUS_FRAME_LENGTH)
  {
    sbus_to_rc(data, &rc_ctrl);
  }
}

