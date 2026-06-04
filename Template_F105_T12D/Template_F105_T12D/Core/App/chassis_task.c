/**
 ****************************(C) COPYRIGHT 2024 BY****************************
 * @file       chassis.c/h
 * @brief      底盘控制任务，实现移动机器人的运动控制
 *             支持多轮驱动、转向和制动控制，包含模式切换和故障处理
 * @note       适用于复杂底盘系统的高精度控制
 * @history
 *  Version    Date            Author          Modification
 *  V1.0.0     2026-6-3         BY             1. 初始版本移植T12D
 *
 ****************************(C) COPYRIGHT 2024 BY****************************
 */
#include "chassis_task.h"
#include "cmsis_os.h"
#include "remote_control.h"


Chassis_Move chassis_move;
// static uint32_t greal_time_F=0;
// static uint32_t greal_time_B=0;

extern VCU_Status vcu_status_data;
extern VCU_Info vcu_info_data;
extern float dictance_fb[2];	// 拉线传感器距离
extern uint8_t Offline_list_length;	// 错误长度
extern uint8_t Offline_list_id[DEVICE_LENGTH];
// extern BMS_DATA bms_data_t;


static void chassis_init(Chassis_Move* chassis_move_init);               // 底盘初始化函数，初始化底盘运动控制结构体
static void chassis_feedback_update(Chassis_Move* chassis_move_update);  // 底盘反馈数据更新函数，更新底盘电机的反馈数据
static void chassis_set_mode(Chassis_Move* chassis_move_mode);           // 设置底盘控制模式
static void chassis_set_contorl(Chassis_Move* chassis_move_control);     // 设置底盘控制参数，如速度、角度、制动等
void   motor_contorl(Chassis_Move* chassis_move_control);                // 驱动、转向、制动电机控制

//extern motor_fb_t drv_motor_fb[CAN_DRV_MOTOR_NUM];												// 外部声明驱动电机反馈数据数组
//extern motor_fb_t turn_motor_fb[CAN_DRV_MOTOR_NUM]; 											// 外部声明转向电机反馈数据数组

uint8_t remoteControl_mode_switch(Chassis_Move* chassis_move_mode);  // 使用遥控器切换模式
uint8_t knob_mode_switch(Chassis_Move* chassis_move_mode);           // 使用旋钮切换模式
uint8_t priority_mode_switch(Chassis_Move* chassis_move_mode);		// 优先级切换模式
void chassis_rcu_mode(Chassis_Move* chassis_move_mode);  			// 遥控控制任务

void chassis_relay_control(Chassis_Move* chassis_move);				// 继电器选择
void chassis_drive_steer_control(Chassis_Move* chassis_move);		// 驱动、转向、刹车控制
void chassis_safety_protect(Chassis_Move* chassis_move);			// 安全保护
void chassis_mode_standby(Chassis_Move* chassis_move_mode); 		// 待机 模式

//void chassis_parking_mode(Chassis_Move* chassis_move_mode);						// 驻车模式
void chassis_mode_drive(Chassis_Move* chassis_move_mode);    // 手动驾驶模式
void chassis_adcu_mode(Chassis_Move* chassis_move_mode);     // 自动驾驶模式
void system_self_test();                                     // 系统自检
void chassis_info_parsing(void);                                 // 底盘信息解析

// 外部变量：标识物距离（单位：mm）、标识物角度（单位：度）
extern uint16_t biaoqian_dis;
extern int16_t biaoqian_angle;


void check_IN_RC(void);
void CAN_Tx_Fun(void);
void Switch_Fun(const uint8_t SW_num);

extern void buzzer_warn_error(uint8_t num);

const Chassis_Move *get_chassis_move_point(void)
{
    return &chassis_move;
}


// 里程计相关变量
static uint32_t total_mileage = 0;         // 10秒统计一次的显示里程，单位：0.1km
static float high_prec_mileage = 0.0f;     // 200ms统计一次的高精度里程，单位：0.1km
static uint32_t flash_mileage = 0;         // 从flash读取的累计里程
static uint32_t last_stat_time = 0;        // 上次统计高精度里程的时间
static uint32_t last_display_time = 0;     // 上次更新显示里程的时间
static uint32_t last_save_time = 0;        // 上次保存里程到flash的时间
static uint32_t mileage_buffer = 0;        // 里程缓冲区，用于flash写入
static uint32_t trouble_free_up_time = 0;  // 无故障运行时间，单位：s

// 里程计相关常量
#define HIGH_PREC_STAT_INTERVAL 200   // 高精度里程统计间隔，单位：ms
#define DISPLAY_STAT_INTERVAL 10000   // 显示里程统计间隔，单位：ms
#define MILEAGE_SAVE_INTERVAL 600000  // 里程保存间隔，单位：ms (10分钟)
#define MILEAGE_FLASH_ADDR 0x00       // 里程在flash中的偏移地址

// 初始化里程计函数
void mileage_init(void) 
{
	// 从flash读取累计里程
	Flash_Read(&flash_mileage, 1);

	// 初始化当前累计里程
	if (flash_mileage > 0 && flash_mileage < 999999) 
	{
		total_mileage     = flash_mileage;
		high_prec_mileage = (float)flash_mileage;
	}
	else 
	{
		total_mileage     = 0;
		high_prec_mileage = 0.0f;
	}

	// 初始化时间变量
	last_stat_time    = xTaskGetTickCount();
	last_display_time = xTaskGetTickCount();
	last_save_time    = xTaskGetTickCount();
}

