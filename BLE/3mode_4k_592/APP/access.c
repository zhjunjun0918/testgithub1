/********************************** (C) COPYRIGHT *******************************
 * File Name          : access.c
 * Author             : WCH
 * Version            : V1.0
 * Date               : 2020/08/06
 * Description        :
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/******************************************************************************/
/* 头文件包含 */
#include "CONFIG.h"
#include "HAL.h"
#include "access.h"
#include "battservice.h"
#include "hiddev.h"
#include "hidkbd.h"
#include "nvs_flash.h"
#include "app.h"
#include "ota.h"
#include "RF.h"
#include <ch585_usbhs_device.h>
#include "usb.h"
#include <keyscan.h>
#include "keyboard.h"
#include "manu.h"

/*********************************************************************
 * GLOBAL TYPEDEFS
 */

#define SEND_ONE_REPORT_TIMEOUT    4

uint8_t batt_val_percent = 0xFF;
uint8_t last_led_data = 0xFF;

access_state_t access_state;
// Task ID
uint8_t access_taskId = INVALID_TASK_ID;

uint16_t access_ProcessEvent( uint8_t task_id, uint16_t events );

void access_tran_report( uint8_t cmd, uint8_t data );
void access_ctl_process( uint8_t ctl_type );
void access_switch_ble_mode( void );
void access_pairing_mode( void );

/*********************************************************************
 * @fn      access_init
 *
 * @brief   access_init
 *
 * @return  none
 */
void access_init()
{
    access_state.ble_idx = BLE_INDEX_IDEL;
    access_state.pairing_state = FALSE;
    access_state.sleep_en = FALSE;
    access_state.deep_sleep_flag = FALSE;
    access_state.idel_sleep_flag = FALSE;
    access_taskId = TMOS_ProcessEventRegister( access_ProcessEvent );

    HSECFG_Capacitance(nvs_flash_info.capacitance);

    hidEmu_receive_cb_register( access_receive_cb );
    RF_receive_cb_register(access_receive_cb);
//    TMR1_TimerInit( 60000000 );
//    TMR1_ITCfg(ENABLE, TMR0_3_IT_CYC_END);
//    PFIC_EnableIRQ( TMR1_IRQn );

}

/*********************************************************************
 * @fn      USB_sleep
 *
 * @brief   USB_sleep
 *
 * @return  none
 */
__HIGH_CODE
void USB_sleep()
{
    PRINT("USB_sleep\n");
    DelayUs(200);
//    LowPower_Sleep( RB_PWR_RAM96K | RB_PWR_RAM32K | RB_PWR_EXTEND ); //只保留24+2K SRAM 供电
//    DelayUs(1400);
    idel_sleep_flag = 1;
    PWR_PeriphWakeUpCfg( ENABLE, RB_SLP_USB_WAKE, Long_Delay );

    sys_safe_access_enable();
    R8_HFCK_PWR_CTRL |= RB_CLK_XT32M_KEEP;
    sys_safe_access_disable();
    LowPower_Halt();
    if( (USB_SleepStatus & HOST_SET_FEATURE) && (USB_SleepStatus & HOST_SET_SUSPEND) )
    {
        // 说明为自己唤醒
//
//        if( (USB_SleepStatus & HOST_SET_FEATURE) && (USB_SleepStatus & HOST_SET_SUSPEND) )
//        {
//            if((USB_SleepStatus & HOST_WAKEUP_ENABLE))
//            {
//                USB_SleepStatus &= ~HOST_WAKEUP_ENABLE;
//                USB_Wake_up();
//                PRINT("Wake_up!!!\n");
//                USB_READY_FLAG = 1;
//            }
//        }
    }
    else
    {
        // 说明为USB唤醒
        keyscan_exit_sleep();
    }
    tmos_stop_task(access_taskId, ACCESS_SLEEP_EVT);

}

