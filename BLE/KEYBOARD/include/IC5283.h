/********************************** (C) COPYRIGHT *******************************
* File Name          : IC5283.h
* Author             : Hikari
* Version            : V1.0
* Date               : 2024/01/18
* Description        : 
*******************************************************************************/

#ifndef __IC5283_H
#define __IC5283_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "CH58x_common.h"

#define LOW_FREQ        60

#define IC5283_REFRESH_EVENT            1<<0

#define LED_DATA             (GPIO_Pin_0)       //B
#define LED_POWER             (GPIO_Pin_6)       //B


#define LED_POWER_ON()         GPIOA_SetBits(LED_POWER)
#define LED_POWER_OFF()        GPIOA_ResetBits(LED_POWER)

#define IC5283_DATA_MASK    0x00924924
#define LED_NUM             114

//#define LED_POWER_25_PERCENT(a)        PWMX_ACTOUT(CH_PWM4, 64, High_Level, ENABLE)   // 无法使用PWM调光
#define IC5283_DATA_NUM     (LED_NUM*3+3)/4*3+10
extern uint32_t IC5283_data[IC5283_DATA_NUM];
extern uint8_t IC5283_taskID;
extern uint8_t charge_full;
extern uint16_t charge_cnt;
extern uint8_t rPWM_DutyBuf[LED_NUM];
extern uint8_t RPWM_Base_Buf[LED_NUM];
extern uint8_t GPWM_Base_Buf[LED_NUM];
extern uint8_t BPWM_Base_Buf[LED_NUM];
extern uint8_t PWR_update ;
extern uint8_t set_flash_flag;
extern uint8_t light_cnt; //常亮计数
extern uint8_t first_led ;
extern uint8_t  led_lvd_flag;
void IC5283_init(void);
void LED_roll_init(void);
void LED_roll_design(void);
void IC5283_send_data(uint8_t *pIn);
void IC5283_cfg_flash(uint8_t count, uint8_t RGB_G, uint8_t RGB_R, uint8_t RGB_B );
void IC5283_set_flash_key(uint8_t idx);
void LED_breath_init(void);
void IC5283_low_power_blink_refresh(void);
void LED_breath_design(void);
extern uint8_t fLED_LVD;
#ifdef __cplusplus
}
#endif

#endif