// 更新里程函数
void mileage_update(void) 
{
	uint32_t current_time = xTaskGetTickCount();

	  // 每200ms统计一次高精度里程
	if (current_time - last_stat_time >= HIGH_PREC_STAT_INTERVAL) 
	{
		  // 计算本次统计周期内行驶的里程：速度(0.1km/h) * 时间(h) = 里程(0.1km)
		  // 速度单位：0.1km/h，时间单位：ms，转换为h需要除以3600000
		float time_hour = (current_time - last_stat_time) / 3600000.0f;
		float speed_kmh = chassis_move.speed_kmh;                        // 转换为km/h
		                                                    // float speed_kmh = chassis_move.speed_kmh * 0.1f; // 转换为km/h
		float mileage_add = speed_kmh * time_hour * 10.0f;  // 转换为0.1km

		  // 更新高精度里程
		high_prec_mileage += mileage_add;

		  // 更新统计时间
		last_stat_time = current_time;
	}

	  // 每10s更新一次显示里程
	if (current_time - last_display_time >= DISPLAY_STAT_INTERVAL) 
	{
		  // 将高精度里程转换为uint32类型的显示里程
		total_mileage = (uint32_t)high_prec_mileage;

		  // 更新显示时间
		last_display_time = current_time;
	}

	  // 每30分钟保存一次里程到flash，且当flash中的里程小于当前里程时
	if ((current_time - last_save_time >= MILEAGE_SAVE_INTERVAL) && ((uint32_t)high_prec_mileage > flash_mileage)) 
	{
		  // 更新flash里程
		flash_mileage  = (uint32_t)high_prec_mileage;
		mileage_buffer = flash_mileage;

		  // 保存到flash
		Flash_Write(&mileage_buffer, 1);

		  // 更新保存时间
		last_save_time = current_time;
	}
}


void chassis_task(void const * argument)
{
  /* USER CODE BEGIN chassis_task */
  /* Infinite loop */
	
	memset      (&chassis_move, 0, sizeof(chassis_move));  // 初始化底盘控制结构体
	osDelay     (1000);                                    // 等待硬件初始化完成	
	chassis_init(&chassis_move);                           // 底盘初始化
	mileage_init();										   // 里程初始化

	for (;;) 
	{
		chassis_set_mode(&chassis_move); // 使用车载旋钮切换模式/使用遥控器切换模式
		
		switch (chassis_move.chassis_mode) // 模式切换
		{
			case Chassis_Rcu_Mode:
				chassis_rcu_mode(&chassis_move); break;	// 遥控模式
		
			case Chassis_Adcu_Mode:
				chassis_adcu_mode(&chassis_move);break; // 自动驾驶模式
		
			case Drive_Mode_Manual:
				chassis_mode_drive(&chassis_move); break;	// 人工驾驶模式
		
			default:
				chassis_mode_standby(&chassis_move);break;
		}

		system_self_test(&chassis_move);// 系统自检
		chassis_safety_protect(&chassis_move);// 安全保护模块
		chassis_drive_steer_control(&chassis_move);// 驱动、转向、刹车设置
		chassis_relay_control(&chassis_move);// 继电器设置
		
		if (chassis_move.tim_light > 50) // 灯光闪烁时间控制，超过50ms闪烁一次
			chassis_move.tim_light = 0;
		else
			chassis_move.tim_light++;

		chassis_info_parsing();	// 底盘信息解析
		mileage_update();	// 更新里程
				
		osDelay(20);
	}
  /* USER CODE END chassis_task */
}

/*
 * @brief 		初始化底盘控制结构体
 * @param[in] 	chassis_move_init 底盘控制结构体指针
 * @retval 		无
 */
static void chassis_init(Chassis_Move* chassis_move_init) 
{
	if (chassis_move_init == NULL) 
	{
		return;
	}
	
	vcu_status_data.vcu_ready   = 0;     // 初始时VCU未准备就绪
	vcu_status_data.vcu_selfchk = 0x01;  // 初始时VCU处于自检状态
	
	chassis_move_init->chassis_mode     = Drive_Mode_Standby;            // 初始时底盘模式为待机模式
	chassis_move_init->chassis_RC       = get_remote_control_point();    // 获取 T12D 遥控器数据指针
	chassis_move_init->adcu_mode_c      = get_adcu_mode_data_point();    // 获取 ADCU 数据指针
	chassis_move_init->hg_driver_data   = get_hg_driver_data_point();    // 获取 海格 驱动电机数据指针
	chassis_move_init->gl_steering_data = get_gl_steering_data_point();  // 获取 公路 转向数据指针
	chassis_move_init->zdw_brake_data   = get_zdw_brake_data_point();    // 获取 自动王 数据指针
	// chassis_move_init->tsy_brake_data = get_tsy_brake_data_point();
	// chassis_move_init->gl_brake_data = get_gl_brake_data_point();
	chassis_move_init->battery_info     = get_battery_data_point();      // 获取电池信息数据指针
}