/*********************************************************************
 * @fn      access_ProcessEvent
 *
 * @brief   access Task event processor.
 *
 * @param   task_id  - The TMOS assigned task ID.
 * @param   events - events to process.  This is a bit map and can
 *                   contain more than one event.
 *
 * @return  events not processed
 */
uint16_t access_ProcessEvent( uint8_t task_id, uint16_t events )
{
    if( events & ACCESS_SLEEP_EVT )
    {
        PRINT( "ACCESS_SLEEP_EVT \n" );
        // 深度睡眠，不开广播不连接
        access_state.sleep_en = TRUE;
        access_state.deep_sleep_flag = TRUE;
        tmos_stop_task(access_taskId, ACCESS_IDEL_SLEEP_EVT);
        tmos_stop_task( access_taskId, ACCESS_WAKE_UP_EVT );
        if( (work_mode == MODE_2_4G))
        {
            tmos_stop_task(access_taskId, ACCESS_2_4_RECV_EVT);
            if( access_state.idel_sleep_flag )
            {
                PRINT( "send dis \n" );
                RF_stop_connect(FALSE);
                access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
                access_state.idel_sleep_flag = FALSE;
            }
            if( RF_check_con_status(RF_CON_CONNECTED))
            {
                PRINT( "dis con \n" );
                RF_stop_connect(TRUE);
                access_state.idel_sleep_flag = FALSE;
            }
            else if( RF_check_con_status(RF_CON_PAIRING))
            {
                RF_stop_pair();
            }
        }
        else if((work_mode == MODE_BT) && (access_state.ble_idx > BLE_INDEX_IDEL) && (access_state.ble_idx < BLE_INDEX_MAX))
        {
            uint8_t ble_state;
            GAPRole_GetParameter( GAPROLE_STATE, &ble_state );
            PRINT( "SLEEP_EVT state %x\n", ble_state );
            if( ble_state == GAPROLE_CONNECTED )
            {
                hidEmu_disconnect();
                tmos_start_task(access_taskId, ACCESS_SLEEP_EVT, DISCONNECT_WAIT_REPORT_END_TIMEOUT);
                return (events ^ ACCESS_SLEEP_EVT);
            }
            if( adv_enable_process_flag )
            {
                tmos_start_task(access_taskId, ACCESS_SLEEP_EVT, DISCONNECT_WAIT_REPORT_END_TIMEOUT);
                return (events ^ ACCESS_SLEEP_EVT);
            }
            hidEmu_adv_enable( DISABLE, FALSE );
            access_state.ble_idx = BLE_INDEX_IDEL;
        }
        hidDevBattCB(BATT_LEVEL_NOTI_DISABLED);
//        access_state.idel_sleep_flag = FALSE;
        peripheral_enter_sleep();
        if(key_scan_flag>30)
        {
            key_scan_flag = 0;
            tmos_start_task(access_taskId, ACCESS_SLEEP_EVT, DISCONNECT_WAIT_REPORT_END_TIMEOUT*10);
            return (events ^ ACCESS_SLEEP_EVT);
        }

        tmos_stop_task(keyboard_taskID, KEYBOARD_VBAT_INFO_EVENT);
//        PWR_PeriphWakeUpCfg( DISABLE, RB_SLP_RTC_WAKE, Long_Delay );
        // 8K demo 如果使用sleep睡眠，需要注意时钟会被重新初始化，所有现存任务都将清除，需要重新start
        if(work_mode == MODE_USB)
        {
            USB_sleep();
        }
        else
        {
            if((!batt_val_percent)&&(KEY_CABLE_ST))
            {
                TMR0_Disable();
                R16_PA_INT_EN = 0;
                R16_PB_INT_EN = 0;
                R16_PB_INT_EN |= KEY_CABLE;
            }
//            LowPower_Shutdown(0);
//            SYS_ResetExecute();
        }
        return (events ^ ACCESS_SLEEP_EVT);
    }
    if( events & ACCESS_IDEL_SLEEP_EVT )
    {
        PRINT("S@\n");
        // 进入睡眠 ，ble保持连接
        access_state.sleep_en = TRUE;
        access_state.idel_sleep_flag = TRUE;
        if(work_mode == MODE_2_4G)
        {
            if( RF_check_con_status(RF_CON_CONNECTED))
            {
                RF_stop_connect( FALSE );
                tmos_start_task( access_taskId, ACCESS_2_4_RECV_EVT, 1600 );
            }
            else if( RF_check_con_status(RF_CON_PAIRING))
            {
                RF_stop_pair();
                // 如果没有连接，直接进入休眠
                access_state.idel_sleep_flag = FALSE;
                tmos_set_event( access_taskId, ACCESS_SLEEP_EVT);
            }
//            TMR0_Disable();
        }
        else if((access_state.ble_idx > BLE_INDEX_IDEL) && (access_state.ble_idx < BLE_INDEX_MAX))
        {
            uint8_t ble_state;
            GAPRole_GetParameter( GAPROLE_STATE, &ble_state );
            PRINT( "S@ state %x\n", ble_state );
            if( ble_state == GAPROLE_CONNECTED )
            {
                //正常连接
            }
            else if( ble_state == GAPROLE_ADVERTISING )
            {
                // 停止广播，并不再广播。
                access_state.ble_idx = BLE_INDEX_IDEL;
                hidEmu_adv_enable( DISABLE, FALSE );
            }
            else
            {
                //没在广播没有连接，7
                access_state.ble_idx = BLE_INDEX_IDEL;
            }
            hidDevBattCB(BATT_LEVEL_NOTI_DISABLED);
        }
        tmos_stop_task(app_taskId, APP_BLE_MOUSE_DATA_EVT);
        tmos_start_reload_task(app_taskId, APP_MODE_CHECK_EVT, 1600);
//        peripheral_enter_sleep();
        return (events ^ ACCESS_IDEL_SLEEP_EVT);
    }

    if( events & ACCESS_2_4_RECV_EVT )
    {
//        PRINT("%x %x\n",RF_state.RF_con_status,work_mode);
        if( RF_check_con_status(RF_CON_IDEL))
        {
            RF_start_pair(FALSE, TRUE);
            tmos_start_task( access_taskId, ACCESS_2_4_RECV_EVT, 16 );
        }
        else
        {
            static uint8_t recon_count=0;
            access_state.sleep_en = TRUE;
            if( RF_check_con_status(RF_CON_CONNECTED))
            {
                recon_count=0;
                RF_stop_connect( FALSE );
            }
            else if( RF_check_con_status(RF_CON_PAIRING))
            {
                recon_count++;
                RF_stop_pair();
                // 连续3次通信失败，认为dongle已经断开。
                if(recon_count>=3)
                {
                    PRINT( "T \n" );
                    recon_count = 0;
                    tmos_set_event( access_taskId, ACCESS_SLEEP_EVT);
                    return (events ^ ACCESS_2_4_RECV_EVT);
                }
            }
            tmos_start_task( access_taskId, ACCESS_2_4_RECV_EVT, 1600 );
        }
        return (events ^ ACCESS_2_4_RECV_EVT);
    }


    if( events & ACCESS_WAKE_UP_EVT )
    {
        tmos_stop_task( access_taskId, ACCESS_2_4_RECV_EVT);
        tmos_stop_task( access_taskId, ACCESS_SLEEP_EVT);
        tmos_stop_task( access_taskId, ACCESS_IDEL_SLEEP_EVT);
        if((work_mode == MODE_BT)&&(access_state.ble_idx == BLE_INDEX_IDEL))
        {
            access_state.ble_idx = nvs_flash_info.ble_idx;
            if( hidEmu_is_ble_bonded( access_state.ble_idx ) )
            {
                peripheral_connecting_cb();
                hidEmu_adv_enable( ENABLE, FALSE );
            }
            else
//             else if(access_state.pairing_state)
            {
                peripheral_no_bond_cb();
//                hidEmu_adv_enable( ENABLE, FALSE );
            }
            tmos_start_reload_task(app_taskId, APP_BLE_MOUSE_DATA_EVT, 12);
        }
        else if(work_mode == MODE_2_4G)
        {
            TMR0_Enable();
            RF_set_con_param( nvs_flash_info.con_intval, nvs_flash_info.con_timeout );
            if( (!tmos_isbufset( nvs_flash_info.peer_mac, 0, 6 ))||(!tmos_isbufset( nvs_flash_info.access_addr, 0, 6 )) )
            {
                if(  access_state.deep_sleep_flag )
                {
//                    access_tran_report( REPORT_CMD_STATE, STATE_RE_CONNECTING );
                    peripheral_connecting_cb();
                    RF_start_pair(TRUE, TRUE);
                }
                else
                {
                    RF_start_pair(FALSE, TRUE);
                    tmos_start_task(access_taskId, ACCESS_2_4_DIS_CON_EVT, 320);
                }
            }
            else
            {
                peripheral_no_bond_cb();
            }
        }
        else {
            TMR0_Enable();
            tmos_start_reload_task(app_taskId, APP_BLE_MOUSE_DATA_EVT, 12);
//            PRINT("W mode %x\n",access_state.work_mode);
//            PRINT("mem len %d\n", interface_recv_parm.CurrentLen );
        }

        PRINT("W KEY_CABLE_ST %x\n",KEY_CABLE_ST);
        PRINT("W@\n");
        tmos_start_reload_task(app_taskId, APP_MODE_CHECK_EVT, 160);
        if(  access_state.deep_sleep_flag )
        {
//            access_tran_report( REPORT_CMD_STATE, STATE_WAKE_UP );
        }

        tmos_start_reload_task(keyboard_taskID, KEYBOARD_VBAT_INFO_EVENT, GET_VBAT_INFO_INTERVAL);
        access_state.deep_sleep_flag = FALSE;
        access_state.idel_sleep_flag = FALSE;
        access_state.sleep_en = FALSE;
        hidDevBattCB(BATT_LEVEL_NOTI_ENABLED);
        return (events ^ ACCESS_WAKE_UP_EVT);
    }

    else if( events & ACCESS_2_4_DIS_CON_EVT )
    {
        if(RF_check_con_status(RF_CON_PAIRING))
        {
            RF_stop_connect( FALSE );
            access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
            RF_start_pair(TRUE, TRUE);
        }
        return (events ^ ACCESS_2_4_DIS_CON_EVT);
    }

    return 0;
}

