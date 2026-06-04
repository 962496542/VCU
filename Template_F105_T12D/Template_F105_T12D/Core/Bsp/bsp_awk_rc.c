#include "bsp_awk_rc.h"
awk_rc awk_rc_data;

// 遥控器接收解析数据
void awk_rc_dataParser(volatile const uint8_t *data)
{
    // 接收遥控器数据
    awk_rc_data.left_stick_x = (data[5] << 8) | data[4];    // 左摇杆X
    awk_rc_data.left_stick_y = (data[7] << 8) | data[6];    // 左摇杆Y
    awk_rc_data.right_stick_x = (data[9] << 8) | data[8];   // 右摇杆X
    awk_rc_data.right_stick_y = (data[11] << 8) | data[10]; // 右摇杆Y

    awk_rc_data.SA[0] = (data[12] >> 0) & 0x01; // 开关SA1
    awk_rc_data.SA[1] = (data[12] >> 1) & 0x01; // 开关SA2
    awk_rc_data.SA[2] = (data[12] >> 2) & 0x01; // 开关SA3
    awk_rc_data.SA[3] = (data[12] >> 3) & 0x01; // 开关SA4

    awk_rc_data.SB[0] = (data[12] >> 4) & 0x01; // 开关SB1
    awk_rc_data.SB[1] = (data[12] >> 5) & 0x01; // 开关SB2
    awk_rc_data.SB[2] = (data[12] >> 6) & 0x01; // 开关SB3
    awk_rc_data.SB[3] = (data[12] >> 7) & 0x01; // 开关SB4

    awk_rc_data.SC[0] = (data[13] >> 0) & 0x01; // 开关SC1
    awk_rc_data.SC[1] = (data[13] >> 1) & 0x01; // 开关SC2
    awk_rc_data.SC[2] = (data[13] >> 2) & 0x01; // 开关SC3
    awk_rc_data.SC[3] = (data[13] >> 3) & 0x01; // 开关SC4

    awk_rc_data.SD[0] = (data[13] >> 4) & 0x01; // 开关SD1
    awk_rc_data.SD[1] = (data[13] >> 5) & 0x01; // 开关SD2
    awk_rc_data.SD[2] = (data[13] >> 6) & 0x01; // 开关SD3
    awk_rc_data.SD[3] = (data[13] >> 7) & 0x01; // 开关SD4
    awk_rc_data.stop = data[15] & 0x01;         // 急停
}

/**
 * @brief          获取奥唯科遥控器数据指针
 * @param[in]      none
 * @retval         遥控器数据
 * @details        返回当前遥控器数据的只读指针，供其他模块读取使用
 */
const awk_rc *get_awk_rc_data_point(void)
{
    return &awk_rc_data;
}
