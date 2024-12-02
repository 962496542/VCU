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

#ifndef REMOTE_CONTROL_H
#define REMOTE_CONTROL_H
#include "main.h"
#include "Template.h"
#include "can_opt.h"
#include "chassis_task.h"
#define SBUS_RX_BUF_NUM 36u
#define LD_RX_BUF_NUM 1024u


#define IBUS_FRAME_LENGTH 32u

#define SBUS_FRAME_LENGTH 25u


/* ----------------------- RC Switch Definition_SBus----------------------------- */
#define RC_CH_VALUE_MIN         ((uint16_t)232)
#define RC_CH_VALUE_OFFSET      ((uint16_t)1019)
#define RC_CH_VALUE_MAX         ((uint16_t)1804)



/* ----------------------- RC Switch Definition----------------------------- */
#define RC_SW_UP                ((uint16_t)1)
#define RC_SW_MID               ((uint16_t)3)
#define RC_SW_DOWN              ((uint16_t)2)
#define switch_is_down(s)       (s == RC_SW_DOWN)
#define switch_is_mid(s)        (s == RC_SW_MID)
#define switch_is_up(s)         (s == RC_SW_UP)




typedef  void (*RC_CH_CallBackFun)(int16_t inputData, CHASSIS_DEV_T *dev);
/* ----------------------- Data Struct ------------------------------------- */

typedef  struct
{
  
  struct
  {
    int16_t ch[4];
    int16_t s[4];
    int16_t var[2];
  } rc;
  struct
  {
    int16_t ch[4];
    int16_t s[4];
    int16_t var[2];
  } raw;  
  RC_CH_CallBackFun chCallBack[4];
  RC_CH_CallBackFun swCallBack[4];
  RC_CH_CallBackFun varCallBack[2];
  int16_t sw2;
  int16_t chMax[4];
  int16_t chOffest[4];
  int16_t chMin[4]; 
  int16_t swUp;
  int16_t swMid;
  int16_t swDown;
  int16_t varMax;
  int16_t varMin; 
  uint8_t err;               
} RC_ctrl_t;



// typedef __packed struct
// {
//        __packed struct
//        {
//                int16_t a[4];
//                int16_t b[4];
// 								int16_t v[2];
//        } rc;
//        __packed struct
//        {
//                int16_t x;
//                int16_t y;
//                int16_t z;
//                uint8_t press_l;
//                uint8_t press_r;
//        } mouse;

// } RS485_t;


/* ----------------------- Internal Data ----------------------------------- */


extern const RC_ctrl_t *get_remote_control_point(void);
extern void  sBusCallBack(uint8_t *data, uint32_t len);
extern void  iBusCallBack(uint8_t *data, uint32_t len);
extern void rcInitByOpt(VCU_OPT_T * opt);
extern void rcHandle(void);
#endif