/*********************************************************************
 * @fn      access_get_checksum
 *
 * @brief   access_get_checksum
 *
 * @return  none
 */
uint8_t access_get_checksum( uint8_t *pData, uint8_t len )
{
    int i;
    uint8_t checksum = 0;
    for( i = 0; i < len; i++ )
    {
        checksum += pData[i];
    }
    return checksum;
}

/*********************************************************************
 * @fn      access_receive_cb
 *
 * @brief   access_receive_cb
 *
 * @return  none
 */
void access_receive_cb( uint8_t *pData, uint8_t len )
{
    if(pData[0] != RF_DATA_LED )
    {
//        access_update_idel_sleep_timeout(IDEL_SLEEP_EVT_TIMEOUT);
        keyscan_sleep_update();
    }
    if(pData[0] == RF_DATA_LED )
    {
        PRINT( "led %x\n", pData[1]);
        if(last_led_data != pData[1])
        {
            last_led_data = pData[1];
            if((!idel_sleep_flag)&&(!deep_sleep_flag))
            {
                keyscan_sleep_update();
                access_tran_report( REPORT_CMD_LED, pData[1] );
            }
        }
    }
    else if(pData[0] == RF_DATA_IAP )
    {
//        PRINT( "IAP data\n" );
        OTA_USB_IAPWriteData(&pData[1], len-1);
    }
    else if(pData[0] == RF_DATA_MANUFACTURER )
    {
//        PRINT( "RF_DATA_MANUFACTURER %x %d\n",pData[1],len-1 );
        manu_receive(&pData[1], len-1);

    }
    else if(pData[0] == RF_DATA_SLEEP )
    {
        PRINT("SLEEP %x\n",pData[1]);
        TMR0_Disable();
//            RF_enter_deep_sleep();
        tmos_start_task(taskID, SBP_RF_ENTER_SLEEP_EVT, 160);
    }

}