/*********************************************************     控制模式  切换      ******************************************************/

/*
 * @brief 		设置底盘模式，根据 遥控器 或 车载旋钮 切换模式
 * @param[in] 	chassis_move_mode 底盘控制结构体指针
 * @retval 		switch语句判断，默认使用优先级切换模式
 */
static void chassis_set_mode(Chassis_Move* chassis_move_mode) 
{
	
	if (chassis_move_mode == NULL) return;  // 参数检查，确保传入非空指针
	
	chassis_move_mode->vx_set = 0;  // 初始化速度设置为0
	
	switch (3) 
	{
	case 1:   // 遥控器切换模式
		chassis_move_mode->chassis_mode = remoteControl_mode_switch(chassis_move_mode);break;
	case 2:   // 车载旋钮切换模式
		chassis_move_mode->chassis_mode = knob_mode_switch(chassis_move_mode);break;
	case 3:   //优先级切换模式
		chassis_move_mode->chassis_mode = priority_mode_switch(chassis_move_mode);break;
	default: 
	
	}
}

/**
 * @brief 遥控器模式切换函数
 * @param chassis_move_mode 底盘运动结构体指针
 * @return uint8_t 返回驱动模式:
 *         - Chassis_Rcu_Mode:   遥控器上档 -> 停车模式
 *         - Chassis_Adcu_Mode:  遥控器中档 -> 遥控模式
 *         - Drive_Mode_Standby: 默认 -> 待机模式
 */
uint8_t remoteControl_mode_switch(Chassis_Move* chassis_move_mode) 
{
	if (chassis_move_mode->chassis_RC == NULL) return Drive_Mode_Standby;
		
	if     (switch_is_up(chassis_move_mode->chassis_RC->rc.s[2]))  // 遥控器模式切换通道处于上档
	return Chassis_Rcu_Mode;                                    // 进入停车模式
		
	else   if (switch_is_mid(chassis_move_mode->chassis_RC->rc.s[2]))  // 遥控器模式切换通道处于中档
	return Chassis_Adcu_Mode;                                       // 进入遥控模式
		
  //// 遥控器模式切换通道处于下档DRIVE_MODE_MANUAL
  //else if (switch_is_down(chassis_move_mode->chassis_RC->rc.s[CHASSIS_MODE_CHANNEL]))
  //return DRIVE_MODE_MANUAL; // 进入无人驾驶模式
		
	else return Drive_Mode_Standby;  // 进入待机模式
}

/**
 * @brief  车载旋钮 模式切换函数
 * @note   根据三个继电器状态判断当前工作模式
 * @param  chassis_move_mode: 底盘运动模式指针
 * @retval uint8_t: 返回当前底盘工作模式
 *                     - Drive_Mode_Manual:  手动驾驶模式
 *                     - Chassis_Rcu_Mode:   遥控模式
 *                     - Chassis_Adcu_Mode:  自动驾驶模式
 *                     - Drive_Mode_Standby: 待机模式
 */
uint8_t knob_mode_switch(Chassis_Move* chassis_move_mode) {

	if (1 == getRelayState_zs(1))
		return Drive_Mode_Manual;  // 手动驾驶模式[手动控制]

	else if (1 == getRelayState_zs(2))
		return Chassis_Rcu_Mode;  // 进入遥控模式

	else if (1 == getRelayState_zs(3))
		return Chassis_Adcu_Mode;  // 进入自动驾驶模式

	else
		return Drive_Mode_Standby;  // 进入待机模式
}

/**
 * @brief 优先模式切换
 *
 * 根据继电器状态、ADCU/RCU状态及遥控通道值进行优先级判断，
 * 决定底盘进入的工作模式。
 *
 * @param chassis_move_mode 底盘运动控制结构体指针
 * @return Chassis_Mode 底盘工作模式：
 *         - Drive_Mode_Manual: 手动模式（继电器3闭合）
 *         - Chassis_Adcu_Mode: ADCU模式（ADCU正常且使能）
 *         - Chassis_Rcu_Mode: RCU模式（RCU正常）
 *         - Drive_Mode_Standby: 待机模式（无有效控制源）
 */
uint8_t priority_mode_switch(Chassis_Move* chassis_move_mode) 
{

	if(getRelayState_zs(3) == 1) return Drive_Mode_Manual;
	
	/*
	 * 优先级判断逻辑：
	 * 1. 如果继电器3闭合，									   优先进入手动驾驶模式（Drive_Mode_Manual）。
	 * 2. 如果ADCU正常且使能，并且遥控器模式切换通道处于下档，	 进入自动驾驶模式（Chassis_Adcu_Mode）。
	 * 3. 如果RCU正常，并且遥控器模式切换通道处于上档，			 进入遥控模式（Chassis_Rcu_Mode）。
	 * 4. 如果以上条件均不满足，							    进入待机模式（Drive_Mode_Standby）。
	*/
	if((toe_is_error(ADCU_TOE) == 0 ) && (chassis_move_mode->adcu_mode_c->ADCU_canEnable == 1) 
										 && (chassis_move_mode->chassis_RC->rc.var[0] < 500))
	{
		return Chassis_Adcu_Mode;
	}	

	else if ((toe_is_error(RCU_TOE) == 0) && (chassis_move_mode->chassis_RC->rc.var[0] > 500))
		return Chassis_Rcu_Mode;
	
	else return Drive_Mode_Standby; // 进入待机模式
		
	
	
}

