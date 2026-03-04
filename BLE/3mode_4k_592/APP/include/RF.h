/********************************** (C) COPYRIGHT *******************************
 * File Name          : rf_phy.h
 * Author             : WCH
 * Version            : V1.0
 * Date               : 2018/11/12
 * Description        :
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

#ifndef CENTRAL_H
#define CENTRAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#define SBP_RF_TEST_EVT    1
#define SBP_RF_RF_TX_EVT            2
#define SBP_RF_RF_RX_EVT           4
#define SBP_RF_RF_TIMEOUT_EVT      1<<4
#define SBP_RF_PAIR_TX_EVT         1<<5
#define SBP_RF_CLEAR_BUF_EVT         1<<6
#define SBP_RF_STORE_EVT         1<<7
#define SBP_RF_DISCONNECT_EVT         1<<8
#define SBP_RF_ENTER_SLEEP_EVT         1<<9

#define LLE_MODE_ORIGINAL_RX       (0x80) //如果配置LLEMODE时加上此宏，则接收第一字节为原始数据（原来为RSSI）

#define SYS2MS(t)                       (FREQ_SYS / 1000 * (t))
#define SYS2US(t)                       (FREQ_SYS / 1000000 * (t))
#define CONFIG_RF_DEBUG_GPIO        0

typedef enum
{
    RF_CON_IDEL = 0,
    RF_CON_PAIRING,
    RF_CON_CONNECTED,
}RF_con_status_t;

typedef struct
{
    uint32_t last_voild_count;
    uint32_t last_rx_count;
    uint16_t con_intval;        //  单位31.25us
    uint16_t con_timeout;       //  单位31.25us
    uint16_t adv_intval;        //  单位625us
    uint8_t  adv_ch_idx;
    uint8_t  last_ch_idx;
    uint8_t  ch_idx;
    uint8_t rx_falg;            // 收到了数据，需要在发送应答之后处理，否则影响发送
    RF_con_status_t  RF_con_status;
    uint8_t  sss;
}RF_state_t;

typedef void (*pfnRFReceiveCB_t)( uint8_t *pData, uint8_t len );
extern RF_state_t RF_state;
extern int8_t rssi;
extern uint8_t con_send_report_flag;
extern uint8_t taskID;
extern volatile uint8_t  gSleepFlag;
extern volatile uint8_t  wait_tx_flag;
extern volatile uint8_t tx_end_flag;
extern void RF_Init(void);
extern void RF_sync(void);
extern uint8_t RF_send_data(uint8_t *pData, uint8_t len);
extern uint8_t RF_set_con_param(uint16_t intval, uint16_t timeout);
extern uint8_t RF_start_pair(uint8_t send_report, uint8_t is_prv_access);
extern uint8_t RF_stop_connect(uint8_t send_terminate);
extern uint8_t RF_stop_pair(void);
extern void RF_receive_cb_register(pfnRFReceiveCB_t cb);
extern uint8_t RF_check_con_status(RF_con_status_t status);

void RF_enter_idel_sleep( void );

void RF_enter_deep_sleep( void );
#ifdef __cplusplus
}
#endif

#endif