/*******************************************************************************
 * @fn      access_recv_usb_data_process
 *
 * @brief   usb模式收到数据
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
void access_recv_usb_data_process( )
{
    if(KB_LED_Last_Status != KB_LED_Cur_Status)
    {
        PRINT("led %x\n",KB_LED_Cur_Status);
        KB_LED_Last_Status = KB_LED_Cur_Status;
        access_tran_report( REPORT_CMD_LED, KB_LED_Last_Status );
    }
    if(USBFS_EP5_RX_len)
    {
        // 用户自定义数据
//        PRINT( "USBFS_EP5_RX \n" );
        manu_receive(pEP5_OUT_DataBuf, USBFS_EP5_RX_len);
        USBFS_EP5_RX_len = 0;
        R8_UEP5_CTRL ^= RB_UEP_R_TOG;       //IN事务的DATA切换一下。设定将要发送的包的PID。
    }
    if(USBFS_EP6_RX_len)
    {
        OTA_USB_IAPWriteData(pEP6_OUT_DataBuf, USBFS_EP6_RX_len);
        USBFS_EP6_RX_len = 0;
        R8_UEP6_CTRL ^= RB_UEP_R_TOG;       //IN事务的DATA切换一下。设定将要发送的包的PID。
    }
}

/*********************************************************************
 * @fn      access_tran_report
 *
 * @brief   上报状态
 *
 * @return  none
        peripheral_connecting_cb();
 */
