#include "can_opt.h"
#include "drvPwm.h"
#include "drvUart.h"
#include "Flash.h"
#include "remote_control.h"

#define  CAN_OPT_ID  (0x51)
#define  VCU_ID  (0x52)


typedef enum {
    NO_ERR = 0,
    ERR
}CAN_REPLY_STATUS;


CANMsg recvMsg[256] = {0};
VCU_OPT_T opt;
extern CHASSIS_DEV_T chassisDev;
void dataToVcuOpt(uint8_t *data, uint32_t len, VCU_OPT_T * opt)
{
    int pos = 0;
    opt->carType = (VCU_CAR_TYPE_T)data[pos++];
    opt->inputDev = (VCU_INPUT_DEV_T)data[pos++];
    for (size_t i = 0; i < PINCB_MAX_NUM; i++)
    {
        opt->pinType[i] = (VCU_PIN_TYPE_T)data[pos++];
    }

    for (size_t i = 0; i < UART_MAX_NUM; i++)
    {
        opt->uartOpt[i].enableStatus = data[pos++];
        opt->uartOpt[i].baudRate = (uint32_t)((data[pos]<<24) | (data[pos + 1]<<16) | (data[pos + 2]<<8) |(data[pos + 3]));
        pos += 4;
        opt->uartOpt[i].databit =  data[pos++];
        opt->uartOpt[i].stopbit =  data[pos++];
        opt->uartOpt[i].paritybit =  data[pos++];
        opt->uartOpt[i].appbit =  data[pos++];
    }
    for (size_t i = 0; i < MOTOR_MAX_NUM; i++)
    {
        opt->motorOpt[i].enableStatus = data[pos++];
        opt->motorOpt[i].type = data[pos++];
        opt->motorOpt[i].ch = data[pos++];
        opt->motorOpt[i].attr = (uint16_t)(data[pos]<<8 | data[pos+1]);
        pos += 2;

        opt->motorOpt[i].max = (short)(data[pos]<<8 | data[pos+1]);
        pos += 2;

        opt->motorOpt[i].min = (short)(data[pos]<<8 | data[pos+1]);
        pos += 2;
    }
    
    for (size_t i = 0; i < 4; i++)
    {
        opt->rcOpt.chTypeOpt[i] = data[pos++];
    }
    opt->rcOpt.chMaxOpt    =  (short)(data[pos]<<8 | data[pos+1]);
    pos += 2;

    opt->rcOpt.chMinOpt    = (short)(data[pos]<<8 | data[pos+1]);
    pos += 2;

    opt->rcOpt.ch1MaxOpt    =  (short)(data[pos]<<8 | data[pos + 1]);
    pos += 2;
    opt->rcOpt.ch1MinOpt    = (short)(data[pos]<<8 | data[pos + 1]);
    pos += 2;

    for (size_t i = 0; i < 4; i++)
    {
        opt->rcOpt.swTypeOpt[i] = data[pos++];
    }        

    opt->rcOpt.swUpOpt    =  (short)(data[pos]<<8 | data[pos+1]);
    pos += 2;

    opt->rcOpt.swMidOpt    = (short)(data[pos]<<8 | data[pos+1]);
    pos += 2;

    opt->rcOpt.swDownOpt    =  (short)(data[pos]<<8 | data[pos+1]);
    pos += 2;

    for (size_t i = 0; i < 2; i++)
    {
        opt->rcOpt.varTypeOpt[i] = data[pos++];
    }         
    opt->rcOpt.varMaxOpt    =  (short)(data[pos]<<8 | data[pos+1]);
    pos += 2;

    opt->rcOpt.varMinOpt    =  (short)(data[pos]<<8 | data[pos+1]);
    pos += 2;  
    
    for (size_t i = 0; i < PIN_PWM_NUM; i++)
    {
        opt->pwmOpt[i].enableStatus = data[pos++];
        opt->pwmOpt[i].freq = (uint32_t)((data[pos]<<24) | (data[pos + 1]<<16) | (data[pos + 2]<<8) |(data[pos + 3]));
        pos += 4;
        opt->pwmOpt[i].max = data[pos++];
        opt->pwmOpt[i].min = data[pos++];
    } 
}