// 底盘 待机 模式控制函数
void chassis_mode_standby(Chassis_Move* chassis_move_mode) 
{
	// 待机模式下的控制逻辑
	chassis_move_mode->vx_set = 0;	  // 线速度设为0
	chassis_move_mode->brake_set = 0; // 制动设为0
	chassis_move_mode->angle_set = 0; // 角速度设为0
}


/***************************************************   自检、保护、驱动-转向、继电器   ***************************************************/

// 底盘自检函数
void system_self_test(Chassis_Move* self) 
{
	return; // 暂时屏蔽自检功能，后续根据实际需求完善自检逻辑

	// BMS检查
	// *VCU状态码 1 bit 启动电池电量不足
	// *VCU状态码 2 bit 动力电池电量不足
	// *VCU状态码 3 bit 预留
	// *VCU状态码 4 bit 预留	

	// 检查启动电池电量
//	if (self->battery_info[STARTER_BATTERY].SOC <= 20)
//		tools_setBit(&self->vcu_state, BATTERY_STATE_BASE_ADDRESS + STARTER_BATTERY);
//	else
//		tools_clearBit(&self->vcu_state, BATTERY_STATE_BASE_ADDRESS + STARTER_BATTERY);

//	// 检查动力电池电量
//	if (self->battery_info[POWER_BATTERY_1].SOC <= 20)
//		tools_setBit(&self->vcu_state, BATTERY_STATE_BASE_ADDRESS + POWER_BATTERY_1);
//	else
//		tools_clearBit(&self->vcu_state, BATTERY_STATE_BASE_ADDRESS + POWER_BATTERY_1);

	// 在线状态检查
	// *VCU状态码 5  bit 遥控器
	// *VCU状态码 6  bit 前驱电机
	// *VCU状态码 7  bit 后驱电机
	// *VCU状态码 8  bit 前转电机
	// *VCU状态码 9  bit 后转电机
	// *VCU状态码 10 bit 前刹电机
	// *VCU状态码 11 bit 后刹电机
	// *VCU状态码 12 bit 继电器x口
	// *VCU状态码 13 bit 预留

//	// 遥控器
//	if (toe_is_error(RCU_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + RCU_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + RCU_TOE);
//	// 前驱动电机
//	if (toe_is_error(MOTOR_DRIVE_1_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_DRIVE_1_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_DRIVE_1_TOE);
//	// 后驱动电机
//	if (toe_is_error(MOTOR_DRIVE_2_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_DRIVE_2_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_DRIVE_2_TOE);
//	// 前转向电机
//	if (toe_is_error(MOTOR_STEERING1_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_STEERING1_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_STEERING1_TOE);

//	// 制动电机
//	if (toe_is_error(MOTOR_BRAKE1_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_BRAKE1_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + MOTOR_BRAKE1_TOE);


//	// 动力电池
//	if (toe_is_error(BATTERY_STARTER_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + BATTERY_STARTER_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + BATTERY_STARTER_TOE);

//	// 继电器x口上传
//	if (toe_is_error(RELAY_CAN_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + RELAY_CAN_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + RELAY_CAN_TOE);

//	// 库仑计
//	if (toe_is_error(BATTERY_STARTER_TOE) != 0)
//		tools_setBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + BATTERY_STARTER_TOE);
//	else
//		tools_clearBit(&self->vcu_state, DEVIVE_STATE_BASE_ADDRESS + BATTERY_STARTER_TOE);

}

