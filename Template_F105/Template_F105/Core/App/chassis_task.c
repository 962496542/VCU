/**
  ****************************(C) COPYRIGHT 2016 DJI****************************
  * @file       chassis_task.c/h
  * @brief      底盘控制任务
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
	
#include "chassis_task.h"
#include "cmsis_os.h"
#include "can.h"
#include "Template.h"


//底盘运动数据
chassis_move_t chassis_move;

void check_IN_RC(void);
void CAN_Send_Tx_Fun(void);
void SW_Fun(const uint8_t SW_num);


const chassis_move_t *get_chassis_move_point(void)
{
    return &chassis_move;
}
/**
  * @brief          accroding to the channel value of remote control, calculate chassis vertical and horizontal speed set-point
  *                 
  * @param[out]     vx_set: vertical speed set-point
  * @param[out]     vy_set: horizontal speed set-point
  * @param[out]     chassis_move_rc_to_vector: "chassis_move" valiable point
	* @param[in]
  * @retval         none
  */
/**
  * @brief          根据遥控器通道值，计算纵向和横移速度
  *                 
  * @param[out]     vx_set: 纵向速度指针
  * @param[out]     vy_set: 横向速度指针
  * @param[out]     chassis_move_rc_to_vector: "chassis_move" 变量指针
	* @param[in]
  * @retval         none
  */
void chassis_task(void const * argument)
{
  for(;;)
  {
		
		CAN_Send_Tx_Fun();
		
		osDelay(10);
  }
  /* USER CODE END chassis_task */
}


void CAN_Send_Tx_Fun()
{
			for(int i=0; i<Streer_GL_num;i++)
		{
			send_chassis_turnLoR_GL(GL_TxID_Streer_1+i*16,chassis_move.motor_chassis[GL_Steer_flag_1+i].angel_flag,chassis_move.motor_chassis[GL_Steer_flag_1+i].angle_set);
			osDelay(5);	
		}
			
		for(int i=0; i<Drive_AJN_num;i++)
		{
			send_chassis_QD_AJN(AJN_TxID_Motor_1+i,chassis_move.motor_chassis[AJN_Motor_flag_1+i].speed_flag,chassis_move.motor_chassis[AJN_Motor_flag_1+i].speed_gear,chassis_move.motor_chassis[AJN_Motor_flag_1+i].speed_set);
			osDelay(5);	
		}
			
		for(int i=0; i<Drive_HG_num;i++)
		{
			switch(i)
			{
				case 0: send_chassis_QD_HG(HG_TxID_Motor_1,chassis_move.motor_chassis[HG_Motor_flag_1].speed_flag,chassis_move.motor_chassis[HG_Motor_flag_1].speed_gear,chassis_move.motor_chassis[HG_Motor_flag_1].speed_set);
								break;
				case 1: send_chassis_QD_HG(HG_TxID_Motor_2,chassis_move.motor_chassis[HG_Motor_flag_2].speed_flag,chassis_move.motor_chassis[HG_Motor_flag_2].speed_gear,chassis_move.motor_chassis[HG_Motor_flag_2].speed_set);
								break;			
			}
			osDelay(5);	
		}
	

		send_chassis_ZD(chassis_move.motor_chassis[GL_Brake_flag].brak_set);
		osDelay(5);
			
		send_chassis_fb_0();	
    osDelay(5);
		
		send_chassis_fb_1();	
    osDelay(5);
		
		send_chassis_fb_2();	
    osDelay(5);
			
		static uint8_t uuid = 0;
		if(uuid++ > 50)
		{
			send_UUID();
		  osDelay(5);
			uuid = 0;
		}

}

void SW_Fun(const uint8_t SW_num)
{
	if((SW_num & 0x01) == 0x01)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_1_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_1_Pin, GPIO_PIN_RESET);		
	}
	
	if((SW_num & 0x02) == 0x02)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_2_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_2_Pin, GPIO_PIN_RESET);		
	}
	if((SW_num & 0x04) == 0x04)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_3_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_3_Pin, GPIO_PIN_RESET);		
	}
	
	if((SW_num & 0x08) == 0x08)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_4_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_4_Pin, GPIO_PIN_RESET);		
	}
	if((SW_num & 0x10) == 0x10)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_5_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_5_Pin, GPIO_PIN_RESET);		
	}
	if((SW_num & 0x20) == 0x20)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_6_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_6_Pin, GPIO_PIN_RESET);		
	}

}