uint32_t vcuOptToData(const VCU_OPT_T *opt, uint8_t *data) 
{  
    uint32_t current_pos = 0;  
  
  
    // 写入carType和inputDev  
    data[current_pos++] = (uint8_t)opt->carType;  
    data[current_pos++] = (uint8_t)opt->inputDev;  
  
    // 写入pinType  
    memcpy(data + current_pos, opt->pinType, sizeof(opt->pinType));  
    current_pos += PINCB_MAX_NUM;  
  
    // 写入UART配置  
    for (size_t i = 0; i < UART_MAX_NUM; i++) {  
        data[current_pos++] = opt->uartOpt[i].enableStatus;  
        uint32_t baudRate = opt->uartOpt[i].baudRate;  
        data[current_pos++] = (uint8_t)(baudRate >> 24);  
        data[current_pos++] = (uint8_t)(baudRate >> 16);  
        data[current_pos++] = (uint8_t)(baudRate >> 8);  
        data[current_pos++] = (uint8_t)baudRate;  
        data[current_pos++] = opt->uartOpt[i].databit;  
        data[current_pos++] = opt->uartOpt[i].stopbit;  
        data[current_pos++] = opt->uartOpt[i].paritybit;  
        data[current_pos++] = opt->uartOpt[i].appbit;  
    }  
  
    // 写入MOTOR配置  
    for (size_t i = 0; i < MOTOR_MAX_NUM; i++) {  
        data[current_pos++] = opt->motorOpt[i].enableStatus;  
        data[current_pos++] = opt->motorOpt[i].type;  
        data[current_pos++] = opt->motorOpt[i].ch;  
        uint16_t attr = (uint16_t)(opt->motorOpt[i].attr);  
        data[current_pos++] = (uint8_t)(attr >> 8);  
        data[current_pos++] = (uint8_t)attr;  
        int16_t max = (int16_t)opt->motorOpt[i].max;  
        data[current_pos++] = (uint8_t)(max >> 8);  
        data[current_pos++] = (uint8_t)max;  
        int16_t min = (int16_t)opt->motorOpt[i].min;  
        data[current_pos++] = (uint8_t)(min >> 8);  
        data[current_pos++] = (uint8_t)min;  
    }  
  
    // 写入RC控制选项  
    for (size_t i = 0; i < 4; i++) {  
        data[current_pos++] = opt->rcOpt.chTypeOpt[i];  
    }  
    int16_t chMaxOpt = (int16_t)opt->rcOpt.chMaxOpt;  
    data[current_pos++] = (uint8_t)(chMaxOpt >> 8);  
    data[current_pos++] = (uint8_t)chMaxOpt;  
    int16_t chMinOpt = (int16_t)opt->rcOpt.chMinOpt;  
    data[current_pos++] = (uint8_t)(chMinOpt >> 8);  
    data[current_pos++] = (uint8_t)chMinOpt;  

    chMaxOpt = (int16_t)opt->rcOpt.ch1MaxOpt;  
    data[current_pos++] = (uint8_t)(chMaxOpt >> 8);  
    data[current_pos++] = (uint8_t)chMaxOpt;  
    chMinOpt = (int16_t)opt->rcOpt.ch1MinOpt;  
    data[current_pos++] = (uint8_t)(chMinOpt >> 8);  
    data[current_pos++] = (uint8_t)chMinOpt;   

    for (size_t i = 0; i < 4; i++) {  
        data[current_pos++] = opt->rcOpt.swTypeOpt[i];  
    }  
    int16_t swUpOpt = (int16_t)opt->rcOpt.swUpOpt;  
    data[current_pos++] = (uint8_t)(swUpOpt >> 8);  
    data[current_pos++] = (uint8_t)swUpOpt;  
    int16_t swMidOpt = (int16_t)opt->rcOpt.swMidOpt;  
    data[current_pos++] = (uint8_t)(swMidOpt >> 8);  
    data[current_pos++] = (uint8_t)swMidOpt;  
    int16_t swDownOpt = (int16_t)opt->rcOpt.swDownOpt;  
    data[current_pos++] = (uint8_t)(swDownOpt >> 8);  
    data[current_pos++] = (uint8_t)swDownOpt;  
  
    for (size_t i = 0; i < 2; i++) {  
        data[current_pos++] = opt->rcOpt.varTypeOpt[i];  
    }  
    int16_t varMaxOpt = (int16_t)opt->rcOpt.varMaxOpt;  
    data[current_pos++] = (uint8_t)(varMaxOpt >> 8);  
    data[current_pos++] = (uint8_t)varMaxOpt;  
    int16_t varMinOpt = (int16_t)opt->rcOpt.varMinOpt;  
    data[current_pos++] = (uint8_t)(varMinOpt >> 8);  
    data[current_pos++] = (uint8_t)varMinOpt;  

    for (size_t i = 0; i < PIN_PWM_NUM; i++)
    {
        data[current_pos++] = opt->pwmOpt[i].enableStatus;
        uint32_t freq = opt->pwmOpt[i].freq; 
        data[current_pos++] = (uint8_t)(freq >> 24);  
        data[current_pos++] = (uint8_t)(freq >> 16);  
        data[current_pos++] = (uint8_t)(freq >> 8);  
        data[current_pos++] = (uint8_t)freq;  
        data[current_pos++] = opt->pwmOpt[i].max;   
        data[current_pos++] = opt->pwmOpt[i].min;  
    }   
    return current_pos;
}