void access_tran_report( uint8_t cmd, uint8_t data )
{
    if(data == STATE_CON_TERMINATE)
    {
        peripheral_disconnected_cb();
    }
    else if(data == STATE_CONNECTED)
    {
        peripheral_connected_cb();
    }
    else if(data == STATE_PAIRING)
    {
        peripheral_pairing_cb();
    }
    else if(data == STATE_RE_CONNECTING)
    {
        peripheral_connecting_cb();
    }
    else if(data == STATE_RE_CONNECT_FAIL)
    {
        peripheral_no_bond_cb();
    }
    else if(cmd == REPORT_CMD_LED)
    {
        peripheral_pilot_led_receive(data);
        keyboard_pilot_led_receive(data);
    }
}

/*********************************************************************
 * @fn      access_switch_ble_mode
 *
 * @brief   1、之前也是BLE模式，则判断模式与当前模式是否相同，是则不做任何事，否则停止连接和广播，随后在状态处理里会开启或者等待配对命令
 *          2、之前是其他模式，则根据模式是否已绑定选择开始或者等待配对命令
 *
 * @return  none
 */
void access_switch_ble_mode( void )
{
    uint8_t ble_state;
//    uint8_t RL_enable = FALSE;
    if( nvs_flash_info.ble_idx != access_state.ble_idx)
    {
        nvs_flash_info.ble_idx = access_state.ble_idx;
        nvs_flash_store();
    }
//    ble.SNVAddr = (access_state.ble_idx - BLE_INDEX_2) * 0x100 + BLE_SNV_ADDR;
//    GAPBondMgr_SetParameter( GAPBOND_AUTO_SYNC_RL, sizeof(uint8_t), &RL_enable );
//    RL_enable = TRUE;
//    GAPBondMgr_SetParameter( GAPBOND_AUTO_SYNC_RL, sizeof(uint8_t), &RL_enable );
    if( (con_work_mode > BLE_INDEX_IDEL) && (con_work_mode < BLE_INDEX_MAX) )
    {
        if( con_work_mode != access_state.ble_idx )
        {
            access_state.pairing_state = FALSE;
            GAPRole_GetParameter( GAPROLE_STATE, &ble_state );
            PRINT( "ble_state %x\n", ble_state );
            if( ble_state == GAPROLE_CONNECTED )
            {
                hidEmu_disconnect();
            }
            else if( ble_state == GAPROLE_ADVERTISING )
            {
                hidEmu_adv_enable( DISABLE, FALSE );
            }
            else
            {
                if( hidEmu_is_ble_bonded( access_state.ble_idx ) )
                {
                    access_tran_report( REPORT_CMD_STATE, STATE_RE_CONNECTING );
                    hidEmu_adv_enable( ENABLE, TRUE );
                }
                else
                {
                    con_work_mode = access_state.ble_idx;
                    access_tran_report( REPORT_CMD_STATE, STATE_RE_CONNECT_FAIL );
                }
            }
            if( tmos_get_task_timer( hidEmuTaskId, SEND_DISCONNECT_EVT ) || (tmos_get_event(hidEmuTaskId)&SEND_DISCONNECT_EVT) )
            {
                tmos_stop_task(hidEmuTaskId, SEND_DISCONNECT_EVT);
                access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
            }
        }
        else //上次ble也是这个通道
        {
            access_state.pairing_state = FALSE;
            GAPRole_GetParameter( GAPROLE_STATE, &ble_state );
            PRINT( "same ch ble_state %x\n", ble_state );
            if( (ble_state == GAPROLE_CONNECTED) || tmos_get_task_timer( hidEmuTaskId, SEND_DISCONNECT_EVT ))
            {
                access_tran_report( REPORT_CMD_STATE, STATE_CONNECTED );
                access_tran_report( REPORT_CMD_LED, last_led_data );
            }
            else if( ble_state == GAPROLE_ADVERTISING )
            {
            }
            else
            {
                if( hidEmu_is_ble_bonded( access_state.ble_idx ) )
                {
                    access_tran_report( REPORT_CMD_STATE, STATE_RE_CONNECTING );
                    hidEmu_adv_enable( ENABLE, TRUE );
                }
                else
                {
                    access_tran_report( REPORT_CMD_STATE, STATE_RE_CONNECT_FAIL );
                }
            }
        }
    }
    else
    {
        access_tran_report( REPORT_CMD_STATE, STATE_SWITCH_OVER );
        if( hidEmu_is_ble_bonded( access_state.ble_idx ) )
        {
            access_tran_report( REPORT_CMD_STATE, STATE_RE_CONNECTING );
            hidEmu_adv_enable( ENABLE, TRUE );
        }
        else
        {
            access_tran_report( REPORT_CMD_STATE, STATE_RE_CONNECT_FAIL );
        }
    }
}

