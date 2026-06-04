/**
 * 工具函数
 * setBit   置1函数 ,将参数第x位置1
 * clearBit 置0函数 ,将参数第x位置0
 * toggleBit 翻转函数,将参数第x位01翻转
 */
#ifndef UNTITLED1_BSP_TOOLS_H
#define UNTITLED1_BSP_TOOLS_H
#include "main.h"

void tools_setBit_8bit(uint8_t* value, uint8_t bit_pos);
void tools_clearBit_8bit(uint8_t* value, uint8_t bit_pos);
void tools_toggleBit_8bit(uint8_t* value, uint8_t bit_pos);

void tools_setBit_16bit(uint16_t* value, uint8_t bit_pos);
void tools_clearBit_16bit(uint16_t* value, uint8_t bit_pos);
void tools_toggleBit_16bit(uint16_t* value, uint8_t bit_pos);

void tools_setBit(uint32_t* value, uint8_t bit_pos);	// 置1
void tools_clearBit(uint32_t* value, uint8_t bit_pos);// 置0
void tools_toggleBit(uint32_t* value, uint8_t bit_pos);// 翻转
uint32_t tools_extractBits1to32(const uint32_t* value, const uint8_t start, const uint8_t end);// 二进制截取
uint8_t tools_getBit(uint32_t value, uint8_t bit_pos);


#endif //UNTITLED1_BSP_TOOLS_H
