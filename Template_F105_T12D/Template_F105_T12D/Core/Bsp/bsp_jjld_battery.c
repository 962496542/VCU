// 金玖锂电电池模块,信号读取
// 2025-09-07
// 崔书宁
#include "bsp_jjld_battery.h"

jjld_battery_feedback jjld_battery_fb[CAN_JJLD_BATTERY_NUM] = {0};

// 获取adc反馈数据
void jjld_battery_feedback_18FF28F4(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	jjld_battery_fb[0].soc_percentage = data[1];		   // SOC百分比
	jjld_battery_fb[0].pack_current = (data[3] << 8) | data[2]; // 放电电流
	jjld_battery_fb[0].pack_voltage = (data[5] << 8) | data[4]; // 当前电压
	jjld_battery_fb[0].err_level = data[6];                // 故障等级
	jjld_battery_fb[0].err_code = data[7];                 // 故障代码
}

/**
 * @brief          获取金玖锂电电池模块数据指针
 * @param[in]      none
 * @retval         金玖锂电电池模块
 * @details        返回当前金玖锂电电池数据的只读指针，供其他模块读取使用
 */
const jjld_battery_feedback *get_jjld_battery_data_point(void)
{
    return jjld_battery_fb;
}
