#ifndef _TEEMO_MOTOR_H_
#define _TEEMO_MOTOR_H_
#include "motor.h"

extern void TEEMO_motorSet(MOTOR_INFO_T * info);
extern void TEEMO_motorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg);
extern void TEEMO_addRecvCallBack(uint8_t index, uint32_t canId);

#endif