// 底盘安全保护函数, 驱动 转向 刹车 限幅
void chassis_safety_protect(Chassis_Move* chassis_move) {

	/******************************************  驱动 转向 刹车 限幅  *****************************************/
	
	if (chassis_move->gear == Drive) 		 // 速度限制
	{
		if (chassis_move->vx_set >= 40.0f)
			chassis_move->vx_set = 40.0f;
	}
	else if (chassis_move->gear == Reverse) 
	{
		if (chassis_move->vx_set >= 7.0f)
			chassis_move->vx_set = 7.0f;
	}
	else {
		chassis_move->vx_set = 0.0f;
	}
	
	if (chassis_move->angle_set > 25.0f)  	// 转角限制
		chassis_move->angle_set = 25.0f;
	else if (chassis_move->angle_set < -25.0f)
		chassis_move->angle_set = -25.0f;
	else ;
	
	if (chassis_move->brake_set > 700) 		 // 刹车大小限制
		chassis_move->brake_set = 700;
	else if (chassis_move->brake_set < 0)
		chassis_move->brake_set = 0;


	/******************************************  故障检测与处理  *****************************************/

	if (chassis_move->hg_driver_data[0].fault_code != 0)		// 驱动器故障 故障号1
		tools_setBit(&chassis_move->failure_code, 1);
	else
		tools_clearBit(&chassis_move->failure_code, 1);


	if (chassis_move->hg_driver_data[1].fault_code != 0)		// 后驱动器故障 故障号2
		tools_setBit(&chassis_move->failure_code, 2);
	else
		tools_clearBit(&chassis_move->failure_code, 2);


	if (chassis_move->gl_steering_data[0].failure_code != 0)	// 公路转向 故障号3
		tools_setBit(&chassis_move->failure_code, 3);
	 else
	 	tools_clearBit(&chassis_move->failure_code, 3);

	if (chassis_move->gl_steering_data[1].failure_code != 0)	// 公路转向 故障号4
		tools_setBit(&chassis_move->failure_code, 4);
	else
	 	tools_clearBit(&chassis_move->failure_code, 4);	
	

	if (chassis_move->tsy_brake_data[0].system_status != 1)		// 刹车电机 故障号5
		tools_setBit(&chassis_move->failure_code, 5);
	else
		tools_clearBit(&chassis_move->failure_code, 5);


	// 启动电池 故障号8
//	if ((chassis_move->battery_info[STARTER_BATTERY].SOC > 5) && (chassis_move->battery_info[STARTER_BATTERY].SOC < 20))
//		tools_setBit(&chassis_move->failure_code, 4);
//	else
//		tools_clearBit(&chassis_move->failure_code, 4);

	// 动力电池 故障号 16
//	if (chassis_move->battery_info[POWER_BATTERY_1].failure_level != 0)
//		tools_setBit(&chassis_move->failure_code, 5);
//	else
//		tools_clearBit(&chassis_move->failure_code, 5);

	/* 驱动 转向 刹车 限幅*/
	// 软件急停
//	if (chassis_move->failure_code != 0)
//		tools_setBit_8bit(&chassis_move->stop, 1);
//	else
//		tools_clearBit_8bit(&chassis_move->stop, 1);

//	// 外部急停
//	if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_11) == GPIO_PIN_SET)
//		tools_setBit_8bit(&chassis_move->stop, 2);
//	else
//		tools_clearBit_8bit(&chassis_move->stop, 2);

	/******************************************  急停  *****************************************/
	
	if (switch_is_down(chassis_move->chassis_RC->rc.s[3]))		// 遥控急停 -> 右上角拨杆 -> 下档位

		tools_setBit_8bit(&chassis_move->stop, 3);
	else
		tools_clearBit_8bit(&chassis_move->stop, 3);

	
	if(chassis_move->adcu_mode_c->ADCU_stop)				// 无人急停
		tools_setBit_8bit(&chassis_move->stop, 4);
	else
		tools_clearBit_8bit(&chassis_move->stop, 4);



	// 急停复位
//	if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_12) == GPIO_PIN_RESET) {
//		chassis_move->stop = 0;	// 急停复位	
//	}

	if((chassis_move->failure_code!=0))  	// 故障状态
		chassis_move->system_status = 1;
	else
		chassis_move->system_status = 0;
		
	if (chassis_move->stop)  				// 急停状态
	{
		chassis_move->vx_set    = 0;
		chassis_move->brake_set = 600;
		RELAY_1_H; 							// 复位按键灯亮
	}
	else 
	{
		RELAY_1_L;  						// 复位按键灯灭
	}

	
	if (chassis_move->brake_set > 0)// 刹车与速度互斥处理
		chassis_move->vx_set = 0;
}

// 底盘 驱动 转向 控制函数
void chassis_drive_steer_control(Chassis_Move* chassis_move) {
	
	// 发送 海格 驱动报文
	hg_driver_set_speed(CAN_CHANNEL_1, HG_DRIVE_CAN_SEND_ID1, chassis_move->gear, chassis_move->vx_set, 0);	
	
	// 发送 公路 转向
	//gl_trreing_set_angle(CAN_CHANNEL_1, GL_STEERING_CAN_SEND_ID1, DRIVE_MODE_MANUAL, -chassis_move->angle_set*18);
	gl_trreing_set_angle(CAN_CHANNEL_1, GL_STEERING_CAN_SEND_ID1, chassis_move->chassis_mode, chassis_move->angle_set*18);
	
	// 发送 天尚元 刹车can报文
	//tsy_brake_set_pressure(CAN_CHANNEL_1, TSY_BRAKE_CAN_SEND_ID1, chassis_move->chassis_mode, chassis_move->brake_set);
	zdw_brake_set_pressure(chassis_move->brake_set);// 发送 自动王 刹车can报文
}

// 底盘 继电器 控制函数
void chassis_relay_control(Chassis_Move* chassis_move) 
{
	
	switch (1) 											// 底盘继电器控制模式选择
	{
		case 1: zs_canRelay_output(0); break; 			// 使用中盛 CAN继电器输出
		case 2: by_relay_output(getSingle()); break;	// 使用北峪 继电器输出
		default: break;
	}
}

// 底盘信息解析
void chassis_info_parsing() 
{
	chassis_move.speed_kmh = RPM_TO_SPEED_HIGHT_SPEED(chassis_move.hg_driver_data[0].motor_speed);
	chassis_move.total_km = high_prec_mileage;
}


/***************************************************        遥控 控制任务        ***************************************************/