void vcuFbGet(VCU_FB_T *fb) 
{
    memset(fb, 0, sizeof(VCU_FB_T));
    for (size_t i = 0; i < 4; i++)
    {
        fb->ch[i] = get_remote_control_point()->raw.ch[i];
    }
    for (size_t i = 0; i < 4; i++)
    {
        fb->sw[i] = get_remote_control_point()->raw.s[i];
    }    
    for (size_t i = 0; i < 2; i++)
    {
        fb->var[i] = get_remote_control_point()->raw.var[i];
    }      
    fb->thro_set = chassisDev.thro;
    fb->turn_set = chassisDev.angle;
    fb->break_set = chassisDev.brake;
}

uint32_t vcuFbToData(VCU_FB_T *fb, uint8_t * data)
{
    uint32_t pos = 0;      
    data[pos++] = fb->turn_set >> 8;
    data[pos++] = fb->turn_set;

    data[pos++] = fb->thro_set >> 8;
    data[pos++] = fb->thro_set;

    data[pos++] = fb->break_set >> 8;
    data[pos++] = fb->break_set;    

    data[pos++] = fb->turn_fb >> 8;
    data[pos++] = fb->turn_fb;  

    data[pos++] = fb->thro_fb >> 8;
    data[pos++] = fb->thro_fb;    

    data[pos++] = fb->break_fb >> 8;
    data[pos++] = fb->break_fb;   

    data[pos++] = fb->bms_info;

    for (size_t i = 0; i < 4; i++)
    {
        data[pos++] = fb->ch[i] >> 8;
        data[pos++] = fb->ch[i];         
    }
    for (size_t i = 0; i < 4; i++)
    {
        data[pos++] = fb->sw[i] >> 8;
        data[pos++] = fb->sw[i];         
    }    
    for (size_t i = 0; i < 2; i++)
    {   
        data[pos++] = fb->var[i] >> 8;
        data[pos++] = fb->var[i];   
    }   
    return pos;
} 

void manager_data_mem(CANMsg * msg)
{
    if(msg->dataSize == 0 || (msg->dataSize < msg->totalNum * 6))
    {  
        if(msg->dataSize == 0)
        {
            msg->dataSize = msg->totalNum * 6;
        }
        else if(msg->dataSize < msg->totalNum * 6)
        {
            msg->dataSize = msg->totalNum * 6;
            free(msg->data);
        }
            
        msg->data = (uint8_t *)malloc(msg->dataSize);
        
    }
}

