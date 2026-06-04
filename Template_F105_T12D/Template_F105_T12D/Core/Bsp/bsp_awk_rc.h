#ifndef BSP_AWK_RC_H
#define BSP_AWK_RC_H
#include "main.h"

// Your code here
typedef struct
{
    uint16_t left_stick_x;  // 左摇杆X轴
    uint16_t left_stick_y;  // 左摇杆Y轴
    uint16_t right_stick_x; // 右摇杆X轴
    uint16_t right_stick_y; // 右摇杆Y轴
    uint8_t SA[4];          // SA按钮状态
    uint8_t SB[4];          // SB按钮状态
    uint8_t SC[4];          // SC按钮状态
    uint8_t SD[4];          // SD按钮状态
    uint8_t stop;           // 急停按钮状态
}awk_rc;

void awk_rc_dataParser(volatile const uint8_t *data);	// awk遥控器数据解析
const awk_rc *get_awk_rc_data_point(void);					  // 获取遥控器数据指针

#endif // BSP_AWK_RC_H