void chassis_rcu_mode(Chassis_Move* chassis_move_mode) 
{
	setSingle(0); // 遥控模式下，使用北峪 继电器输出，设置单灯控制为0，表示使用 遥控器 控制 继电器

	if (chassis_move_mode->chassis_mode == Chassis_Rcu_Mode) 
	{
		chassis_move_mode->adcu_canEnable = 0;	// 进入遥控模式，禁止 ADCU 控制


		/**************************************前后摇杆处理**********************************************/

		// ch[2] 为 左摇杆 -> 纵轴 , ch[3] 为 左摇杆 -> 横轴 ，纵轴范围 -1000 ~ 1000

		if (chassis_move_mode->chassis_RC->rc.ch[2] > 50) 				// 拨杆上推
		{
			chassis_move_mode->vx_set = (chassis_move_mode->chassis_RC->rc.ch[2]) * 0.050f;  // 将遥控器拨杆值转换为速度值，范围0-50km/h
		}

		else if (chassis_move_mode->chassis_RC->rc.ch[2] < -50) 		// 拨杆下推
		{
			chassis_move_mode->vx_set = 0;
			chassis_move_mode->brake_set = -chassis_move_mode->chassis_RC->rc.ch[2] * 0.6;   // 将遥控器拨杆值转换为制动力值，范围0-600
		}

		else 														// 停止状态
		{
			chassis_move_mode->vx_set = 0;
			chassis_move_mode->brake_set = 0;
		}

		/**************************************左右摇杆处理**********************************************/

		// ch[0] 为 右摇杆 -> 横轴，ch[1] 为 右摇杆 -> 纵轴

		if (abs(chassis_move_mode->chassis_RC->rc.ch[0]) <= 50)	 // 消抖
			chassis_move_mode->angle_set = 0;
		else
			chassis_move_mode->angle_set = -chassis_move_mode->chassis_RC->rc.ch[0] * 25 / 1000; 
			// 将遥控器拨杆值转换为转角值，范围-25°~25°


		/**************************************四个拨杆处理**********************************************/
		

		// 左上角拨杆 -> 前进后退模式切换 -> 上档位，中档位，下档位

		if (switch_is_up(chassis_move_mode->chassis_RC->rc.s[0]))
		{
			chassis_move_mode->vx_set = chassis_move_mode->vx_set;
			chassis_move_mode->gear = Drive;
		}

		else if (switch_is_mid(chassis_move_mode->chassis_RC->rc.s[0])) 
		{
			chassis_move_mode->vx_set = 0;
			chassis_move_mode->gear = Neutral;
		}

		else if (switch_is_down(chassis_move_mode->chassis_RC->rc.s[0])) 
		{
			chassis_move_mode->vx_set = (chassis_move_mode->chassis_RC->rc.ch[2]) * 0.005f;;
			chassis_move_mode->gear = Reverse;
		}

		// 左中 拨杆 -> 速度调节   上档位 -> 低速、中档位 -> 中速、下档位 -> 高速
		if (chassis_move_mode->gear == Drive)   // 速度调节 开关
		{
			if (switch_is_up(chassis_move_mode->chassis_RC->rc.s[1])) 				// 低速
				chassis_move_mode->vx_set = chassis_move_mode->vx_set * 0.15f;
			
			else if (switch_is_down(chassis_move_mode->chassis_RC->rc.s[1])) {		// 高速
				;
			}
			else chassis_move_mode->vx_set = chassis_move_mode->vx_set * 0.2f;	// 中速
		}



		// 右中 拨杆 -> 喇叭控制   下档位 ->开；中档位、上档位 -> 关
		if (switch_is_down(chassis_move_mode->chassis_RC->rc.s[2])) 
			canSwSetSingle(horn, 1); // 喇叭 开
				
		else canSwSetSingle(horn, 0); // 喇叭 关
				

		// 右上 拨杆 为急停，转移至 上面 安全保护 逻辑中
		

		/**************************************两个旋钮处理**********************************************/

		// 右旋钮 -> 灯光控制 
		if (chassis_move_mode->chassis_RC->rc.var[1] > 300 && chassis_move_mode->chassis_RC->rc.var[1] < 600) 
			canSwSetSingle(low_beam, 1);	
				else if (chassis_move_mode->chassis_RC->rc.var[1] > 600 && chassis_move_mode->chassis_RC->rc.var[1] < 1200) 
			canSwSetSingle(low_beam, 1); 
		
		else canSwSetSingle(low_beam, 0); 	// 灯光 关
			
		


		// **************************************前进后退灯光处理**********************************************
		
		if (chassis_move_mode->vx_set == 0) 
		{
			canSwSetSingle(brake_light, 1);  			// 刹车灯亮
		}
		else 
		{
			canSwSetSingle(brake_light, 0);  			// 刹车灯
		}

		if (chassis_move_mode->gear == Reverse)	
			canSwSetSingle(reversing_light, 1);  		// 倒车灯亮
		else
			canSwSetSingle(reversing_light, 0);  		// 倒车灯灭

		if(chassis_move_mode->chassis_RC->rc.var[1] < 500)
			canSwSetSingle(low_beam, 0); 				 // 近光灯亮
		else
			canSwSetSingle(low_beam, 1);  				// 近光灯灭


		/**************************************左右转灯光处理**********************************************/
		
		// 读取 右摇杆 角度
		if (chassis_move_mode->chassis_RC->rc.ch[0] > 50) 			// 右转
		{
			if (chassis_move.tim_light > 25) 
			{
				canSwSetSingle(left_led, 1);
				canSwSetSingle(right_led, 0);
			}
			else 
			{
				canSwSetSingle(left_led, 0);
				canSwSetSingle(right_led, 0);
			}
		}

		else if (chassis_move_mode->chassis_RC->rc.ch[0] < -50) 	// 左转
		{
			if (chassis_move.tim_light > 25) 
			{
				canSwSetSingle(left_led, 0);
				canSwSetSingle(right_led, 1);
			}
			else 
			{
				canSwSetSingle(left_led, 0);
				canSwSetSingle(right_led, 0);
			}
		}
		else 
		{
			canSwSetSingle(left_led, 0);
			canSwSetSingle(right_led, 0);
		}

		/**************************************电磁刹处理**********************************************/
		
		// 电磁刹只在车子静止时关闭，车子移动时打开
		if(chassis_move_mode->vx_set ==  0 && chassis_move_mode->hg_driver_data[0].motor_speed < 10)
		{
			canSwSetSingle(electromagnetic, 0);
		}
		else
		{
			canSwSetSingle(electromagnetic, 1);
		}
	}
}