void can_opt_msg_send(uint8_t canIndex, uint8_t cmd, uint8_t * data, uint8_t len)
{
    uint8_t totalNum = (len)/6 + 1;

    uint8_t temp[8], cpLen;
    temp[0] = cmd;
    for (size_t i = 0; i < totalNum; i++)
    {
        temp[1] = i;
        if(i == 0)
        {
            temp[2] = totalNum;
            if(len > 5)
                cpLen = 5;
            else
                cpLen = len;
            len -= cpLen;
            memcpy(&temp[3], &data[0], cpLen);
        }
        else
        {
            temp[2] = totalNum;
            if(len > 6)
                cpLen = 6;
            else
                cpLen = len;
            len -= cpLen;            
            memcpy(&temp[2], &data[5 + (i-1)*6], cpLen);
        }
        can_msg_send_std(canIndex, CAN_OPT_ID, temp);
    }
}

void setVcuOpt(VCU_OPT_T *opt)
{
    uartInitByOpt(opt);
    setMotorByOpt(opt);
    pwmInitByOpt(opt);//必须在电机初始化后
    rcInitByOpt(opt);
}

void can_msg_recvcallback(uint8_t canIndex,  uint32_t canId, uint8_t * msg)
{
    uint8_t cmd;
    uint8_t packId;
    cmd = msg[0];
    packId = msg[1];
    uint8_t data[512];
    uint32_t len;
    VCU_FB_T vcuFb;
    if(packId == 0)
    {
        recvMsg[cmd].totalNum = msg[2];
        manager_data_mem(&recvMsg[cmd]);
//         if(recvMsg[cmd].dataSize == 0 || (recvMsg[cmd].dataSize < recvMsg[cmd].totalNum * 6))
//         {  
//             if(recvMsg[cmd].dataSize <recvMsg[cmd].totalNum * 6 && recvMsg[cmd].dataSize != 0)
//             {
//                 recvMsg[cmd].dataSize = recvMsg[cmd].totalNum * 6;
//                 free(recvMsg[cmd].data);	
//             }
								
// //            
//             recvMsg[cmd].data = (uint8_t *)malloc(recvMsg[cmd].dataSize);      
//         }
        memcpy(recvMsg[cmd].data, &msg[3], 5);
        recvMsg[cmd].getCnt++;
    }
    else    
    {
        memcpy(&recvMsg[cmd].data[5 +(packId - 1)*6], &msg[2], 6);
        recvMsg[cmd].getCnt++;            
    }    
    for (size_t i = 0; i < 256; i++)
    {
        if(recvMsg[i].totalNum != 0 && recvMsg[i].getCnt == recvMsg[i].totalNum)
        {
            recvMsg[i].totalNum = 0;
            recvMsg[i].getCnt = 0;
            switch (i)
            {
            case CMD_SET_VCU_OPT:
                dataToVcuOpt(recvMsg[i].data, recvMsg[i].dataSize, &opt);
                len = 0;
                setVcuOpt(&opt);
                break;

            case CMD_GET_VCU_OPT:
                len = vcuOptToData(&opt, data);
                break;                

            case CMD_SAVE_VCU_OPT:
                dataToVcuOpt(recvMsg[i].data, recvMsg[i].dataSize, &opt);
                len = 0;
                setVcuOpt(&opt);
                vcuOptToData(&opt, data); 
                Flash_Write((uint32_t *)data,sizeof(VCU_OPT_T)/4 + 1);
                break; 

            case CMD_FEEDBACK:
                vcuFbGet(&vcuFb);
                len = vcuFbToData(&vcuFb, data);
                break;             
            
            default:
                break;
            }
            can_opt_msg_send(canIndex, i, data, len);
            
        }
    }

}



void can_opt_msg_init()
{

    addCanRecvCallback(CAN1_INDEX,VCU_ID,can_msg_recvcallback);
}


