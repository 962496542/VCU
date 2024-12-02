#ifndef  CAN_OPT_TASK_H
#define CAN_OPT_TASK_H
#include "main.h"
typedef void (*RecvCallBack)(uint8_t canIndex, uint32_t canId, uint8_t * data);

typedef struct can_recv_node
{
    uint32_t id;
    RecvCallBack callBack;
    struct can_recv_node * next;
}CAN_RECV_NODE;


#define CAN1_INDEX  (0)
#define CAN2_INDEX  (1)

extern int addCanRecvCallback(uint8_t index, uint32_t id, RecvCallBack fun);
extern int can_msg_send_std(uint8_t index, uint32_t id, uint8_t *data);
extern void can_opt_msg_init(void);
extern int can_msg_send_ext(uint8_t index, uint32_t id, uint8_t *data);
#endif