/***************************************************    自动驾驶   控制任务        ***************************************************/

void chassis_adcu_mode(Chassis_Move* self) 
{
	setSingle(0);
	self->adcu_canEnable = 1;				  // 线控使能

	// 根据ADCU数据设置底盘控制参数
	switch (self->adcu_mode_c->ADCU_gear) 
	{
		case Park:								// 停车档
			self->gear = Park;
			self->vx_set = 0;
			break;
			canSwSetSingle(electromagnetic, 0); // 电子驻车-驻车
		
		case Reverse:							//	倒车档
			self->gear = Reverse;
			self->vx_set = self->adcu_mode_c->ADCU_speedKmh;
			break;
	
		case Neutral:							//	空档
			self->gear = Neutral;
			self->vx_set = 0;
			break;

		case Drive:								//	前进档
			self->gear = Drive;
			self->vx_set = self->adcu_mode_c->ADCU_speedKmh;
			break;
		default:
			self->gear = Neutral;
			self->vx_set = 0;
			break;
	}
	
	self->angle_set = -(self->adcu_mode_c->ADCU_angle);                        // 转向
	self->brake_set = self->adcu_mode_c->ADCU_brake * 10;                      // 刹车 将0-100的刹车值转换为0-1000的范围
	canSwSetSingle (horn, self->adcu_mode_c->ADCU_horn);                       // 喇叭
	canSwSetSingle (low_beam, self->adcu_mode_c->ADCU_lowBeam);                // 前照大灯
	canSwSetSingle (reversing_light, self->adcu_mode_c->ADCU_reversingLight);  // 倒车灯
	canSwSetSingle (brake_light, self->adcu_mode_c->ADCU_brakeLight);          // 刹车灯
	canSwSetSingle (electromagnetic,self->adcu_mode_c->ADCU_electromagnetic);  // 电磁刹
	
	
	
	// 左右转向灯
	if (chassis_move.tim_light > 25) 
	{
		canSwSetSingle(left_led, self->adcu_mode_c->ADCU_leftLight);
		canSwSetSingle(right_led, self->adcu_mode_c->ADCU_rightLight);
	}
	else 
	{
		canSwSetSingle(left_led, 0);
		canSwSetSingle(right_led, 0);
	}

}


/***************************************************    手动驾驶   控制任务        ***************************************************/
void chassis_mode_drive(Chassis_Move* chassis_move_mode) 
{
	chassis_move_mode->vx_set = 0;
	chassis_move_mode->angle_set = 0;
	chassis_move_mode->brake_set = 0;
	setSingle(0);

	if ((1 == getRelayState_zs(3)) && (chassis_move_mode->chassis_mode == Drive_Mode_Manual)) // 人工模式下且使能按钮按下
	{
		chassis_move_mode->adcu_canEnable = 0;				  // 线控失能

		if(1 == getRelayState_zs(2)) 
		{
			chassis_move_mode->gear = Drive;
			chassis_move_mode->vx_set = zs_adc_toPercentage(0, 1) * 7;
		}
		else
		{
			chassis_move_mode->gear = Reverse;
			chassis_move_mode->vx_set = zs_adc_toPercentage(0, 1) * 5;
		}
		
		if (chassis_move_mode->gear == Reverse)
			canSwSetSingle(reversing_light, 1);  // 倒车灯亮
		else
			canSwSetSingle(reversing_light, 0);  // 倒车灯灭

		if(chassis_move_mode->vx_set == 0)
			canSwSetSingle(brake_light, 1);  // 刹车灯亮
		else
			canSwSetSingle(brake_light, 0);  // 刹车灯灭
		
		canSwSetSingle(horn, getRelayState_zs(1));  // 继电器1控制喇叭
			
		if(chassis_move_mode->vx_set == 0 && chassis_move_mode->hg_driver_data->motor_speed < 10)  // 电子驻车-驻车
		{
			canSwSetSingle(electromagnetic, 0);
		}
		else
		{
			canSwSetSingle(electromagnetic, 1);			
		}


	/**************************************左右转灯光处理**********************************************/
		// 读取 右摇杆 角度

		if (chassis_move_mode->gl_steering_data[0].angle  > 3) // 右转
		{
			if (chassis_move.tim_light > 25) 
			{
				canSwSetSingle(left_led, 1);
				canSwSetSingle(right_led, 0);
			}
			else 
			{
				canSwSetSingle(left_led, 0);
				canSwSetSingle(right_led, 0);
			}
		}
		else if (chassis_move_mode->gl_steering_data[0].angle < -3) // 左转
		{
			if (chassis_move.tim_light > 25) {
				canSwSetSingle(left_led, 0);
				canSwSetSingle(right_led, 1);
			}
			else {
				canSwSetSingle(left_led, 0);
				canSwSetSingle(right_led, 0);
			}
		}
		else {
			canSwSetSingle(left_led, 0);
			canSwSetSingle(right_led, 0);
		}
		
			
	
	}
}

