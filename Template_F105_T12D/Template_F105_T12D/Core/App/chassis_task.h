#ifndef CHASSIS_TASK_H
#define CHASSIS_TASK_H

#include "Template.h"
#include "main.h"
#include "CAN_receive.h"
#include "can.h"
#include "detect_task.h"
#include "Feedback_task.h"
#include "remote_control.h"
/*
 * BSP驱动模块头文件 (BSP: Board Support Package 板级支持包，通常指硬件驱动层代码封装模块头文件)
*/
#include "bsp_adcu_mode.h"
#include "bsp_gl_steering.h"
#include "bsp_zs_adc.h"
#include "bsp_hc_coulombmeter.h"
#include "bsp_tools.h" 

#include "bsp_hg_driver.h"
#include "bsp_np_driver.h"

#include "bsp_tsy_brake.h"
#include "bsp_zdw_brake.h"
#include "bsp_gl_brake.h"

#include "bsp_zs_relay.h"
#include "bsp_by_relay.h"



typedef struct
{
  	const motor_measure_t *chassis_motor_measure;
 	int16_t angle_set;
  	int16_t speed;
  	int32_t speed_set;
  	int16_t give_current;
	
	uint8_t brak_set;
	uint8_t speed_gear;
	uint8_t speed_flag;
	uint8_t angel_flag;

} Chassis_motor;


typedef struct {

	const RC_ctrl_t* chassis_RC;                   // 遥控器控制数据指针
	const adcu_mode_t* adcu_mode_c;                // 自动驾驶模式控制数据指针
	const hg_driver_feedback* hg_driver_data;      // 驱动电机反馈数据
	const gl_steering_feedback* gl_steering_data;  // 转向电机反馈数据
	const tsy_brake_feedback* tsy_brake_data;      // 天尚元刹车
	const zdw_brake_feedback* zdw_brake_data;      // 自动王刹车
	const battery_t* battery_info;                 // 电池信息

  	Chassis_motor motor_chassis[NAME_LIST_LENGHT];         

	Chassis_Mode chassis_mode;  // 底盘当前工作模式

	uint8_t Switch_num;
	int16_t speed;
	uint8_t chaiss_Mode;
	uint8_t speed_mode;  // 速度模式-机械换挡

	float   vx_set;     // 底盘线速度设定值，单位km/s
	short   angle_set;  // 底盘角度设定值，单位rad/s*0.001
	short   brake_set;  // 制动设定值

	uint8_t stop;       // 急停状态

	uint8_t gear;        // 当前档位 前进or后退
	uint8_t can_enable;  // can 控制使能 0,无设备使能,1 adcu使能,2 遥控器使能

	uint8_t  failure_level;  // 故障等级
	uint32_t failure_code;   // 故障码
	uint16_t tim_light;      //左右转向灯计时

	uint8_t record_points;   // 记录坐标点
	uint8_t adcu_canEnable;  // adcu can控制使能

	uint16_t speed_kmh;      // 当前车辆运行速度
	uint32_t total_km;       // 总里程
	uint8_t  total_life;     // 续航里程
	uint8_t  system_status;  // 系统状态

} Chassis_Move;

extern const Chassis_Move *get_chassis_move_point(void);


#endif  //chassis_task

