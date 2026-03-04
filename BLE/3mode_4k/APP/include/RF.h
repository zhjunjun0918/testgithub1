/********************************** (C) COPYRIGHT *******************************
* File Name          : rf_test.h
* Author             : WCH
* Version            : V1.0
* Date               : 2022/03/10
* Description        :
*******************************************************************************/

#ifndef __RF_TEST_H
#define __RF_TEST_H

#ifdef __cplusplus
extern "C"
{
#endif
#include "wchrf.h"

#define  DEVICE_KEYBOARD                  0
#define  DEVICE_MOUSE                     1

#define  DEVICE_KEYBOARD_TYPE                  1
#define  DEVICE_MOUSE_TYPE                     2

#define RF_START_BOUND_EVENT     (1<<0)
#define RF_SLEEP_EVENT         (1<<1)

#define RF_RECV_PROCESS_EVENT         (1<<3)
#define RF_REPORT_DISCONNECT_EVENT         (1<<4)
#define RF_POWER_CHECK_EVENT         (1<<5)
#define RF_POLL_DATA_EVENT         (1<<6)

#define RF_IDEL_EVENT         (1<<11)

#define RF_TEST_DATA_EVENT       (1<<12)
#define RF_TEST_RX_EVENT         (1<<13)
#define RF_TEST_TX_EVENT         (1<<14)

#define  PHY_MODE_PHY_1M        (0<<4)
#define  PHY_MODE_PHY_2M        (1<<4)
#define  PHY_MODE      PHY_MODE_PHY_2M

#define   TX_DATA_MAX_LEN          255
#define   TX_DATA_TEST_TYPE        0xFF
#define   TX_DATA_TEST_LEN         100

//#define   TX_TIM_TX_INTERVAL       (1000)  // Xus

#ifndef TX_TIM_TX_INTERVAL
#if(PHY_MODE  == PHY_MODE_1M )
#define   TX_TIM_TX_INTERVAL       ((8+32+(TX_DATA_TEST_LEN*8)+24)+120)  // Xus
#else
#define   TX_TIM_TX_INTERVAL       ( ((16+32+(TX_DATA_TEST_LEN*8)+24)/2)+50)  // Xus
#endif
#endif

#define   TX_TOAL_COUNT            (1000000/TX_TIM_TX_INTERVAL)  // 1s时间可发送的数量

// 基本数据

typedef enum
{
    RF_CON_IDEL = 0,
    RF_CON_PAIRING,
    RF_CON_CONNECTED,
}RF_con_status_t;


extern RF_DMADESCTypeDef *pDMARxGet;
extern RF_DMADESCTypeDef *pDMATxGet;

extern tmosTaskID rfTaskID;
extern int8_t rssi;
extern int32_t rssi_sum;
extern int32_t rssi_cnt;
extern uint8_t gDeviceId;
extern uint32_t gTxCount;
extern uint32_t samping_rate_recover;


void RF_Init(void);
uint8_t RF_check_con_status(RF_con_status_t status);
uint8_t rf_send_data( uint8_t *pData, uint8_t len);
uint8_t rf_get_txbuf_num( void );

void RF_enter_idel_sleep( void );

void RF_enter_deep_sleep( void );

void RF_weakup( void );
void RF_stop( void );
void RF_ReStart( void );

#ifdef __cplusplus
}
#endif

#endif
