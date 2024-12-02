#ifndef _HG_MOTOR_H_
#define _HG_MOTOR_H_
#include "motor.h"


extern void HG_motorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg);
extern void HG_motorSet(MOTOR_INFO_T * info);
extern void HG_addRecvCallBack(uint8_t index, uint32_t canId);
#endif
