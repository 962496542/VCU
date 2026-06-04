/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
#define CAN_CHANNEL_1 hcan1
#define CAN_CHANNEL_2 hcan2

#define SPEED_LIMIT_L 5.0f		  // 驱动器速度限制(km/h)
#define REVERSE_SPEED_LIMIT_L -3.0f //  驱动器倒车速度限制(km/h)

#define TIRE_DIAMETER_M 0.45f		 // 轮胎直径（单位：m）

#define GEAR_RATIO_HIGHT_SPEED 41.0f // 机械档位高速
#define GEAR_RATIO_LOW_SPEED 41.0f	 // 机械档位低速

#define coefficient 0.1884955592f			 // 0.1885f或者0.189  3.1415*60/1000

// vcu_state基址划分
#define BATTERY_STATE_BASE_ADDRESS	1	// 电池VCU状态码基地址
#define DEVIVE_STATE_BASE_ADDRESS		5 // 设备在线状态基地址

// 实际速度转换成电机RPM的转换系数
#define SPEED_TO_RPM_HIGHT_SPEED(speed) ((speed * GEAR_RATIO_HIGHT_SPEED) / (TIRE_DIAMETER_M * coefficient))
#define SPEED_TO_RPM_LOW_SPEED(speed) ((speed * GEAR_RATIO_LOW_SPEED) / (TIRE_DIAMETER_M * coefficient))

// RPM转换成实际速度
#define RPM_TO_SPEED_HIGHT_SPEED(rpm) ((rpm * TIRE_DIAMETER_M * coefficient) / GEAR_RATIO_HIGHT_SPEED) // RPM转换成实际速度
#define RPM_TO_SPEED_LOW_SPEED(rpm) ((rpm * TIRE_DIAMETER_M * coefficient) / GEAR_RATIO_LOW_SPEED)

	
	
	
  typedef enum
  {
    Drive_Mode_Standby = 0, // 待机模式：底盘仅接受旋转速度控制
    Drive_Mode_Manual,        // 人工模式[方向盘]
    Chassis_Rcu_Mode,         // 遥控模式[遥控器]
    Chassis_Adcu_Mode,        // 线控模式[自动驾驶]

    Chassis_Parking_Mode,     // 驻车模式[手动控制]

    Chassis_Stop_Mode,        // 停止模式：紧急停车
    Chassis_Follow_Mode,      // 跟随模式
  } Chassis_Mode;

//#define DRIVE_MODE_STANDBY      0    // 待机模式 - 系统待机
//#define DRIVE_MODE_MANUAL       1    // 人工模式 - 人工驾驶
//#define DRIVE_MODE_REMOTE       2    // 遥控器调试模式 - 遥控器控制
//#define DRIVE_MODE_AUTO         3    // 自动模式（线控） - 自动驾驶
//#define DRIVE_MODE_FAULT        4    // 故障保护 - 故障保护模式
  /**
   * 底盘工作模式枚举
   * 定义了底盘的不同控制模式
   */

  // 档位枚举
  typedef enum
  {
    Park = 0, // 停车档
    Reverse,  // 后退档
    Neutral,  // 空挡
    Drive			// 前进档
  } Gear;

  // 车载设备编号枚举
  typedef enum
  {
    RCU = 0,              // 遥控器
    MOTOR_DRIVE_1,        // 驱动电机前
		MOTOR_DRIVE_2,				// 驱动电机中
    MOTOR_DRIVE_3,        // 驱动电机后
    MOTOR_STEERING,       // 转向电机
    MOTOR_BRAKE,          // 制动电机
    BATTERY_POWER,        // 动力电池	
    RELAY_CAN,            // CAN继电器输入口	
		DISTANCE_SENSOR,			// 拉线传感器
		DEVICE_LENGTH,		
    BATTERY_STARTER,      // 启动电池
    H7,                   // 控制器
    RADAR_ULTRASONIC,     // 超声波雷达
    RADAR_MILLIMETER,     // 毫米波雷达
    RADAR_LASER,          // 激光雷达
    DIGITAL_TRANSMISSION, // 图传
    //DEVICE_LENGTH         // 设备长度
  } device_number;
	
//typedef struct{
//	// 轮速
//	// RPM
//	// 前进后退
//	// 当前档位
//	// 控制器温度
//	// 电机温度
//	// 故障代码
//	
//	
//} motorDrive_info;	// 驱动电机
	

//typedef struct{
//	// 轮速
//	// RPM
//	// 前进后退
//	// 当前档位
//	// 控制器温度
//	// 电机温度
//	// 故障代码
//	
//	
//} motorSteering_info;	// 转向电机

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MOS12V_1_Pin GPIO_PIN_0
#define MOS12V_1_GPIO_Port GPIOC
#define MOS12V_2_Pin GPIO_PIN_1
#define MOS12V_2_GPIO_Port GPIOC
#define MOS12V_3_Pin GPIO_PIN_2
#define MOS12V_3_GPIO_Port GPIOC
#define MOS12V_4_Pin GPIO_PIN_3
#define MOS12V_4_GPIO_Port GPIOC
#define MOS12V_5_Pin GPIO_PIN_4
#define MOS12V_5_GPIO_Port GPIOC
#define MOS12V_6_Pin GPIO_PIN_5
#define MOS12V_6_GPIO_Port GPIOC
#define RS485_S0_Pin GPIO_PIN_0
#define RS485_S0_GPIO_Port GPIOB
#define RS485_S1_Pin GPIO_PIN_1
#define RS485_S1_GPIO_Port GPIOB
#define Gear_L_Pin GPIO_PIN_11
#define Gear_L_GPIO_Port GPIOA
#define Gear_R_Pin GPIO_PIN_12
#define Gear_R_GPIO_Port GPIOA
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
