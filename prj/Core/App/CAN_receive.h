/**
  ****************************(C) COPYRIGHT 2019 DJI****************************
  * @file       can_receive.c/h
  * @brief      there is CAN interrupt function  to receive motor data,
  *             and CAN send function to send motor current to control motor.
  *             这里是CAN中断接收函数，接收电机数据,CAN发送函数发送电机电流控制电机.
  * @note       
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     Dec-26-2018     RM              1. done
  *  V1.1.0     Nov-11-2019     RM              1. support hal lib
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ****************************(C) COPYRIGHT 2019 DJI****************************
  */

#ifndef CAN_RECEIVE_H
#define CAN_RECEIVE_H

#include "main.h"

#define CHASSIS_CAN hcan1
#define GIMBAL_CAN hcan2

#define BYTE0(dwTemp)   (*(char *)(&dwTemp))
#define BYTE1(dwTemp)   (*((char *)(&dwTemp)+1))
#define BYTE2(dwTemp)   (*((char *)(&dwTemp)+2))
#define BYTE3(dwTemp)   (*((char *)(&dwTemp)+3))	

/* CAN send and receive ID */
typedef enum
{
    AJN_Motor_1 = 0x1B0,
	  AJN_Motor_2 = 0x1B1,
		AJN_Motor_3 = 0x1B2,

    GL_Steer_1 = 0x18F,
	  GL_Steer_2 = 0x19F,

    GL_2_Steer_1 = 0x222,

    GL_Brake = 0x221, //天元
	
		Call_Back = 0x202,
	
	  AJN_TxID_Motor_1 = 0x1A0,
		AJN_TxID_Motor_2 = 0x1A1,
	 	AJN_TxID_Motor_3 = 0x1A2,

		GL_TxID_Streer_1 = 0x314,
		GL_TxID_Streer_2 = 0x324,

		HG_TxID_Motor_1 = 0x0CF89A27,
		HG_TxID_Motor_2 = 0x0CF88627,
	
		HG_Motor_ID_1 = 0x10F8109A,
		
		Teemo_BRAKE_ID = 0x154,
		Teemo_BRAKE_FID1 = 0x142,
		Teemo_BRAKE_FID2 = 0x143,
		
		



} can_msg_id_e;



typedef  struct
{
	 struct
	{
		int16_t ch[4];
		int16_t s[4];
		int16_t var[2];
		uint8_t err;
	} rc;

} RCU_ctrl_t;

//rm motor data
typedef struct
{
    int16_t speed_rpm;
    int16_t current;
    uint8_t temperate;
    int16_t last_current;
		uint16_t err;     // 错误标志位
		uint8_t state;   	//状态
	  int16_t angle;
		uint8_t braking_force;
		uint8_t gear; 

} motor_measure_t;

typedef enum
{
    AJN_Motor_flag_1 = 0,  // 安捷能驱动器 1
	  AJN_Motor_flag_2,      // 安捷能驱动器 2
    AJN_Motor_flag_3,			 // 安捷能驱动器 3
	  GL_Steer_flag_1,       // 公路转向1
    GL_Steer_flag_2,       // 公路转向2
		GL_Brake_flag,         // 公路制动
		HG_Motor_flag_1,			 // 海格驱动器 1
		HG_Motor_flag_2,       // 海格驱动器 2
		HG_Motor_flag_3,       // 海格驱动器 3
		Teemo_Brake_flag,
	
	  NAME_LIST_LENGHT,
	
} Name_chaiss;


 typedef struct
{
	int16_t speed;
	int16_t frontAngle;
  int16_t rearAngle;
	uint8_t barke;
	uint8_t gear;
	uint8_t ctrlFlag;
  uint8_t stopFlag;
	uint8_t ledSwitch;
	uint8_t eleBrake;
	uint8_t frontKey;
  uint8_t rearKey;
} ADCU_ctrl_t;
 

typedef __packed struct
{
	uint8_t SOC;
	uint8_t err;
	uint16_t vol;
	uint32_t mAh;
	
} Battery_ctrl_t;


/**
  * @brief          Return to the data pointer of Angenen drive motor 1
  * @param[in]      none
  * @retval         motor data point
  */
/**
  * @brief          返回安捷能驱动电机1 数据指针
  * @param[in]      none
  * @retval         电机数据指针
  */
extern const motor_measure_t *get_drive_motor_1_measure_point(void);

/**
  * @brief          Return to the data pointer of Angenen drive motor 2
  * @param[in]      none
  * @retval         motor data point
  */
/**
  * @brief          返回安捷能驱动电机2 数据指针
  * @param[in]      none
  * @retval         电机数据指针
  */
extern const motor_measure_t *get_drive_motor_2_measure_point(void);

/**
  * @brief          Return to China highway steering motor 1 data pointer
  * @param[in]      none
  * @retval         motor data point
  */
/**
  * @brief          返回中国公路转向电机1数据指针
  * @param[in]      none
  * @retval         电机数据指针
  */
extern const motor_measure_t *get_steering_motor_1_measure_point(void);

/**
  * @brief          Return to China highway steering motor 2 data pointer
  * @param[in]      none
  * @retval         motor data point
  */
/**
  * @brief          返回中国公路转向电机2数据指针
  * @param[in]      none
  * @retval         电机数据指针
  */
extern const motor_measure_t *get_steering_motor_2_measure_point(void);

/**
  * @brief          Returns the data pointer of the Chinese highway brake motor
  * @param[in]      none
  * @retval         motor data point
  */
/**
  * @brief          返回中国公路制动电机数据指针
  * @param[in]      none
  * @retval         电机数据指针
  */
extern const motor_measure_t *get_brake_motor_measure_point(void);

const motor_measure_t *get_HG_drive_motor_1_measure_point(void);
const motor_measure_t *get_Teemo_brake_motor_measure_point(void);


extern const RCU_ctrl_t *get_remote_control_unit_point(void);

extern void send_chassis_turnLoR_GL(uint16_t CAN_ID,uint8_t flag,int16_t jd)
;
extern void send_chassis_ZD(uint8_t zd);

extern void send_chassis_QD_AJN(uint16_t CAN_ID,uint8_t flag,uint8_t swich_flag,uint16_t ZhuangSu);

extern void send_chassis_QD_HG(uint32_t CAN_ID,uint8_t flag,uint8_t swich_flag,uint16_t ZhuangSu);

extern void send_chassis_fb_0(void);

extern void send_chassis_fb_1(void);

extern void send_chassis_fb_2(void);

extern void send_UUID(void);

extern void send_chassis_ZD_Teemo(uint8_t zd,uint8_t ai);

extern void send_JDQ_PZ(uint8_t pz,uint8_t cs);
extern void send_JDQ_SC(uint8_t num);
extern const ADCU_ctrl_t *get_adcu_control_point(void);
extern void send_chassis_QD_LX(uint32_t CAN_ID,uint8_t flag,uint16_t ZhuangSu);
extern void set_single_switch_status(uint8_t index, uint8_t status);
extern void send_Switch_16(void);
extern uint32_t get_switch_status(void);
extern void set_all_switch_status(uint8_t status);
#endif
