/**
  ****************************(C) COPYRIGHT 2016 DJI****************************
  * @file       chassis_task.c/h
  * @brief      µ×ÅÌ¿ØÖÆÈÎÎñ
	*
  * @note       
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     Aug-24-2022     ¿µÎÖÈð           1. done
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ****************************(C) COPYRIGHT 2022 ¿µÎÖÈð****************************
  */
	
#include "chassis_task.h"
#include "cmsis_os.h"
#include "can.h"
#include "detect_task.h"
#include "Debug_task.h"
#include "tim.h"
#include "key.h"
#include "remote_control.h"

CHASSIS_DEV_T chassisDev;

int key_flag = 0;

void calcChassisData(CHASSIS_DEV_T * dev)
{
  if(dev->carType == OEN_TURN_OEN_DRIVE)
  {
    dev->driveMotor[0].info.setInfo.val = dev->thro;
    dev->driveMotor[0].info.setInfo.flag = dev->gear;

    dev->turnMotor[0].info.setInfo.val = dev->angle;
    dev->turnMotor[0].info.setInfo.flag = dev->turnFlag;

    dev->brakeMotor[0].info.setInfo.val = dev->brake;
  }
  else if(dev->carType == OEN_TURN_TWO_DRIVE)
  {
    dev->driveMotor[0].info.setInfo.val = dev->thro;
    dev->driveMotor[1].info.setInfo.val = dev->thro;
    dev->driveMotor[0].info.setInfo.flag = dev->gear;
    dev->driveMotor[1].info.setInfo.flag = dev->gear;

    dev->turnMotor[0].info.setInfo.val = dev->angle;
    dev->turnMotor[0].info.setInfo.flag = dev->turnFlag;
    dev->brakeMotor[0].info.setInfo.val = dev->brake;    
  }
  else if(dev->carType == TWO_TURN_OEN_DRIVE)
  {
    dev->driveMotor[0].info.setInfo.val = dev->thro;
    dev->driveMotor[0].info.setInfo.flag = dev->gear;

    dev->turnMotor[0].info.setInfo.val = dev->angle;
    dev->turnMotor[1].info.setInfo.val = -dev->angle;
    dev->turnMotor[0].info.setInfo.flag = dev->turnFlag;
    dev->turnMotor[1].info.setInfo.flag = dev->turnFlag;

    dev->brakeMotor[0].info.setInfo.val = dev->brake;      
  }
  else if(dev->carType == TWO_TURN_TOW_DRIVE)
  {
    dev->driveMotor[0].info.setInfo.val = dev->thro;
    dev->driveMotor[1].info.setInfo.val = dev->thro;
    dev->driveMotor[0].info.setInfo.flag = dev->gear;
    dev->driveMotor[1].info.setInfo.flag = dev->gear;    

    dev->turnMotor[0].info.setInfo.val = dev->angle;
    dev->turnMotor[1].info.setInfo.val = -dev->angle;
    dev->turnMotor[0].info.setInfo.flag = dev->turnFlag;
    dev->turnMotor[1].info.setInfo.flag = dev->turnFlag;

    dev->brakeMotor[0].info.setInfo.val = dev->brake;      
  }  
  else if(dev->carType == ARTICULATED_TURN)
  {
    dev->driveMotor[0].info.setInfo.val = dev->thro;
    dev->driveMotor[0].info.setInfo.flag = dev->gear;

    dev->turnMotor[0].info.setInfo.val = dev->angle;
    dev->turnMotor[0].info.setInfo.flag = dev->turnFlag;   

    dev->brakeMotor[0].info.setInfo.val = dev->brake;    
  }    
  else if(dev->carType == OEN_TURN_THREE_DRIVE)
  {
    dev->driveMotor[0].info.setInfo.val = dev->thro;
    dev->driveMotor[1].info.setInfo.val = dev->thro;
    dev->driveMotor[2].info.setInfo.val = dev->thro;   
    dev->driveMotor[0].info.setInfo.flag = dev->gear;
    dev->driveMotor[1].info.setInfo.flag = dev->gear;    
    dev->driveMotor[2].info.setInfo.flag = dev->gear; 

    dev->turnMotor[0].info.setInfo.val = dev->angle;
    dev->turnMotor[0].info.setInfo.flag = dev->turnFlag;   
    
    dev->brakeMotor[0].info.setInfo.val = dev->brake; 
  }
  else if(dev->carType == FOUR_DRIVE)   //´ýµ÷ÊÔ
  {
    dev->driveMotor[0].info.setInfo.val = dev->thro + dev->angle;
    dev->driveMotor[1].info.setInfo.val = -dev->thro + dev->angle;
    dev->driveMotor[2].info.setInfo.val = dev->thro + dev->angle; 
    dev->driveMotor[3].info.setInfo.val = -dev->thro + dev->angle;   
  }  
}

