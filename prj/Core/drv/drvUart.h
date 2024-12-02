#ifndef __DRV_USART_H__
#define __DRV_USART_H__


/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include "can_opt.h"

typedef  void (*pUartDmaCallBack)(uint8_t *data, uint32_t len);

#define  UART_DMA_BUF_LEN     (256)

typedef struct 
{
    UART_HandleTypeDef huart;
    DMA_HandleTypeDef * hdma_uart_rx;
    DMA_HandleTypeDef * hdma_uart_tx;
    uint8_t  usart_dam_rxBuf[UART_DMA_BUF_LEN];
    uint8_t  usart_dam_txBuf[UART_DMA_BUF_LEN];

    uint8_t  app;
    pUartDmaCallBack callBack;

}USART_DEV_T;

extern void uartInitByOpt(VCU_OPT_T * opt);
#endif
