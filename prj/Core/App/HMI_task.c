/**
  ****************************(C) COPYRIGHT 2016 DJI****************************
  * @file       remote_control.c/h
  * @brief      遥控器处理，遥控器是通过类似SBUS的协议传输，利用DMA传输方式节约CPU
  *             资源，利用串口空闲中断来拉起处理函数，同时提供一些掉线重启DMA，串口
  *             的方式保证热插拔的稳定性。
  * @note       
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     Dec-26-2018     RM              1. done
  *  V1.0.0     Nov-11-2019     RM              1. support development board tpye c
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ****************************(C) COPYRIGHT 2022 康沃瑞****************************
  */


#include "HMI_task.h"
#include "cmsis_os.h"
#include "usart.h"
#include "string.h"
#include "manlink_avoid_errors.h"
#include "CAN_receive.h"
#include "Debug_task.h"
#include "remote_control.h"
#include "detect_task.h"
#include "chassis_task.h"


mavlink_message_t msg;
mavlink_status_t status;

// extern Battery_ctrl_t battery_data;
Battery_ctrl_t battery_data;

DT_FLAG_t dt_flag;

extern DMA_HandleTypeDef hdma_usart2_rx;

extern osMessageQId DRSQueueHandle;

static uint8_t at_rx_buf[U2_RX_BUF_NUM];
static MAVLink_BUFF_t PC_To_MAVLink[16];

extern int8_t power_flag_swith;

const RC_ctrl_t *chassis_RC;
static void ibus_to_rc(volatile const uint8_t *sbus_buf, RC_ctrl_t *rc_ctrl);
extern RC_ctrl_t rc_ctrl;
static void ibus_ocd(uint8_t *sbus_buf, uint16_t percentage);

static uint8_t RC_BUFF[32];

void HMI_task(void const * argument)
{
  /* USER CODE BEGIN HMI_task */
  /* Infinite loop */
	
	MAVLink_BUFF_t *PcTDtbuff;
	dt_flag.car_id = 0x02;  // 02  04 08 10 12
	static HAL_StatusTypeDef Tx2_flag = HAL_OK;

  for(;;)
  {
		
//		if(xQueueReceive(DRSQueueHandle,(void *)&PcTDtbuff,10) == pdTRUE)
//		{			
//						
//			if((PcTDtbuff->len == 36) && ((PcTDtbuff->data[0] == 0x20)&&(PcTDtbuff->data[1] == 0x40)))
//			{
//				dt_flag.stop = PcTDtbuff->data[33];
//				
//				dt_flag.conIdPASS = PcTDtbuff->data[34]; // & dt_flag.car_id;
//				
//				memcpy(RC_BUFF,PcTDtbuff->data,32);			
//				
//		  if((((int16_t)RC_BUFF[14] | (((int16_t)RC_BUFF[15] & 0x0F) << 8 )) & 0x0FFF) == 1000)
//			{
//				ibus_to_rc(RC_BUFF, &rc_ctrl);
//		    detect_hook(IBUS_TOE);

//				rc_ctrl.sw2 = 1;
//			}
//			else
//			{
//				rc_ctrl.sw2 = 0;
//				
//			}
//				
//				ibus_ocd(RC_BUFF,(battery_data.SOC+1000));

//  		}	
//			else 
//			{
//				Tx2_flag = HAL_UART_Transmit_DMA(&huart2,PcTDtbuff->data,PcTDtbuff->len);
////				while(Tx2_flag != HAL_OK)
////				{
////					osDelay(5);
////					Tx2_flag = HAL_UART_Transmit_DMA(&huart2,PcTDtbuff->data,PcTDtbuff->len);					
////				}
//			}
//			
//			
//			PcTDtbuff->id = 0;
//					
//		}		
//			osDelay(5);
//	
//			HAL_UART_Transmit_DMA(&huart3,RC_BUFF,32);
		
			osDelay(10);
		
		
  }
  /* USER CODE END HMI_task */
}

// ###############  USART 2 Rx