void setMotor(CHASSIS_DEV_T * dev)
{
  for (size_t i = 0; i < 4; i++)
  {
    if(dev->driveMotor[i].set != NULL)
      dev->driveMotor[i].set(&dev->driveMotor[i].info);
  }
  for (size_t i = 0; i < 4; i++)
  {
    if(dev->turnMotor[i].set != NULL)
      dev->turnMotor[i].set(&dev->turnMotor[i].info);   
  }  
  for (size_t i = 0; i < 1; i++)
  {
    if(dev->brakeMotor[i].set != NULL)
      dev->brakeMotor[i].set(&dev->brakeMotor[i].info);   
  }    
}


void setMotorByOpt(VCU_OPT_T * opt)
{
  MOTOR_T* motor = NULL, *tmotor = NULL;
  for (size_t i = 0; i < 9; i++)
  {
    if(i < 4)
      motor = &chassisDev.driveMotor[i];
    else if (i < 8)
    {
      motor = &chassisDev.turnMotor[i - 4];
    }
    else
    {
      motor = &chassisDev.brakeMotor[i - 8];
    }
    if(opt->motorOpt[i].enableStatus == 1)
    {
      motor->info.enable = 1;
      motor->info.opt.canCh = opt->motorOpt[i].ch;
      motor->info.opt.canId = opt->motorOpt[i].attr;
      motor->info.opt.max = opt->motorOpt[i].max;
      motor->info.opt.min = opt->motorOpt[i].min;

      motor->info.opt.pwmCh = opt->motorOpt[i].ch;

      tmotor = findMotorByType(opt->motorOpt[i].type);
      if(tmotor == NULL)
        motor->set = NULL;
      else
      {
        motor->set = tmotor->set;
        motor->registerGet = motor->registerGet;
        if(motor->registerGet != NULL)
          motor->registerGet(motor->info.opt.canCh, motor->info.opt.canId);
      }
    }
    else
    {
      memset(motor, 0, sizeof(MOTOR_T));
    }
  }
}

MOTOR_T * getMotorByCanId(CHASSIS_DEV_T *chasiss, uint32_t id)
{
    int i;
    for(i = 0; i < DRIVE_MAX_NUM; i++)
    {
        if(chasiss->driveMotor[i].info.opt.canId == id)
        {
            return &chasiss->driveMotor[i];
        }
    }

    for(i = 0; i < TURN_MAX_NUM; i++)
    {
        if(chasiss->turnMotor[i].info.opt.canId == id)
        {
            return &chasiss->turnMotor[i];
        }
    }

    for(i = 0; i < BREAK_MAX_NUM; i++)
    {
        if(chasiss->brakeMotor[i].info.opt.canId == id)
        {
            return &chasiss->brakeMotor[i];
        }
    }
    return NULL;
}


void chassis_task(void const * argument)
{
  /* USER CODE BEGIN chassis_task */
  /* Infinite loop */		

	for(;;)
	{		
    rcHandle();
    calcChassisData(&chassisDev);
    setMotor(&chassisDev);
						
		osDelay(5);
   }
  /* USER CODE END chassis_task */
}