/*********************************************************************
 * @fn      access_pairing_mode
 *
 * @brief   access_pairing_mode
 *
 * @return  none
 */
void access_pairing_mode( void )
{
    PRINT( "pairing_mode\n" );

    if( nvs_flash_info.ble_idx != access_state.ble_idx)
    {
        nvs_flash_info.ble_idx = access_state.ble_idx;
        nvs_flash_store();
    }

    if( (access_state.ble_idx > BLE_INDEX_IDEL) && (access_state.ble_idx < BLE_INDEX_MAX) )
    {
        uint8_t ble_state;
        GAPRole_GetParameter( GAPROLE_STATE, &ble_state );
        if( ble_state == GAPROLE_CONNECTED )
        {
            PRINT( "CON dis\n" );
            // 当前还在连接中，断开连接，换地址
            con_work_mode = access_state.ble_idx;
            hidEmu_disconnect();
            access_state.pairing_state = TRUE;
            // 开启广播60s后进入睡眠，睡眠函数中如果还未连接，则停止广播直接睡眠
//            access_update_idel_sleep_timeout(ADV_IDEL_SLEEP_EVT_TIMEOUT);
            return;
        }
//        if( hidEmu_is_ble_bonded( access_state.ble_idx ) )
        {
            // 当前已经绑定过换地址
            access_state.pairing_state = TRUE;
        }
        if( ble_state == GAPROLE_ADVERTISING )
        {
            if( con_work_mode == access_state.ble_idx )
            {
                // 同通道多次长按每次都要发STATE_PAIRING,不关广播
                PRINT( "same ch\n" );
                access_tran_report( REPORT_CMD_STATE, STATE_PAIRING );
            }
            con_work_mode = access_state.ble_idx;
            hidEmu_adv_enable( DISABLE, FALSE );
        }
        else
        {
            PRINT( "STATE_PAIRING\n" );
            access_tran_report( REPORT_CMD_STATE, STATE_PAIRING );
            hidEmu_adv_enable( ENABLE, FALSE );
        }
        // 开启广播60s后进入睡眠，睡眠函数中如果还未连接，则停止广播直接睡眠
//        access_update_idel_sleep_timeout(ADV_IDEL_SLEEP_EVT_TIMEOUT);
    }
    else
    {
        PRINT( "ble_idx err %x\n", access_state.ble_idx );
    }
}

