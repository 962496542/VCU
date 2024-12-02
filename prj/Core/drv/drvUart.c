
#include "drvUart.h"
#include "can_opt.h"
#include "remote_control.h"

USART_DEV_T usartDev[UART_MAX_NUM]={
	{.callBack = NULL},
	{.callBack = NULL},
	{.callBack = NULL},
};

#define  DEV_UART1   (0)
#define  DEV_UART2   (1)
#define  DEV_UART3   (2)


USART_TypeDef  * uartList[] = {
	USART1,
	USART2,
	USART3
};

pUartDmaCallBack uartCallBackList[] ={
	sBusCallBack,
	iBusCallBack
};

extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern DMA_HandleTypeDef hdma_usart2_rx;
extern DMA_HandleTypeDef hdma_usart2_tx;
extern DMA_HandleTypeDef hdma_usart3_rx;
extern DMA_HandleTypeDef hdma_usart3_tx;

void uartInitByOpt(VCU_OPT_T * opt)
{
	int i = 0;
	for(i=0; i < UART_MAX_NUM; i++)
	{
		if(i == DEV_UART1)
		{
			usartDev[i].hdma_uart_rx = &hdma_usart1_rx;
			usartDev[i].hdma_uart_tx = &hdma_usart1_tx;
		}
		else if(i == DEV_UART2)
		{
			usartDev[i].hdma_uart_rx = &hdma_usart2_rx;
			usartDev[i].hdma_uart_tx = &hdma_usart2_tx;				
		}
		else if(i == DEV_UART3)
		{
			usartDev[i].hdma_uart_rx = &hdma_usart3_rx;
			usartDev[i].hdma_uart_tx = &hdma_usart3_tx;				
		}	

		usartDev[i].callBack = NULL; 

		if(opt->uartOpt[i].enableStatus == 1)
		{
			usartDev[i].huart.Instance = uartList[i];
			usartDev[i].app  = opt->uartOpt[i].appbit;

			if(usartDev[i].app < sizeof(uartCallBackList)/sizeof(uartCallBackList[0]))
			{
				usartDev[i].callBack = uartCallBackList[usartDev[i].app];  //配置callBack
			}

			usartDev[i].huart.Init.BaudRate = opt->uartOpt[i].baudRate;
			if( opt->uartOpt[i].stopbit == 1)
				usartDev[i].huart.Init.StopBits = UART_STOPBITS_1;
			else if( opt->uartOpt[i].stopbit == 2)
				usartDev[i].huart.Init.StopBits = UART_STOPBITS_2; 

			if(opt->uartOpt[i].databit == 8)
				usartDev[i].huart.Init.WordLength = UART_WORDLENGTH_8B;
			else if(opt->uartOpt[i].databit == 9)
				usartDev[i].huart.Init.WordLength = UART_WORDLENGTH_9B;

			if(opt->uartOpt[i].paritybit == 0)
				usartDev[i].huart.Init.Parity = UART_PARITY_NONE;
			else if(opt->uartOpt[i].paritybit == 1)
				usartDev[i].huart.Init.Parity = UART_PARITY_ODD;
			else if(opt->uartOpt[i].paritybit == 2)
				usartDev[i].huart.Init.Parity = UART_PARITY_EVEN;    

			usartDev[i].huart.Init.Mode = UART_MODE_TX_RX;
			usartDev[i].huart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
			usartDev[i].huart.Init.OverSampling = UART_OVERSAMPLING_16;
			if (HAL_UART_Init(&usartDev[i].huart) != HAL_OK)
			{
				Error_Handler();
			}
		
			
			SET_BIT(usartDev[i].huart.Instance->CR3, USART_CR3_DMAR);
			
			__HAL_UART_ENABLE_IT(&usartDev[i].huart, UART_IT_IDLE);
			__HAL_DMA_DISABLE(usartDev[i].hdma_uart_rx);
			
		

			usartDev[i].hdma_uart_rx->Instance->CPAR = (uint32_t) & (USART1->DR);
			
			usartDev[i].hdma_uart_rx->Instance->CMAR = (uint32_t)(usartDev[i].usart_dam_rxBuf);
			
			usartDev[i].hdma_uart_rx->Instance->CNDTR = UART_DMA_BUF_LEN;

			
			__HAL_DMA_ENABLE(usartDev[i].hdma_uart_rx);			
		}

	}
}

void usart_irqhCallBack(int index)
{
 	/* USER CODE BEGIN USART3_IRQn 0 */
	if(usartDev[index].huart.Instance->SR & UART_FLAG_RXNE)//接收到数据
	{
		__HAL_UART_CLEAR_PEFLAG(&usartDev[index].huart);				
	}
   else if(usartDev[index].huart.Instance->SR & UART_FLAG_IDLE)
   {
       static uint16_t this_time_rx_len = 0;

       __HAL_UART_CLEAR_PEFLAG(&usartDev[index].huart);

       //disable DMA
       //失效DMA
		__HAL_DMA_DISABLE(usartDev[index].hdma_uart_rx);
		//get receive data length, length = set_data_length - remain_length
       //获取接收数据长度,长度 = 设定长度 - 剩余长度

		this_time_rx_len = UART_DMA_BUF_LEN - usartDev[index].hdma_uart_rx->Instance->CNDTR;

		if(usartDev[index].callBack != NULL)
			usartDev[index].callBack(usartDev[index].usart_dam_rxBuf, this_time_rx_len);   

		//reset set_data_lenght
       //重新设定数据长度
		usartDev[index].hdma_uart_rx->Instance->CNDTR = UART_DMA_BUF_LEN;
		__HAL_DMA_ENABLE(usartDev[index].hdma_uart_rx);
	}

	HAL_UART_IRQHandler(&usartDev[index].huart);
}


void USART1_IRQHandler(void)
{
	usart_irqhCallBack(DEV_UART1);
}

void USART2_IRQHandler(void)
{
	usart_irqhCallBack(DEV_UART2);
}

void USART3_IRQHandler(void)
{
	usart_irqhCallBack(DEV_UART3);
}
