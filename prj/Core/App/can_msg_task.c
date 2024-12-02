
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "can_msg_task.h"
#include "can_opt.h"

osMessageQId CANQueue;



typedef struct 
{
    CAN_RECV_NODE head;
    int size;
}CAN_RECV_LIST;

CAN_RECV_LIST canList[2] = {0};

extern CAN_HandleTypeDef hcan1;
extern CAN_HandleTypeDef hcan2;

CAN_HandleTypeDef * canDev[2]={&hcan1,&hcan2};

int addCanRecvCallback(uint8_t index, uint32_t id, RecvCallBack fun)
{
    CAN_RECV_NODE * node;
    node = canList[index].head.next;
    while (node != NULL)
    {
        if(node->id == id)
        {
            return 1;
        }
        node = node->next;
    }
    node = (CAN_RECV_NODE *)malloc(sizeof(CAN_RECV_NODE));
    if(node == NULL)
        return -1;
    node->id = id;
    node->callBack = fun;
    CAN_RECV_NODE * next = canList[index].head.next;
    canList[index].head.next = node;
    canList[index].size ++;
    node->next = next;
    return 0;
}

int can_msg_send_std(uint8_t index, uint32_t id, uint8_t *data)
{
    uint8_t i=0,cnt = 0;
    uint8_t message[8];
    uint32_t TxMailbox;
    CAN_TxHeaderTypeDef CAN_TxHeader;

    // 设置发送参数
    CAN_TxHeader.StdId = id;                 // 标准标识符(12bit)
    CAN_TxHeader.ExtId = 0x12;                 // 扩展标识符(29bit)
    CAN_TxHeader.IDE = CAN_ID_STD;             // 使用标准帧
    CAN_TxHeader.RTR = CAN_RTR_DATA;           // 数据帧
    CAN_TxHeader.DLC = 8;                    // 发送长度      
    CAN_TxHeader.TransmitGlobalTime = DISABLE;

    for(i = 0; i < 8; i++)
    {
        message[i] = data[i];
    }  

    //等待fifo空余
    while(HAL_CAN_GetTxMailboxesFreeLevel(canDev[index]) == 0) 
    {
        cnt++;
        if(cnt > 20)
            return -1;
        osDelay(1);
    }

    // 发送CAN消息
    HAL_CAN_AddTxMessage(canDev[index], &CAN_TxHeader, message, &TxMailbox);

    return 0;
}

int can_msg_send_ext(uint8_t index, uint32_t id, uint8_t *data)
{
    uint8_t i=0,cnt = 0;
    uint8_t message[8];
    uint32_t TxMailbox;
    CAN_TxHeaderTypeDef CAN_TxHeader;

    // 设置发送参数
    CAN_TxHeader.StdId = id;                 // 标准标识符(12bit)
    CAN_TxHeader.ExtId = id;                 // 扩展标识符(29bit)
    CAN_TxHeader.IDE = CAN_ID_EXT;             // 使用扩展帧
    CAN_TxHeader.RTR = CAN_RTR_DATA;           // 数据帧
    CAN_TxHeader.DLC = 8;                    // 发送长度      
    CAN_TxHeader.TransmitGlobalTime = DISABLE;

    for(i = 0; i < 8; i++)
    {
        message[i] = data[i];
    }  

    //等待fifo空余
    while(HAL_CAN_GetTxMailboxesFreeLevel(canDev[index]) == 0) 
    {
        cnt++;
        if(cnt > 20)
            return -1;
        osDelay(1);
    }

    // 发送CAN消息
    HAL_CAN_AddTxMessage(canDev[index], &CAN_TxHeader, message, &TxMailbox);

    return 0;
}


void can_msg_task(void const * argument)
{
    CAN_MSG_T msg;
    CAN_RECV_NODE * node;
    CANQueue = xQueueCreate(10, sizeof(CAN_MSG_T));
    for(;;)
    {
		while(xQueueReceive(CANQueue, &msg, 10) == pdTRUE)
		{
            node = canList[msg.canIndex].head.next;
            while (node != NULL)
            {
                if(node->id == msg.id)
                {
                    node->callBack(msg.canIndex, msg.id, msg.data);
                    break;
                }
                node = node->next;
            }
            
        }        
        osDelay(10);
    }
}


void can_msg_init()
{
    can_opt_msg_init();
}

