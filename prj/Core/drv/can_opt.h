#ifndef CAN_OPT_H_
#define CAN_OPT_H_

#include "can_msg_task.h"

#define   UART_MAX_NUM  (3)
#define   PINCB_MAX_NUM  (6)
#define   MOTOR_MAX_NUM  (9)
#define   PIN_PWM_NUM  (4)


#define  CMD_SET_VCU_OPT        (0x1)
#define  CMD_GET_VCU_OPT        (0x2)  
#define  CMD_SAVE_VCU_OPT       (0x3) 
#define  CMD_FEEDBACK           (0x4)

#define  CMD_TEST_CHASSIS      (0x5)
#define  CMD_TEST_CAN_SW       (0x6)

typedef enum
{
    OEN_TURN_OEN_DRIVE = 0,
    OEN_TURN_TWO_DRIVE,
    TWO_TURN_OEN_DRIVE,
    TWO_TURN_TOW_DRIVE,
    ARTICULATED_TURN,
    OEN_TURN_THREE_DRIVE,
    FOUR_DRIVE,
    FOUR_TURN_FOUR_DRIVE,

}VCU_CAR_TYPE_T;

typedef enum
{
    REMOTE_CONTROL = 0,   //遥控

}VCU_INPUT_DEV_T;

typedef enum
{
    UART1_TYPE = 0,
    UART2_TYPE,
    UART3_TYPE,
    PWM1_TYPE,
    PWM2_TYPE,
    PWM3_TYPE,
    PWM4_TYPE,
    PWM5_TYPE,
    NONE_TYPE,
}VCU_PIN_TYPE_T;

typedef struct
{
    uint8_t  enableStatus;
    uint8_t  index;
    uint32_t  baudRate;
    uint8_t  databit;
    uint8_t  stopbit;
    uint8_t  paritybit;
    uint8_t  appbit;
}VCU_UART_OPT;


typedef enum
{
    PWM_MOTOR = 0,
    HG_DRV,
    GL_TURN,
    GL_BREAK,
    TEEMO_BREAK,
}Motor_CH_T;


typedef struct
{
    uint8_t  enableStatus;  //是否使能
    uint8_t  type;          //can或者pwm
    uint8_t  ch;            //can通道或者pwm通道
    uint16_t  attr;  //pwm频率/canid
    short  max;
    short  min;
}VCU_MOTOR_OPT;

typedef struct
{
    uint8_t   chTypeOpt[4];
    uint8_t   swTypeOpt[4];
    uint8_t   varTypeOpt[2];
    short  chMaxOpt;
    short  chMinOpt;
    short  ch1MaxOpt;
    short  ch1MinOpt;    
    short  varMaxOpt;
    short  varMinOpt;    
    short  swUpOpt;
    short  swMidOpt;    
    short  swDownOpt;       
}VCU_RC_OPT;

typedef struct
{
    uint8_t  enableStatus;
    uint32_t  freq;   
    uint8_t   max;
    uint8_t   min;
}VCU_PWM_OPT;

typedef struct
{
    VCU_CAR_TYPE_T  carType;
    VCU_INPUT_DEV_T  inputDev;
    VCU_PIN_TYPE_T  pinType[PINCB_MAX_NUM];
    uint8_t  pinCbIndex[PINCB_MAX_NUM];
    VCU_UART_OPT uartOpt[UART_MAX_NUM];
    VCU_MOTOR_OPT motorOpt[MOTOR_MAX_NUM];
    VCU_RC_OPT rcOpt;
    VCU_PWM_OPT pwmOpt[PIN_PWM_NUM];
}VCU_OPT_T;

typedef struct 
{
    uint16_t totalNum;
    uint16_t getCnt;
    uint8_t * data;
    uint16_t dataSize;
}CANMsg;

typedef struct
{
    int16_t  turn_set;
    int16_t  thro_set;
    int16_t  break_set;
    int16_t  turn_fb;
    int16_t  thro_fb;
    int16_t  break_fb;
    uint8_t  bms_info;    
    int16_t  ch[4];
    int16_t  sw[4];
    int16_t  var[2];
}VCU_FB_T;

extern void can_opt_msg_init(void);
extern void dataToVcuOpt(uint8_t *data, uint32_t len, VCU_OPT_T * opt);
extern void setVcuOpt(VCU_OPT_T *opt);
#endif
