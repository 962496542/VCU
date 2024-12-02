#ifndef CHASSIS_TASK_H
#define CHASSIS_TASK_H

#include "main.h"
#include "CAN_receive.h"
#include "motor.h"

#define WHEELE_D 562
#define RATE 25   // 减速比
#define WHEELE_C 1765  // 1727.8759 轮子周长

#define  DRIVE_MAX_NUM     (4)
#define  TURN_MAX_NUM     (4)
#define  BREAK_MAX_NUM     (1)




typedef struct
{
	VCU_CAR_TYPE_T carType;
	uint32_t   thro;  //油门
	int32_t   angle;  //转角
	int32_t   brake;  //刹车
	uint8_t   gear;//前进后退标志
	uint8_t   turnFlag;//前进后退标志
	MOTOR_T   driveMotor[DRIVE_MAX_NUM];
	MOTOR_T   turnMotor[TURN_MAX_NUM];
	MOTOR_T   brakeMotor[TURN_MAX_NUM];
} CHASSIS_DEV_T;


typedef enum{
    FORWARD_STRING,
    TURN_LEFT_STRING,
    TURN_RIGHT_STRING,
    BREAK_STRING,
    BACK_STRING,
}Display_String_T;




extern MOTOR_T * getMotorByCanId(CHASSIS_DEV_T *chasiss, uint32_t id);
extern void setMotorByOpt(VCU_OPT_T * opt);
#endif  //chassis_task

