/********************************** (C) COPYRIGHT *******************************
* File Name          : keyboard.h
* Author             : Hikari
* Version            : V1.0
* Date               : 2024/01/18
* Description        : 
*******************************************************************************/

#ifndef __keyboard_H
#define __keyboard_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "CH58x_common.h"

#define KEYBOARD_VBAT_INFO_EVENT            1<<2
// 电池电量采集间隔
#define GET_VBAT_INFO_INTERVAL            1600*10

#define NUM_MASK           (1<<0)       //B
#define CAP_MASK           (1<<1)       //B
#define SCR_MASK           (1<<2)       //B

#define LED_NUML                (GPIO_Pin_21)       //B
#define LED_CAP                (GPIO_Pin_23)       //B
#define LED_SCR                (GPIO_Pin_20)       //B

#define LED_NUML_ON()           (GPIOB_SetBits(LED_NUML))       //B
#define LED_NUML_OFF()          (GPIOB_ResetBits(LED_NUML))       //B
#define LED_CAP_ON()           (GPIOB_SetBits(LED_CAP))       //B
#define LED_CAP_OFF()          (GPIOB_ResetBits(LED_CAP))       //B
#define LED_SCR_OFF()           (GPIOB_SetBits(LED_SCR))       //B
#define LED_SCR_ON()          (GPIOB_ResetBits(LED_SCR))       //B

#define VBAT_ADC_PIN                 (GPIO_Pin_2)       //A
#define VBAT_ADC_CHANNAL             (7)       //B
uint8_t keyboard_get_batt_info(void);
void keyboard_init(void);
void keyboard_disconnected(void);
void keyboard_pilot_led_receive(uint8_t led);
void keyboard_fn_press(uint8_t key);
void keyboard_ctrl_press(uint8_t key);
void keyboard_fn_release(uint8_t key);
void keyboard_fn_press_timeout(uint8_t key);
void keyboard_ctrl_release(uint8_t key);
extern void RF_ReStart( void );
extern void access_weakup( void );
extern void access_enter_deep_sleep( void );
extern void access_enter_idel_sleep( void );
extern uint8_t trans_send_data( uint8_t *pData, uint8_t len );
extern uint8_t keyboard_taskID;
extern uint8_t last_peer_mac[6];
extern uint8_t last_device_id;
extern uint8_t LED_MASK;
#define CTL_MODE_BLE_1          0x31
#define CTL_MODE_BLE_2          0x32
#define CTL_MODE_BLE_3          0x33
#define CTL_MODE_BLE_4          0x34
#define CTL_MODE_BLE_5          0x35

extern uint8_t keyboard_lock;

extern void access_ctl_process( uint8_t ctl_type );
extern void access_pairing_process( uint8_t ctl_type );
#ifdef __cplusplus
}
#endif

#endif
