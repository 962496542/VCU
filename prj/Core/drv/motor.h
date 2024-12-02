#ifndef  _MOTOR_H
#define _MOTOR_H

#include "main.h"
#include "can_opt.h"




typedef struct  
{
    int16_t speed;
    int16_t angle;
    int16_t brake;
    int8_t flag;
    uint8_t gear;
    uint16_t err;   
    uint8_t state;   
    uint32_t timestamp;   
}MOTOR_FEEDBACK_T;

typedef struct  
{
    // int16_t speed;
    // int16_t angle;
    // int16_t brake;
    int16_t val;
    int8_t flag;
    uint8_t gear;  
}MOTOR_SET_T;

typedef struct  
{
    uint8_t canCh;
    uint8_t pwmCh;
    uint32_t canId;
    int16_t max;
    int16_t min;
}MOTOR_OPT_T;

typedef struct  
{
    uint8_t enable;
    Motor_CH_T type;
    MOTOR_OPT_T opt;
    MOTOR_FEEDBACK_T fbInfo;
    MOTOR_SET_T setInfo;
}MOTOR_INFO_T;

typedef void (* setMotroFun)(MOTOR_INFO_T * );  
typedef void (* RegisterGetFun)(uint8_t index, uint32_t canId);  

typedef struct  motor_t
{
    MOTOR_INFO_T info;
    setMotroFun set;
    RecvCallBack getCanMotorFb;
    RegisterGetFun registerGet;
} MOTOR_T;

extern MOTOR_T * findMotorByType(Motor_CH_T type);
#endif
