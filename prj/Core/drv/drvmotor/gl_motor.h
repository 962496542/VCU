#ifndef _GL_MOTOR_H_
#define _GL_MOTOR_H_
#include "motor.h"

extern void GL_turnMotorSet(MOTOR_INFO_T * info);
extern void GL_brakeMotorSet(MOTOR_INFO_T * info);
extern void GL_turnMotorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg);
extern void GL_brakeMotorGet(uint8_t canIndex, uint32_t canId, uint8_t * msg);
extern void GLturn_addRecvCallBack(uint8_t index, uint32_t canId);
extern void GLbrake_addRecvCallBack(uint8_t index, uint32_t canId);
#endif