void AT_Init(uint8_t *rx_buf, uint16_t dma_buf_num)
{
   
    SET_BIT(huart2.Instance->CR3, USART_CR3_DMAR);
	
    __HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);
    __HAL_DMA_DISABLE(&hdma_usart2_rx);
	
   

    hdma_usart2_rx.Instance->CPAR = (uint32_t) & (USART2->DR);
    
    hdma_usart2_rx.Instance->CMAR = (uint32_t)(rx_buf);
    
    hdma_usart2_rx.Instance->CNDTR = dma_buf_num;

	
    __HAL_DMA_ENABLE(&hdma_usart2_rx);
}

void A_T_PC_init(void)
{
    AT_Init(at_rx_buf, U2_RX_BUF_NUM);
}


void A_T_PC_restart(uint16_t dma_buf_num)
{
    __HAL_UART_DISABLE(&huart2);
    __HAL_DMA_DISABLE(&hdma_usart2_rx);

    hdma_usart2_rx.Instance->CNDTR = dma_buf_num;

    __HAL_DMA_ENABLE(&hdma_usart2_rx);
    __HAL_UART_ENABLE(&huart2);

}



// void USART2_IRQHandler(void)
// {
//   /* USER CODE BEGIN USART2_IRQn 0 */
// 		if(huart2.Instance->SR & UART_FLAG_RXNE)//接收到数据
//     {
//         __HAL_UART_CLEAR_PEFLAG(&huart2);
//     }
//     else if(USART2->SR & UART_FLAG_IDLE)
//     {
//         static uint16_t this_time_rx_len = 0;
// 				static MAVLink_BUFF_t *pPC_To_MAVLink;
// 				static uint8_t usart2_num;
// //				portBASE_TYPE xHigherPriorityTaskWoken;
//         __HAL_UART_CLEAR_PEFLAG(&huart2);

//         //disable DMA
//         //失效DMA
// 		__HAL_DMA_DISABLE(&hdma_usart2_rx);
// 		//get receive data length, length = set_data_length - remain_length
//         //获取接收数据长度,长度 = 设定长度 - 剩余长度
// 		this_time_rx_len = U2_RX_BUF_NUM - hdma_usart2_rx.Instance->CNDTR;

// 		if(PC_To_MAVLink[usart2_num].id == 0)
// 		{
// 			PC_To_MAVLink[usart2_num].len = this_time_rx_len;
// 			memcpy(PC_To_MAVLink[usart2_num].data,at_rx_buf,PC_To_MAVLink[usart2_num].len);
// 			pPC_To_MAVLink = PC_To_MAVLink+usart2_num;
// 			pPC_To_MAVLink->id = 1;

// 			xQueueSendFromISR(DRSQueueHandle,(void *)&pPC_To_MAVLink,NULL);
// 			if(usart2_num++ > 14)
// 				usart2_num = 0;		

// 		  detect_hook(DT_RCBox_TOE);
			
// 		}	
		
			
// 		//reset set_data_lenght
//         //重新设定数据长度
// 		hdma_usart2_rx.Instance->CNDTR = U2_RX_BUF_NUM;
		
// 		//enable DMA
//         //使能DMA
// 		__HAL_DMA_ENABLE(&hdma_usart2_rx);

//     }

//   /* USER CODE END USART2_IRQn 0 */
//   HAL_UART_IRQHandler(&huart2);
//   /* USER CODE BEGIN USART2_IRQn 1 */

//   /* USER CODE END USART2_IRQn 1 */
// }

//###############################END

// ################################mavlink_r

