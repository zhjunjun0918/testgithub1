/********************************** (C) COPYRIGHT *******************************
 * File Name          : app.h
 * Author             : WCH
 * Version            : V1.10
 * Date               : 2018/12/14
 * Description        : oad相关配置定义
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/******************************************************************************/
#ifndef __app_H
#define __app_H

// Task Events
#define APP_IDEL_TIMEOUT_EVT          (1<<0)
#define APP_BLE_MOUSE_DATA_EVT          (1<<1)
#define APP_MODE_CHECK_EVT          (1<<2)
#define APP_LOWPOWER_SEND_PACKET_EVT          (1<<3)
#define APP_SLEEP_EVENT         (1<<4)
#define APP_CHANGE_REPORT_EVT          (1<<5)
#define APP_SLEEP_DELAY_EVT          (1<<6)
#define APP_USB_ENUM_CHECK_EVT      (1<<7)

typedef enum
{
    APP_CON_IDEL = 0,
    APP_CON_PAIRING,
    APP_CON_CONNECTING,
    APP_CON_CONNECTED,
}app_con_status_t;
extern app_con_status_t app_con_status;
#define APP_IDEL_TIMEOUT            (1600*10)

#define MODE_USB    0
#define MODE_BLE    1
#define MODE_2_4G   2

#define report_rate   samping_rate

#define RF_DATA_LED                 CMD_CLASS_KEYBOARD
#define RF_DATA_IAP                 0x92
#define RF_DATA_MANUFACTURER        CMD_MANUFACTURER
#define RF_DATA_SLEEP               0x93
#define RF_DATA_BLE_MANUFACTURER    CMD_BLE_MANUFACTURER

#define ENTER_SLEEP                 0x55
#define EXIT_SLEEP                  0xAA
extern volatile uint8_t  KB_LED_Last_Status;
extern volatile uint8_t  KB_LED_Cur_Status;
extern uint8_t app_taskId;
extern uint8_t work_mode;
extern uint8_t cable_flag;
extern uint8_t mode_switch_flag;
extern app_con_status_t last_app_con_status;
extern uint32_t samping_rate;
extern volatile uint32_t last_rtc_count;
extern uint8_t packet_tx_complete;
extern uint8_t batt ;
extern uint32_t heartbeat_latency;
extern uint8_t heartbeat_complete;
extern uint16_t USBenum_Wait_cnt ;
void app_init(void);
void peripheral_enter_sleep(void);
void mouse_8k_test_process( void );
void app_update_batt_val(uint8_t batt_val, uint8_t is_charge);
void peripheral_pairing_cb(void);
void peripheral_no_bond_cb(void);
void peripheral_connecting_cb(void);
void peripheral_disconnected_cb(void);;
void peripheral_connected_cb(void);
void peripheral_pilot_led_receive(uint8_t led);
void app_switch_samping_rate(uint16_t new_rate, uint8_t is_connected);
void peripheral_enter_Frequency_save(void);
void peripheral_exit_Frequency_save(void);
void peripheral_enter_power_save(void);
void peripheral_exit_power_save(void);
void peripheral_enter_ledoff_save();
void peripheral_exit_ledoff_save();
#endif