/*********************************************************************
 * @fn      access_pairing_process
 *
 * @brief   access_pairing_process
 *
 * @return  none
 */
void access_pairing_process( uint8_t ctl_type )
{
    switch( ctl_type )
    {
        case CTL_MODE_BLE_1:
        {
            access_state.ble_idx = BLE_INDEX_1;
            access_pairing_mode();
            break;
        }
        case CTL_MODE_BLE_2:
        {
            access_state.ble_idx = BLE_INDEX_2;
            access_pairing_mode();
            break;
        }
        case CTL_MODE_BLE_3:
        {
            access_state.ble_idx = BLE_INDEX_3;
            access_pairing_mode();
            break;
        }
        case CTL_MODE_BLE_4:
        {
            access_state.ble_idx = BLE_INDEX_4;
            access_pairing_mode();
            break;
        }
        case CTL_MODE_BLE_5:
        {
            access_state.ble_idx = BLE_INDEX_5;
            access_pairing_mode();
            break;
        }

    }
}

/*********************************************************************
 * @fn      access_ctl_process
 *
 * @brief   access_ctl_process
 *
 * @return  none
 */
void access_ctl_process( uint8_t ctl_type )
{
    switch( ctl_type )
    {
        case CTL_MODE_BLE_1:
        {
            access_state.ble_idx = BLE_INDEX_1;
            access_switch_ble_mode();
            break;
        }
        case CTL_MODE_BLE_2:
        {
            access_state.ble_idx = BLE_INDEX_2;
            access_switch_ble_mode();
            break;
        }
        case CTL_MODE_BLE_3:
        {
            access_state.ble_idx = BLE_INDEX_3;
            access_switch_ble_mode();
            break;
        }
        case CTL_MODE_BLE_4:
        {
            access_state.ble_idx = BLE_INDEX_4;
            access_switch_ble_mode();
            break;
        }
        case CTL_MODE_BLE_5:
        {
            access_state.ble_idx = BLE_INDEX_5;
            access_switch_ble_mode();
            break;
        }
        case CTL_PAIRING:
        {
            access_pairing_mode();
            break;
        }
        case CTL_DELETE_PAIR_INFO:
        {
            PRINT( "CTL_DELETE_PAIR_INFO\n" );
            ble.SNVAddr = BLE_SNV_ADDR;
            GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
            ble.SNVAddr = BLE_SNV_ADDR + 0x100;
            GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
            ble.SNVAddr = BLE_SNV_ADDR + 0x200;
            GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
            ble.SNVAddr = BLE_SNV_ADDR + 0x300;
            GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
            ble.SNVAddr = BLE_SNV_ADDR + 0x400;
            GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
            if( (access_state.ble_idx > BLE_INDEX_IDEL) && (access_state.ble_idx < BLE_INDEX_MAX) )
            {
                ble.SNVAddr = (access_state.ble_idx - BLE_INDEX_1) * 0x100 + BLE_SNV_ADDR;
            }
            nvs_flash_info.ble_bond_flag = 0;
            tmos_memset(nvs_flash_info.ble_addr_type, 0, 5);
            nvs_flash_info.ble_irk_flag[0]++;
            nvs_flash_info.ble_irk_flag[1]++;
            nvs_flash_info.ble_irk_flag[2]++;
            nvs_flash_info.ble_irk_flag[3]++;
            nvs_flash_info.ble_irk_flag[4]++;
            nvs_flash_store();
            con_work_mode = BLE_INDEX_IDEL;
            hidEmu_disconnect();
            hidEmu_adv_enable( DISABLE, FALSE );
            break;
        }
    }
}

