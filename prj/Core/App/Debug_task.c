/**
  ****************************(C) COPYRIGHT 2016 DJI****************************
  * @file       Debug_task.c/h
  * @brief      调试任务，主要通过uart2发送运行数据给上位机
	*
  * @note       
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     Aug-24-2022     康沃瑞           1. done
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ****************************(C) COPYRIGHT 2022 康沃瑞****************************
  */
#include "Debug_task.h"
#include "cmsis_os.h"
#include "remote_control.h"
#include "Template.h"
#include "CAN_receive.h"
#include "chassis_task.h"
#include "usart.h"
#include "string.h"
#include "detect_task.h"
#include "HMI_task.h"



void Debug_task(void const * argument)
{
  /* USER CODE BEGIN Debug_task */
  /* Infinite loop */

//  osDelay(2000);
//	dtr_restart(DT_RX_BUF_NUM);
  for(;;)
  {

   osDelay(5);
	 vTaskDelete(NULL);
  }
  /* USER CODE END Debug_task */
}