// 停止模式
void chassis_stop_mode(Chassis_Move* chassis_move_mode) 
{
	                                        // 停止模式下的控制逻辑
	chassis_move_mode->vx_set         = 0;  // 线速度设为0
	chassis_move_mode->brake_set      = 0;  // 制动设为0
	chassis_move_mode->angle_set      = 0;  // 角速度设为0
	chassis_move_mode->adcu_canEnable = 0;  // 线控失能
}

void check_IN_RC()
{
	if(RPM_MAX < chassis_move.motor_chassis[AJN_Motor_flag_1].speed_set)
		chassis_move.motor_chassis[AJN_Motor_flag_1].speed_set = 0; 
	
	if(RPM_MAX < chassis_move.motor_chassis[AJN_Motor_flag_2].speed_set)
		chassis_move.motor_chassis[AJN_Motor_flag_2].speed_set = 0; 
	
	if(BRAKE_MAX  < chassis_move.motor_chassis[GL_Brake_flag].brak_set)
		chassis_move.motor_chassis[GL_Brake_flag].brak_set = 0;

	if((ANGLE_MAX  < chassis_move.motor_chassis[GL_Steer_flag_1].angle_set)||(ANGLE_MAX < -(chassis_move.motor_chassis[GL_Steer_flag_1].angle_set)))
		chassis_move.motor_chassis[GL_Steer_flag_1].angle_set = 0;

}


void CAN_Tx_Fun()
{
			for(int i=0; i<Streer_GL_num;i++)
		{
			send_chassis_turnLoR_GL(GL_TxID_Streer_1+i*16,chassis_move.motor_chassis[GL_Steer_flag_1+i].angel_flag,chassis_move.motor_chassis[GL_Steer_flag_1+i].angle_set);
			osDelay(5);	
		}
			
		for(int i=0; i<Drive_AJN_num;i++)
		{
			send_chassis_QD_AJN(AJN_TxID_Motor_1+i,chassis_move.motor_chassis[AJN_Motor_flag_1+i].speed_flag,chassis_move.motor_chassis[AJN_Motor_flag_1+i].speed_gear,chassis_move.motor_chassis[AJN_Motor_flag_1+i].speed_set);
			osDelay(5);	
		}
			
		for(int i=0; i<Drive_HG_num;i++)
		{
			switch(i)
			{
				case 0: send_chassis_QD_HG(HG_TxID_Motor_1,chassis_move.motor_chassis[HG_Motor_flag_1].speed_flag,chassis_move.motor_chassis[HG_Motor_flag_1].speed_gear,chassis_move.motor_chassis[HG_Motor_flag_1].speed_set);
								break;
				case 1: send_chassis_QD_HG(HG_TxID_Motor_2,chassis_move.motor_chassis[HG_Motor_flag_2].speed_flag,chassis_move.motor_chassis[HG_Motor_flag_2].speed_gear,chassis_move.motor_chassis[HG_Motor_flag_2].speed_set);
								break;			
			}
			osDelay(5);	
		}
	

		send_chassis_ZD(chassis_move.motor_chassis[GL_Brake_flag].brak_set);
		osDelay(5);
			
		send_chassis_fb_0();	
    osDelay(5);
		
		send_chassis_fb_1();	
    osDelay(5);
		
		send_chassis_fb_2();	
    osDelay(5);
			
		static uint8_t uuid = 0;
		if(uuid++ > 50)
		{
			send_UUID();
		  osDelay(5);
			uuid = 0;
		}

}

void Switch_Fun(const uint8_t SW_num)
{
	if((SW_num & 0x01) == 0x01)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_1_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_1_Pin, GPIO_PIN_RESET);		
	}
	
	if((SW_num & 0x02) == 0x02)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_2_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_2_Pin, GPIO_PIN_RESET);		
	}
	if((SW_num & 0x04) == 0x04)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_3_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_3_Pin, GPIO_PIN_RESET);		
	}
	
	if((SW_num & 0x08) == 0x08)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_4_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_4_Pin, GPIO_PIN_RESET);		
	}
	if((SW_num & 0x10) == 0x10)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_5_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_5_Pin, GPIO_PIN_RESET);		
	}
	if((SW_num & 0x20) == 0x20)
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_6_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, MOS12V_6_Pin, GPIO_PIN_RESET);		
	}

}