/*********************************************************************
 * @fn      trans_send_data
 *
 * @brief
 *
 * @return  none
 */
__HIGH_CODE
uint8_t trans_send_data( uint8_t *pData, uint8_t len )
{
    if(work_mode==MODE_USB)
    {
        uint8_t state=0;
        uint8_t Data_Pack[ DEF_USBD_HS_PACK_SIZE ] = { 0x00 };
#if (USB_HS_MODE)
        if( USBHS_DevSleepStatus == 0x03 )
        {
            USBHS_Send_Resume();
            PRINT("Wake_up\n");
            DelayMs(5);
            return 0xFF;
        }
#else
        if( (USB_SleepStatus & HOST_SET_FEATURE) && (USB_SleepStatus & HOST_SET_SUSPEND) )
        {
            if((USB_SleepStatus & HOST_WAKEUP_ENABLE))
            {
                USB_SleepStatus &= ~HOST_WAKEUP_ENABLE;
                USB_Wake_up();
                PRINT("Wake_up\n");
                USB_READY_FLAG = 1;
            }
//            return 0xFF;
        }
#endif

        if(!usb_enum_success_flag)
        {
            return 0xFF;
        }

        switch(pData[0])
        {
            case CMD_CLASS_KEYBOARD:
            {
                tmos_memcpy(&Data_Pack[2], &pData[2], len-2);
                Data_Pack[1] = pData[1];
//                Data_Pack[2] = 0;
                state = USB_class_keyboard_report( &Data_Pack[1], len-1 );
                break;
            }
            case CMD_ALL_KEYBOARD:
            {
                state = USB_all_keyboard_report( &pData[1], len-1 );
                break;
            }
            case CMD_CONSUMER:
            {
                state = USB_consumer_report( &pData[1], len-1 );
                break;
            }
            case CMD_SYS_CTL:
            {
                tmos_memcpy(Data_Pack, pData, len);
                Data_Pack[0] = REPORT_ID_SYS_CTL;
                state = USB_sys_ctl_report( pData[1] );
                break;
            }
            case CMD_MOUSE:
            {
                state = USB_mouse_report(&pData[1], len-1);
                break;
            }
            case CMD_MANUFACTURER:
            {
                state = USB_manufacturer_report(&pData[1], len-1);
                break;
            }
        }
        return state;
    }
    else if(work_mode==MODE_2_4G)
    {
        return RF_send_data(pData, len);
    }
    else if(work_mode==MODE_BT)
    {
        return hidEmu_receive( pData, len );
    }
}


/*********************************************************************
 * @fn      access_enter_idel_sleep
 *
 * @brief
 *
 * @return  none
 */
void access_enter_idel_sleep( void )
{
    tmos_set_event(access_taskId, ACCESS_IDEL_SLEEP_EVT);
}

/*********************************************************************
 * @fn      access_enter_deep_sleep
 *
 * @brief
 *
 * @return  none
 */
void access_enter_deep_sleep( void )
{
    tmos_set_event(access_taskId, ACCESS_SLEEP_EVT);
}

/*********************************************************************
 * @fn      access_weakup
 *
 * @brief
 *
 * @return  none
 */
__HIGH_CODE
void access_weakup( void )
{
    // 停止睡眠
    access_state.sleep_en = FALSE;
    tmos_set_event( access_taskId, ACCESS_WAKE_UP_EVT );
}

/******************************** endfile  ******************************/
