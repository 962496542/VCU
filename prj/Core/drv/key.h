#ifndef KEY_H
#define KEY_H

#include "main.h"
#include "gpio.h"





#define   KEY_UP     0
#define   KEY_DOWN   1
#define   KEY_ERR    2

typedef enum{
    KEY_CHANGE,
    KEY_REMIAMING,
}Key_Flag_T;

typedef struct{
    uint8_t curVal;    //按键当前状态
    uint8_t lastVal;   //上一次按键状态
    uint8_t relVal;    //按键真实状态
    uint32_t lastTimeStamp;  //按键状态开始保持的时间戳
    uint32_t curTimeStamp;  //当前时间戳
    uint32_t remianingTime;  //状态持续时间
    Key_Flag_T flag;
}Key_Status_T;

typedef struct{
	char name[50];
    GPIO_TypeDef * gpioType;
    uint16_t gpioPin;
    uint16_t ShakeOffTime;//消抖时间 ms

}Key_Attribute_T;

typedef struct{
    Key_Attribute_T attr;
    Key_Status_T  keyStatus;
}KEY_T;

typedef struct{
    KEY_T * key_t;
    uint8_t num;
}KEY_Table_T;



void key_init(void);
void key_sacn(void);
uint8_t key_get_val_by_name(char * name);
#endif