void ibus_to_rc(volatile const uint8_t *sbus_buf, RC_ctrl_t *rc_ctrl)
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
		rc_ctrl->rc.ch[0]  = ((int16_t)sbus_buf[2]  | (((int16_t)sbus_buf[3] & 0x0F) << 8 )) & 0x0FFF;
    rc_ctrl->rc.ch[1]  = ((int16_t)sbus_buf[4]  | (((int16_t)sbus_buf[5] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->rc.ch[2]  = ((int16_t)sbus_buf[6]  | (((int16_t)sbus_buf[7] & 0x0F) << 8 )) & 0x0FFF;
    rc_ctrl->rc.ch[3]  = ((int16_t)sbus_buf[8]  | (((int16_t)sbus_buf[9] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->rc.s[0]   = ((int16_t)sbus_buf[10] | (((int16_t)sbus_buf[11] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->rc.s[1]   = ((int16_t)sbus_buf[12] | (((int16_t)sbus_buf[13] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->rc.s[2]   = ((int16_t)sbus_buf[14] | (((int16_t)sbus_buf[15] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->rc.s[3]   = ((int16_t)sbus_buf[16] | (((int16_t)sbus_buf[17] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->rc.var[0] = ((int16_t)sbus_buf[18] | (((int16_t)sbus_buf[19] & 0x0F) << 8 )) & 0x0FFF;
		rc_ctrl->rc.var[1] = ((int16_t)sbus_buf[20] | (((int16_t)sbus_buf[21] & 0x0F) << 8 )) & 0x0FFF;
		
		
		if(rc_ctrl->rc.s[0] == 1000)
			rc_ctrl->rc.s[0] = RC_SW_UP;
		else if(rc_ctrl->rc.s[0] == 2000)
			rc_ctrl->rc.s[0] = RC_SW_DOWN;
		
		if(rc_ctrl->rc.s[1] == 1000)
			rc_ctrl->rc.s[1] = RC_SW_UP;
		else if(rc_ctrl->rc.s[1] == 2000)
			rc_ctrl->rc.s[1] = RC_SW_DOWN;
		else if(rc_ctrl->rc.s[1] == 1500)
			rc_ctrl->rc.s[1] = RC_SW_MID;
		
		if(rc_ctrl->rc.s[2] == 1000)
			rc_ctrl->rc.s[2] = RC_SW_UP;
		else if(rc_ctrl->rc.s[2] == 2000)
			rc_ctrl->rc.s[2] = RC_SW_DOWN;
		else if(rc_ctrl->rc.s[2] == 1500)
			rc_ctrl->rc.s[2] = RC_SW_MID;

		if(rc_ctrl->rc.s[3] == 1000)
			rc_ctrl->rc.s[3] = RC_SW_UP;
		else if(rc_ctrl->rc.s[3] == 2000)
			rc_ctrl->rc.s[3] = RC_SW_DOWN;
		
		 
		rc_ctrl->rc.ch[0] = (int16_t)(((float)rc_ctrl->rc.ch[0]-1500) / 500.0f * 1000); 
		rc_ctrl->rc.ch[1] = (int16_t)(((float)rc_ctrl->rc.ch[1]-1500) / 500.0f * 1000); 
		rc_ctrl->rc.ch[2] = (int16_t)(((float)rc_ctrl->rc.ch[2]-1500) / 500.0f * 1000); 
		rc_ctrl->rc.ch[3] = (int16_t)(((float)rc_ctrl->rc.ch[3]-1500) / 500.0f * 1000); 
		
		if((rc_ctrl->rc.ch[0]<10)&&(rc_ctrl->rc.ch[0]>-10))
			rc_ctrl->rc.ch[0] = 0;
		if((rc_ctrl->rc.ch[2]<10)&&(rc_ctrl->rc.ch[2]>-10))
			rc_ctrl->rc.ch[2] = 0;
	
		rc_ctrl->rc.var[0] -= 1000;
		rc_ctrl->rc.var[1] -= 1000;
	}

		
}

static void ibus_ocd(uint8_t *sbus_buf, uint16_t percentage)
{
		
	uint16_t sum = 0;
	
	//percentage = ((int16_t)sbus_buf[24] | (((int16_t)sbus_buf[25] & 0x0F) << 8 )) & 0x0FFF;  // rc12
	
	sbus_buf[24] = (uint8_t)(percentage & 0xFF);
	sbus_buf[25] = (uint8_t)(percentage >> 8);


	
	for(int i=0; i<30; i++)
		sum += sbus_buf[i];
	sum ^= 0xFFFF;
  sbus_buf[30] = (uint8_t)sum;
	sbus_buf[31] = (uint8_t)(sum>>8);

		
}
