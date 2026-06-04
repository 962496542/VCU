/*************************************************************************************
文件内容：中盛模拟量采集模块,信号读取
日期：2025-08-10
崔书宁
*************************************************************************************/
#include "bsp_zs_adc.h"

zs_adc_feedback zs_adc_fb[CAN_ZS_ADC_NUM] = {0};

// 获取adc反馈数据
void zs_adc_get_feedback(CAN_RxHeaderTypeDef *head, uint8_t *data)
{
    if (head->IDE == CAN_ID_STD)
    {
        for (size_t i = 0; i < CAN_ZS_ADC_NUM; i++)
        {
            if (head->StdId == (CAN_ZS_ADC_CAN_ID + i * 0x02))
            {
                zs_adc_fb[i].adc_ch1 = ((data[0] << 8) | data[1]); // 通道1
                zs_adc_fb[i].adc_ch2 = ((data[2] << 8) | data[3]); // 通道2
                zs_adc_fb[i].adc_ch3 = ((data[4] << 8) | data[5]); // 通道3
                zs_adc_fb[i].adc_ch4 = ((data[6] << 8) | data[7]); // 通道4

                zs_adc_fb[i].adc_ch1 = zs_adc_fb[i].adc_ch1 < 1500 ? 0 : zs_adc_fb[i].adc_ch1 - 1500;
                zs_adc_fb[i].adc_ch2 = zs_adc_fb[i].adc_ch2 < 1500 ? 0 : zs_adc_fb[i].adc_ch2 - 1500;
                zs_adc_fb[i].adc_ch3 = zs_adc_fb[i].adc_ch3 < 1500 ? 0 : zs_adc_fb[i].adc_ch3 - 1500;
                zs_adc_fb[i].adc_ch4 = zs_adc_fb[i].adc_ch4 < 1500 ? 0 : zs_adc_fb[i].adc_ch4 - 1500;
            }
        }
    }
}

// 将获取到的数据转换为百分比
// 输入index 设备编号,ch 通道号
// 返回百分比
float zs_adc_toPercentage(uint8_t index, uint8_t ch)
{
    switch (ch)
    {
    case 1:
        return zs_adc_fb[index].adc_ch1 * (1.0f / (4274 - 1500));
    case 2:
        return zs_adc_fb[index].adc_ch2 * (1.0f / (4274 - 1500));
    case 3:
        return zs_adc_fb[index].adc_ch3 * (1.0f / (4274 - 1500));
    case 4:
        return zs_adc_fb[index].adc_ch4 * (1.0f / (4274 - 1500));
    }
}

/**
 * @brief          获取模拟量采集模块数据指针
 * @param[in]      none
 * @retval         模拟量采集模块
 * @details        返回当前模拟量数据的只读指针，供其他模块读取使用
 */
const zs_adc_feedback *get_zs_adc_data_point(void)
{
    return zs_adc_fb;
}
