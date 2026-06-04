#include "bsp_brt_distance.h"
// 存储距离数据 dictance_fb[0]左前，dictance_fb[1]左后，dictance_fb[2]右前，dictance_fb[3]右后
float dictance_fb[2] = {0};


// 获取当前距离 在CAN_reveive中调用
void brt_dictance_feedback_05(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
	uint32_t dis_temp = 0;
	// 判断canId
	dis_temp = (data[6] << 24) | (data[5] << 16) | (data[4] << 8) | (data[3]);
	dictance_fb[0] = dis_temp * 0.015625f; // 单位mm
	if (dictance_fb[0] > 3000)
		dictance_fb[0] = 0; // 防止过界
}

// 获取距离数据数据指针
const float *get_distance_point(void)
{
	return dictance_fb;
}