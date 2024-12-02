#include "key.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdlib.h>
#include <string.h>

Key_Attribute_T key_attr_t[]={
    {"front_edge_key",       GPIOA,    GPIO_PIN_6,    20},  //前触边
    {"rear_edge_key",        GPIOA,    GPIO_PIN_7,    20},   //后触边
    {"auto_driving_key_1",   GPIOA,    GPIO_PIN_4,   20},  //自动驾驶按键1
    {"auto_driving_key_2",   GPIOA,    GPIO_PIN_5,   20},      
};

KEY_Table_T key_table;


void key_init(void)
{
    key_table.num = sizeof(key_attr_t)/sizeof(key_attr_t[0]);
    key_table.key_t = (KEY_T* )malloc(key_table.num*sizeof(KEY_T));//分配内存

    //GPIO初始化
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    for (int i = 0; i < key_table.num; i++)
    {
        if(key_table.key_t[i].attr.gpioType == GPIOA) //后续可添加其他
        {
            __HAL_RCC_GPIOA_CLK_ENABLE();
        }
        GPIO_InitStruct.Pin = key_table.key_t[i].attr.gpioPin;
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        HAL_GPIO_Init(key_table.key_t[i].attr.gpioType, &GPIO_InitStruct);
    }
}

void key_sacn(void)
{
    for (int i = 0; i < key_table.num; i++)
    {
        key_table.key_t[i].keyStatus.curVal = HAL_GPIO_ReadPin(key_table.key_t[i].attr.gpioType, key_table.key_t[i].attr.gpioPin);
        if(key_table.key_t[i].keyStatus.curVal == key_table.key_t[i].keyStatus.lastVal)
        {
            if(key_table.key_t[i].keyStatus.flag == KEY_CHANGE)
            {
                key_table.key_t[i].keyStatus.flag = KEY_REMIAMING;
                key_table.key_t[i].keyStatus.lastTimeStamp = xTaskGetTickCount();
            }
            key_table.key_t[i].keyStatus.curTimeStamp = xTaskGetTickCount(); //若一个tick不是1ms需要特殊处理
            if(key_table.key_t[i].keyStatus.curTimeStamp - key_table.key_t[i].keyStatus.lastTimeStamp > key_table.key_t[i].attr.ShakeOffTime)
            {
                if(key_table.key_t[i].keyStatus.curVal)
                    key_table.key_t[i].keyStatus.relVal = KEY_DOWN;
                else
                    key_table.key_t[i].keyStatus.relVal = KEY_UP;
            }
        }
        else
        {
            key_table.key_t[i].keyStatus.flag = KEY_CHANGE;
            key_table.key_t[i].keyStatus.lastVal = key_table.key_t[i].keyStatus.curVal;
            key_table.key_t[i].keyStatus.lastTimeStamp = xTaskGetTickCount();
            
        }

    }    
}

uint8_t key_get_val(uint8_t index)
{
    if(index < key_table.num)
    return key_table.key_t[index].keyStatus.relVal;
    
    return KEY_ERR;
}

uint8_t key_get_val_by_name(char * name)
{
    for (int i = 0; i < key_table.num; i++)
    {
        if(0 == strcmp(key_table.key_t[i].attr.name, name))
        {
            return key_get_val(i);
        }
    } 
    return  KEY_ERR;
}

