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


#ifndef DEBUG_TASK_H
#define DEBUG_TASK_H
#include "main.h"

#define DT_RX_BUF_NUM 512u
typedef struct{
	
	uint8_t stop; 	
	uint8_t car_id; 	
	uint8_t conIdPASS; 	
	uint8_t car_gather_ids; 	
	uint8_t ssg_flag;
	uint8_t power_switch;

}DT_FLAG_t;

typedef	struct CHS	
{
	int16_t ch[16];
	struct
	{
		uint8_t ch17 :1;		
		uint8_t ch18 :1;				
		uint8_t framlost :1;		
		uint8_t failsafe	:1;		
		uint8_t :4;
	}flage;
}CHS;


#endif  //Debug_task

