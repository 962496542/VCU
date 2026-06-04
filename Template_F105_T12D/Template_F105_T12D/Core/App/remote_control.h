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


//#define _IBUS 1							//如果需要使用富斯遥控器IBUS协议，需要把这个注释打开


typedef enum
{
	RC_FS_SBUS = 0,			//富斯遥控器
	RC_H16_SBUS,				//H16遥控器
	RC_MK32_SBUS,				//MK32遥控器
	RC_OWK_SBUS,				//奥维克遥控器
	RC_G30_SBUS,				//G30遥控器
	RC_T12D_SBUS,				//T12D遥控器
}RC_model_e;			//遥控器型号

/****自定义遥控器的值对应下方枚举类型的值rc_model（0--RC_FS_SBUS；1--RC_H16_SBUS；2--RC_MK32_SBUS；3--RC_OWK_SBUS；4--RC_G30_SBUS）****/
#define rc_model_user RC_T12D_SBUS				//需要添加新遥控器在下方枚举中添加，并在这里修改对应的值


#define SBUS_RX_BUF_NUM 36u
#define RS485_LENGTH 5u

#ifdef _IBUS
	#define RC_FRAME_LENGTH 32u
#else  
	#define RC_FRAME_LENGTH 25u
#endif

/* ----------------------- RC Switch Definition_SBus----------------------------- */
#define RC_CH_VALUE_MIN         ((uint16_t)364)
#define RC_CH_VALUE_OFFSET      ((uint16_t)1024)
#define RC_CH_VALUE_MAX         ((uint16_t)1684)


/* -----------------------T12D遥控器SBUS原始值映射----------------------------- */
#define T12D_RC_CH_VALUE_MIN         ((uint16_t)326)
#define T12D_RC_CH_VALUE_OFFSET      ((uint16_t)992)
#define T12D_RC_CH_VALUE_MAX         ((uint16_t)1659)


/* ----------------------- RC Switch Definition----------------------------- */
#define RC_SW_UP                ((uint16_t)1)
#define RC_SW_MID               ((uint16_t)3)
#define RC_SW_DOWN              ((uint16_t)2)
#define switch_is_down(s)       (s == RC_SW_DOWN)
#define switch_is_mid(s)        (s == RC_SW_MID)
#define switch_is_up(s)         (s == RC_SW_UP)



/* ----------------------- Data Struct ------------------------------------- */

typedef __packed struct
{
		RC_model_e rc_model;		// 遥控器型号结构体

        __packed struct
        {
                int16_t ch[8];
                int16_t s[6];
								int16_t var[4];
        } rc;
        __packed struct
        {
                int16_t x;
                int16_t y;
                int16_t z;
                uint8_t press_l;
                uint8_t press_r;
        } mouse;
        __packed struct
        {
                uint16_t v;
        } key;
				__packed struct
        {
                int16_t rpm;
					      int16_t angle;
								uint8_t barke;
								uint8_t gear;
								uint8_t flag;
								uint8_t Switch;
								uint32_t	time;
        } ipc;
				

} RC_ctrl_t;

typedef __packed struct
{
        __packed struct
        {
                int16_t a[4];
                int16_t b[4];
								int16_t v[2];
        } rc;
        __packed struct
        {
                int16_t x;
                int16_t y;
                int16_t z;
                uint8_t press_l;
                uint8_t press_r;
        } mouse;

} RS485_t;


/* ----------------------- Internal Data ----------------------------------- */

void remote_control_init(void);
void RS485_Fun_init(void);
extern const RC_ctrl_t *get_remote_control_point(void);
void RS485_SendByte(char* SendData);

#endif

