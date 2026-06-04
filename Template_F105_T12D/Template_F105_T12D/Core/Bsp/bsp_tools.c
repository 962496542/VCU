#include "bsp_tools.h"

#define IS_GPIO_BIT(BIT) (((uint8_t)BIT >= 1) && ((uint8_t)BIT <= 16))

void tools_setBit_8bit(uint8_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
//	if (bit_pos < 1 || bit_pos > 16) return; // 简单边界检查
	(*value) = (*value) | (1U << (bit_pos - 1)); // 使用|运算符置1
	return;
}

/**
 * 将指定位置0（设为低电平）
 * @param value 原始16位无符号整数
 * @param bit_pos 位位置，范围1-16
 * @return 修改后的值
 */
void tools_clearBit_8bit(uint8_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
	(*value) = (*value) & ~(1U << (bit_pos - 1)); // 使用&运算符置0
}

void tools_toggleBit_8bit(uint8_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
	(*value) = (*value) ^ (1U << (bit_pos - 1)); // 使用^运算符翻转
}



/**
 * 将指定位置1（设为高电平）
 * @param value 原始16位无符号整数
 * @param bit_pos 位位置，范围1-16（1表示最低位，16表示最高位）
 * @return 修改后的值
 */
void tools_setBit_16bit(uint16_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
//	if (bit_pos < 1 || bit_pos > 16) return; // 简单边界检查
	(*value) = (*value) | (1U << (bit_pos - 1)); // 使用|运算符置1
	return;
}

/**
 * 将指定位置0（设为低电平）
 * @param value 原始16位无符号整数
 * @param bit_pos 位位置，范围1-16
 * @return 修改后的值
 */
void tools_clearBit_16bit(uint16_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
	(*value) = (*value) & ~(1U << (bit_pos - 1)); // 使用&运算符置0
}

/**
 * 读取32位无符号整数中指定位的值
 * 位编号从1开始，1表示最低位（LSB），16表示最高位（MSB）
 * 例如：getBit(value, 5) 读取第5位的值
 * @param value 原始32位无符号整数
 * @param bit_pos 位位置，范围1-32
 * @return 指定位的值，0或1
 */
uint8_t tools_getBit_16bit(uint16_t value, uint8_t bit_pos) {
    if (bit_pos < 1 || bit_pos > 16) return 0; // 简单边界检查
    return (value >> (bit_pos - 1)) & 0x01;    // 右移到最低位，与1进行与操作
}























/**
 * 将指定位置1（设为高电平）
 * @param value 原始16位无符号整数
 * @param bit_pos 位位置，范围1-16（1表示最低位，16表示最高位）
 * @return 修改后的值
 */
void tools_setBit(uint32_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
//	if (bit_pos < 1 || bit_pos > 16) return; // 简单边界检查
	(*value) = (*value) | (1U << (bit_pos - 1)); // 使用|运算符置1
	return;
}

/**
 * 将指定位置0（设为低电平）
 * @param value 原始16位无符号整数
 * @param bit_pos 位位置，范围1-16
 * @return 修改后的值
 */
void tools_clearBit(uint32_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
	(*value) = (*value) & ~(1U << (bit_pos - 1)); // 使用&运算符置0
}

/**
 * 读取32位无符号整数中指定位的值
 * 位编号从1开始，1表示最低位（LSB），16表示最高位（MSB）
 * 例如：getBit(value, 5) 读取第5位的值
 * @param value 原始32位无符号整数
 * @param bit_pos 位位置，范围1-32
 * @return 指定位的值，0或1
 */
uint8_t tools_getBit(uint32_t value, uint8_t bit_pos) {
    if (bit_pos < 1 || bit_pos > 32) return 0; // 简单边界检查
    return (value >> (bit_pos - 1)) & 0x01;    // 右移到最低位，与1进行与操作
}





/**
 * 翻转指定位（异或操作）
 * @param value 原始16位无符号整数
 * @param bit_pos 位位置，范围1-16
 * @return 修改后的值
 */
void tools_toggleBit(uint32_t* value, uint8_t bit_pos) {
	assert_param(IS_GPIO_BIT(bit_pos));	// 范围检查
	(*value) = (*value) ^ (1U << (bit_pos - 1)); // 使用^运算符翻转
}



/**
 * 提取一个16位无符号整数中从第start位到第end位（包含）的值
 * 位编号从1开始，1表示最低位（LSB），16表示最高位（MSB）
 * 例如：extractBits1to16(value, 5, 12) 提取第5位到第12位（共8位）
 * @param value 原始16位无符号整数
 * @param start 起始位（1-16）
 * @param end 结束位（1-16，且 >= start）
 * @return 提取出的位段，位于返回值的最低部分
 */
uint16_t tools_extractBits1to16(const uint16_t* value, const uint8_t start, const uint8_t end) {
    // 参数检查
    if (start < 1 || end > 16 || start > end) {
        return 0; // 简单错误处理，可根据实际需求调整
    }
    const uint8_t start0 = start - 1;          // 转换为内部0起始索引
    const uint8_t len = end - start + 1;       // 要提取的位数
    uint16_t mask;
    if (len == 16) {
        mask = 0xFFFF;                  // 所有位均为1
    } else {
        mask = ((uint16_t)1 << len) - 1; // 低len位为1的掩码
    }
    printf("mask: %x\n",mask);
    return ((*value) >> start0) & mask;
}

/**
 * 读取16位无符号整数中指定位的值
 * 位编号从1开始，1表示最低位（LSB），16表示最高位（MSB）
 * 例如：getBit(value, 5) 读取第5位的值
 * @param value 原始16位无符号整数
 * @param bit_pos 位位置，范围1-16
 * @return 指定位的值，0或1
 */
//uint8_t tools_getBit(uint32_t value, uint8_t bit_pos) {
//    if (bit_pos < 1 || bit_pos > 16) return 0; // 简单边界检查
//    return (value >> (bit_pos - 1)) & 0x01;    // 右移到最低位，与1进行与操作
//}
