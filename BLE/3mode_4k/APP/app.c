/********************************** (C) COPYRIGHT *******************************
 * File Name          : app.c
 * Author             : WCH
 * Version            : V1.0
 * Date               : 2022/03/15
 * Description        : rf收发测试例程，单向发送
 *                      PB15低电平为发送模式，默认为接收模式
 *
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * SPDX-License-Identifier: Apache-2.0
 *******************************************************************************/


/******************************************************************************/
/* 头文件包含 */
#include "CONFIG.h"
#include "hal.h"
#include <app.h>
#include <rf.h>
#include "nvs_flash.h"
#include "ota.h"
#include <ch585_usbhs_device.h>
#include "usbd_composite_km.h"
#include "access.h"
#include "hidkbd.h"
#include "battservice.h"
#include "hiddev.h"
#include "log.h"
#include "usb.h"
#include <keyscan.h>
#include "keyboard.h"
#include "IC5283.h"
#include "ch58x_drv_ledc.h"
#include "keydefine.h"
#include "key_function.h"
#include "EC10.h"
#include "Led_code.h"
#define AUTO_PAIR   0
// Task ID
uint8_t app_taskId = INVALID_TASK_ID;
uint8_t batt = 0;
uint8_t next_work_mode=0;
uint16_t OFF_TIMER = 0;
uint8_t cable_flag=0;
uint8_t enum_check_flag=0;
uint8_t mode_switch_flag=0;

/* Mouse */
uint8_t  MS_Data_Pack[ 8 ] = { 0x00 };                                          // Mouse IN Data Packet

/* Keyboard */
uint8_t  KB_Data_Pack[ 8 ] = { 0x00 };                                            // Keyboard LED Current Result
volatile uint8_t  KB_LED_Cur_Status;
volatile uint8_t  KB_LED_Last_Status = 0xFF;

volatile uint8_t mouse_8k_flag=0;
volatile uint32_t tx_count=0;
volatile uint32_t err_count=0;

uint32_t test_count_value=0;
volatile uint8_t mouse_scan_flag=0;


int16_t mouse_data_idx=0;
int16_t last_mouse_data_idx=0;

uint32_t samping_rate=0;
//#define HEARTBEAT_LATENCY_MAX    (3) // CH572做dongle
#define HEARTBEAT_LATENCY_MAX    (8) // 非CH572做dongle

#define SLEEP_RTC_COUNT(a)          (CAB_LSIFQ/a)
volatile uint32_t last_rtc_count = 0;
volatile uint32_t next_rtc_set = 0;
uint8_t packet_tx_complete = 1;
uint32_t heartbeat_latency = 0;
uint8_t heartbeat_complete = 1;
uint8_t pParm[8];
uint8_t	bKB_TimeFrame_1ms;
uint16_t bKB_TimeFrame_2ms;
uint8_t	bKB_TimeFrame_4ms;
uint8_t bKB_TimeFrame_8ms;
uint8_t bKB_TimeFrame_20ms;
uint16_t bKB_TimeFrame_100ms;
//__attribute__((always_inline))
RV_STATIC_INLINE uint32_t RTC_A_SUB_B(uint32_t a, uint32_t b)
{
    if(a>b) return (a-b);
    else return(a+(RTC_MAX_COUNT-b));
}


//__attribute__((always_inline))
RV_STATIC_INLINE uint32_t RTC_A_ADD_B(uint32_t a, uint32_t b)
{
    uint64_t temp;
    temp = (uint64_t)a + b;
    if(temp>RTC_MAX_COUNT)   temp-=RTC_MAX_COUNT;
    return(temp);
}

/*********************************************************************
 * @fn      app_switch_samping_rate
 *
 * @brief   is_connected : 如果当前已连接成功，填TURE，否则填FALSE
 *
 * @return  none
 */
__HIGH_CODE
void app_switch_samping_rate(uint16_t new_rate, uint8_t is_connected)
{
    samping_rate = new_rate;
    if(work_mode==MODE_2_4G)
    {
        if(samping_rate>500)
        {
            RFRole_LowPower( 0 );
            TMR0_TimerInit(FREQ_SYS / (samping_rate-1));
            tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
            tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
            key_scan_flag=0; 
            if(is_connected)
            {
                TMR0_Enable();
                TMR0_ITCfg(ENABLE, TMR0_3_IT_CYC_END);
                PFIC_EnableIRQ(TMR0_IRQn);
            }
        }
        else
        {
            if((!samping_rate_recover) || (samping_rate == samping_rate_recover))
            {
                if(samping_rate>250)
                {
                    RFRole_LowPower( 16 );
                }
                else if(samping_rate>125)
                {
                    RFRole_LowPower( 8 );
                }
                else
                {
                    RFRole_LowPower( 4 );
                }
            }
            else
            {
                RFRole_LowPower( 0 );
            }
            TMR0_Disable();
            TMR1_Disable();
            key_scan_flag=0;
//                last_rtc_count = RTC_GetCycle32k();
            tmos_start_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT, 8);
            
        }
    }

}
app_con_status_t last_app_con_status;
app_con_status_t app_con_status;

/*********************************************************************
 * @fn      app_switch_work_mode
 *
 * @brief   app_switch_work_mode.
 *
 * @return  null
 */
void app_switch_work_mode(uint8_t mode)
{
    work_mode = mode;
    mode_switch_flag = 0;
    last_led_data = 0xFF;
    if(mode == MODE_BT)
    {
        TMR0_Disable();
        work_mode_cur = mode;
        if(!usb_enum_success_flag)
        tmos_stop_task(access_taskId, ACCESS_SLEEP_EVT);
        keyboard_pilot_led_receive(0);
        tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
        tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
        RFRole_SwitchMode(0);
        access_ctl_process( nvs_flash_info.ble_idx + CTL_MODE_BLE_1 - BLE_INDEX_1);
        tmos_start_reload_task(app_taskId, APP_BLE_MOUSE_DATA_EVT, 12);
        if(nvs_flash_info.led_onoff  && work_mode != MODE_USB && power_save_mode && led_mode != LED_PWR_MODE)
	    {
		    peripheral_exit_power_save();
	    }
    }
    else if(mode == MODE_2_4G)
    {
        work_mode_cur = mode;
        if(!usb_enum_success_flag)
        tmos_stop_task(access_taskId, ACCESS_SLEEP_EVT);
        RFRole_SwitchMode(2);
        keyboard_pilot_led_receive(0);
        if(tmos_isbufset( nvs_flash_info.peer_mac, 0, 6 ))
        { 
            if(!tmos_isbufset(last_peer_mac, 0, 6))
            {
                nvs_flash_info.rf_device_id = last_device_id;
                tmos_memcpy(nvs_flash_info.peer_mac, last_peer_mac, 6);
                RF_ReStart();
            }
            else {
                peripheral_no_bond_cb();
            }
        }
        else {
            RF_ReStart();
        }
        TMR0_Enable();
        tmos_stop_task(app_taskId, APP_BLE_MOUSE_DATA_EVT);
        if(nvs_flash_info.led_onoff && work_mode != MODE_USB && power_save_mode && led_mode != LED_PWR_MODE)
	    {
		    peripheral_exit_power_save();
	    }
    }
    else
    {
        if(USBenum_Wait_cnt == 0)
        {
            USBenum_Wait_cnt = 1;
        }
        enum_check_flag = 0;
#if (USB_HS_MODE)
        USBHS_Device_Init(ENABLE);
#else
        KB_LED_Last_Status = 0xFF;
        // DelayMs(1);
        USB_Init();

        PRINT("$$ %d\n",__LINE__);
        TMR0_Enable();
#endif
        tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
        tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
        tmos_stop_task(app_taskId, APP_BLE_MOUSE_DATA_EVT);
        keyscan_sleep_update();
        if(nvs_flash_info.led_onoff  && work_mode == MODE_USB)
        {
            LED_POWER_ON();
            TMR1_Enable();
            tmos_start_reload_task(IC5283_taskID, IC5283_REFRESH_EVENT, 1600/60);
            tmos_start_reload_task(keydefine_taskID, KEYDEFINE_RESET_EVENT, 1600/250);
        }
    }
}

/*********************************************************************
 * @fn      app_ProcessEvent
 *
 * @brief   app Task event processor.
 *
 * @param   task_id  - The TMOS assigned task ID.
 * @param   events - events to process.  This is a bit map and can
 *                   contain more than one event.
 *
 * @return  events not processed
 */
__HIGH_CODE
uint16_t app_ProcessEvent( uint8_t task_id, uint16_t events )
{
//    PRINT("%d %x\n",task_id,events);
    if(events & APP_IDEL_TIMEOUT_EVT)
    {
        // // 测试power save模式
        // static uint8_t tt=0;
        // tt++;
        // PRINT("tt %x\n",tt%2);
        // if(tt%2)
        // {
        //     peripheral_enter_power_save();
        // }
        // else {
        //     peripheral_exit_power_save();
        // }
        return (events ^ APP_IDEL_TIMEOUT_EVT);
    }

    if(events & APP_BLE_MOUSE_DATA_EVT)
    {
        if(nvs_flash_info.led_onoff  &&(work_mode==MODE_BT) && power_save_mode)
        {
                Vol_Release_Fun();
                key_scan_flag = 1;
                bKB_TimeFrame_100ms ++;
                if(bKB_TimeFrame_100ms >= 8)
                {
                    bKB_TimeFrame_100ms = 0;
                    KB_MT_Release();
                    if(rLKey_Cnt != 0)
                    {
                        rLKey_Cnt--;
                        if(rLKey_Cnt == 0)
                        {
                            if(rHoldKey_Status&0x01)
                            {
                                LED_reset_init();
                                rHoldKey_Status &= ~0x01;
                            }
                            else if (rHoldKey_Status&0x02)
                            {
                                if(nvs_flash_info.WHELL_Mode == 1)		
                                    nvs_flash_info.WHELL_Mode = 0;
                                else
                                    nvs_flash_info.WHELL_Mode = 1;	
                                nvs_flash_store();
                                rHoldKey_Status &= ~0x02;
                                // IC5283_set_flash_key(LED_LOGO6);
		                        IC5283_cfg_flash(3,0,123,128);
                            }
                            // else if (rHoldKey_Status&0x02)
                            // {
                            //     if(nvs_flash_info.mac_mode != SYS_WIN)
                            //     {
                            //         nvs_flash_info.mac_mode = SYS_WIN;
                            //         nvs_flash_store();
                                    
                            //     }
                            // }
                            // else if  (rHoldKey_Status&0x04)
                            // {
                            //     if(nvs_flash_info.mac_mode != SYS_MAC)
                            //     {
                            //         nvs_flash_info.mac_mode = SYS_MAC;
                            //         win_lock = 0;
                            //         nvs_flash_store();
                            //     }
                            // }
                            else if( (rHoldKey_Status&0x08)&&(work_mode == MODE_BT))
                            {
                                if( power_save_mode)
                                peripheral_exit_power_save();
                                access_pairing_process(CTL_MODE_BLE_1);
                            }
                            else if((rHoldKey_Status&0x10)&&(work_mode == MODE_BT))
                            {
                                if( power_save_mode)
                                peripheral_exit_power_save();
                                access_pairing_process(CTL_MODE_BLE_2);
                            }
                            else if((rHoldKey_Status&0x20)&&(work_mode == MODE_BT))
                            {
                                if( power_save_mode)
                                peripheral_exit_power_save();
                                access_pairing_process(CTL_MODE_BLE_3);
                            }
                        }
                    }
                }
            }
        else 
        {
            key_scan_flag = 1;
        }
        return (events ^ APP_BLE_MOUSE_DATA_EVT);
    }


    if(events & APP_USB_ENUM_CHECK_EVT)
    {
        if((!KEY_CABLE_ST))
        {
            PRINT( "app %x \r\n",usb_enum_success_flag);
            if(usb_enum_success_flag)
            {
                mode_switch_flag = 1;
                next_work_mode = MODE_USB;
            }
            else
            {
                enum_check_flag = 0;
                cable_flag = 1;
#if (USB_HS_MODE)
                USBHS_Device_Init(DISABLE);
#else
                USB_Uinit();
#endif
                if(work_mode == MODE_BT)
                {
                    access_state.sleep_en = TRUE;
                }
            }
        }
        return (events ^ APP_USB_ENUM_CHECK_EVT);
    }

    if(events & APP_LOWPOWER_SEND_PACKET_EVT)
    {
        if(work_mode==MODE_2_4G )
        {
            //PRINT( "t %d\n", samping_rate_recover);

            if(!samping_rate_recover)
            {
                // 此处应置位采集标志，注意：由于demo默认能采集到数据，会导致立即唤醒，所以这里判断samping_rate_recover不为零（进入idel睡眠）则不置位
                key_scan_flag ++;
            }
			Vol_Release_Fun();
            bKB_TimeFrame_100ms ++;
            if(bKB_TimeFrame_100ms >= 10)
            {
                bKB_TimeFrame_100ms = 0;
                KB_MT_Release();
                if(rLKey_Cnt != 0)
			    {
                    rLKey_Cnt--;
                    if(rLKey_Cnt == 0)
                    {
                        if(rHoldKey_Status&0x01)
                        {
                            LED_reset_init();
                            rHoldKey_Status &= ~0x01;
                        }
                        else if (rHoldKey_Status&0x02)
                            {
                                if(nvs_flash_info.WHELL_Mode == 1)	
                                {	
                                    nvs_flash_info.WHELL_Mode = 0;
                                }
                                else
                                {
                                    nvs_flash_info.WHELL_Mode = 1;	
                                }
                                nvs_flash_store();
                                rHoldKey_Status &= ~0x02;
                                // IC5283_set_flash_key(LED_LOGO6);
		                        IC5283_cfg_flash(3,0,123,128);
                            }
                        // else if (rHoldKey_Status&0x02)
                        // {
                        //     if(nvs_flash_info.mac_mode != SYS_WIN)
                        //     {
                        //         nvs_flash_info.mac_mode = SYS_WIN;
                        //         nvs_flash_store();
                                
                        //     }
                        // }
                        // else if  (rHoldKey_Status&0x04)
                        // {
                        //     if(nvs_flash_info.mac_mode != SYS_MAC)
                        //     {
                        //         nvs_flash_info.mac_mode = SYS_MAC;
                        //         game_lock = 0;
                        //         nvs_flash_store();
                        //     }
                        // }
                        else if((rHoldKey_Status&0x40)&&(work_mode == MODE_2_4G))
                        {
                            if(nvs_flash_info.led_onoff && work_mode == MODE_2_4G&& power_save_mode)
                            {
                                peripheral_exit_power_save();
                            }
                            if(!tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
                            {
                                last_device_id = nvs_flash_info.rf_device_id;
                                tmos_memcpy(last_peer_mac, nvs_flash_info.peer_mac, 6);
                                tmos_memset(nvs_flash_info.peer_mac, 0, 6);
                            }
                            nvs_flash_info.rf_device_id ++;
                            RF_ReStart();
                            tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, PAIR_IDEL_SLEEP_TIMEOUT);
                        }
                    }
			    }
            }

            }
            tmos_set_event(app_taskId, APP_SLEEP_EVENT);
        return (events ^ APP_LOWPOWER_SEND_PACKET_EVT);
    }

    if(events & APP_MODE_CHECK_EVT)
    {
        // 调试用，方便下载
        if(!GPIOB_ReadPortPin(1<<22))
        {
            sys_safe_access_enable();
            R16_INT32K_TUNE = 0xFFFF;
            sys_safe_access_disable();
            sys_safe_access_enable();
            R8_RST_WDOG_CTRL |= RB_SOFTWARE_RESET;
            sys_safe_access_disable();
        }

//        PRINT("APP_MODE_CHECK_EVT\n");
        if(mode_switch_flag)
        {
            PRINT( "next_work_mode %x \r\n",next_work_mode);
            //需要执行切换
            if(work_mode == MODE_BLE)
            {
                uint8_t ble_state;
                GAPRole_GetParameter( GAPROLE_STATE, &ble_state );
                PRINT( "ble_state %x\n", ble_state );
                if( ble_state == GAPROLE_CONNECTED )
                {
                    PRINT("hidEmu_disconnect\n");
                    hidEmu_disconnect();
                }
                else if( ble_state == GAPROLE_ADVERTISING )
                {
                    hidEmu_adv_enable( DISABLE, FALSE );
                }
                else
                {
                    // 可以执行切换
                    app_switch_work_mode(next_work_mode);
                }
            }
            else if(work_mode == MODE_2_4G)
            {
                if(tmos_get_task_timer(rfTaskID, RF_REPORT_DISCONNECT_EVENT))
                {
                    RFRole_Shut();
                    RFBound_Stop();
                    access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
                }
                else
                {
                    RFBound_Stop();
                }
                app_switch_work_mode(next_work_mode);
            }
            else
            {

#if (USB_HS_MODE)
                USBHS_Device_Init(DISABLE);
#else
                USB_Uinit();
#endif
                app_switch_work_mode(next_work_mode);
            }
        }
        if(enum_check_flag)
        {
            return (events ^ APP_MODE_CHECK_EVT);
        }

//        PRINT("%d\n",__LINE__);
        GPIOA_ModeCfg(KEY_BT|KEY_2_4G ,GPIO_ModeIN_PU);
       GPIOB_ModeCfg(KEY_CABLE,GPIO_ModeIN_PU);//|KEY_OSmode
        GPIOB_ModeCfg(KEY_CABLE,GPIO_ModeIN_PU);
        GPIOB_ModeCfg(KEY_CHARGE,GPIO_ModeIN_PU);
//        if((!KEY_CABLE_ST) && (!cable_flag))
//        {
//            if(work_mode != MODE_USB)
//            {
//                USB_Init();
//                access_state.sleep_en = FALSE;
//                tmos_start_task(app_taskId, APP_USB_ENUM_CHECK_EVT, 4800);
//                enum_check_flag = 1;
//            }
//
//        }
//        else if(!KEY_BT_ST)
        if(!KEY_BT_ST)
        {
            GPIOA_ModeCfg(KEY_BT, GPIO_ModeIN_PD);
            if(work_mode != MODE_BLE)
            {
                mode_switch_flag = 1;
                next_work_mode = MODE_BLE;
            }
        }
        else if(!KEY_2_4G_ST)
        {
            GPIOA_ModeCfg(KEY_2_4G, GPIO_ModeIN_PD);
            if(work_mode != MODE_2_4G)
            {
                mode_switch_flag = 1;
                next_work_mode = MODE_2_4G;
            }
        }
        else {
            if(work_mode != MODE_USB)
            {
//                SYS_ResetExecute();
                keyboard_pilot_led_receive(0);
                mode_switch_flag = 1;
                next_work_mode = MODE_USB;
//                KB_LED_Last_Status = 0xFF;
//                USB_Init();
                access_state.sleep_en = FALSE;
            }
        }
        if(KEY_CABLE_ST)
        {
            cable_flag = 0;
        }
        // if(KEY_OSmode_ST)
        // {
        //     rOS_mode = SYS_WIN;
        // }
        // else 
        // {
        //     rOS_mode = SYS_MAC;
        //     win_lock = 0;
        // }
        
//        PRINT("%d\n",__LINE__);
        return (events ^ APP_MODE_CHECK_EVT);
    }

    if(events & APP_SLEEP_EVENT)
    {
        if(work_mode==MODE_2_4G)
        {
            if(!(RF_check_con_status(RF_CON_CONNECTED)))
            {
                if(samping_rate<=500)
                {
                    tmos_set_event(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
                }
                return (events ^ APP_SLEEP_EVENT);
            }
            if((!RFRole_GetStatus(gDeviceId) )  )
            {
                //进入睡眠
                unsigned long irq_status;
                uint8_t parm[8];
//                SYS_DisableAllIrq(&irq_status);
                TMR2_ITCfg(ENABLE, TMR0_3_IT_CYC_END);
                PFIC_EnableIRQ(TMR2_IRQn);
                RFEND_TXCtuneGet(parm);
                RTCTigFlag = 0;
//                if(!(R8_RTC_FLAG_CTRL&RB_RTC_TRIG_FLAG)) //非RTC唤醒
                {
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
                    if(0)
                    {
                        // 如果有PWM输出等需要时钟保持的情况，则不睡眠
                    }
                    else
                    {
                        uint8_t x32Mpw;
                                         
                        LowPower_Sleep(RB_PWR_RAM96K);
                        
                        ch58x_led_controller_init(CH58X_LED_OUT_MODE_SINGLE, 24);
                        LED_DISABLE();
                        PFIC_EnableIRQ(LED_IRQn);

                        // 切换32M电流
                        x32Mpw = R8_XT32M_TUNE;
                        x32Mpw = (x32Mpw & 0xfc) | 0x03; // 150%额定电流
                        sys_safe_access_enable();
                        R8_XT32M_TUNE = x32Mpw;
                        sys_safe_access_disable();

                        if(!(RTCTigFlag)) //非RTC唤醒
                        {
                            // 此时时钟为4M，延迟函数需要与78M换算，等待1400us后32M稳定，换算后为72us
                            DelayUs(1400);
                            SetSysClock( CLK_SOURCE_HSE_PLL_78MHz );
                            HSECFG_Current(HSE_RCur_100); // 降为额定电流(低功耗函数中提升了HSE偏置电流)
                            RFEND_TXCtuneSet(parm);
                            RFIP_WakeUpRegInit();
                            extern void RFEND_DevInit(void );
                            RFEND_DevInit();
                            RFIP_Calibration( );
//                            SYS_RecoverIrq(irq_status);
                            return (events ^ APP_SLEEP_EVENT);
                        }
                        R32_TMR2_CNT_END = 78*1200;
                        R8_TMR2_CTRL_MOD = RB_TMR_ALL_CLEAR;
                        R8_TMR2_CTRL_MOD = RB_TMR_COUNT_EN;
                        LowPower_Idle();
                        // 恢复时钟
                        RFEND_TXCtuneSet(parm);
                        HSECFG_Current(HSE_RCur_100); // 降为额定电流(低功耗函数中提升了HSE偏置电流)

                        RFIP_WakeUpRegInit();
                        extern void RFEND_DevInit(void );
                        RFEND_DevInit();
                        RFIP_Calibration( );
                    }
#endif
                }
//                SYS_RecoverIrq(irq_status);
                if(samping_rate<=500)
                {
                    tmos_set_event(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
                }
                return (events ^ APP_SLEEP_EVENT);
            }
            return (events);
        }
        return (events ^ APP_SLEEP_EVENT);
    }
    return 0;
}
__INTERRUPT
__HIGH_CODE
void TMR2_IRQHandler()
{
    R8_TMR2_CTRL_MOD = RB_TMR_ALL_CLEAR;
    R8_TMR2_INT_FLAG = 0;
}
/*********************************************************************
 * @fn      app_update_batt_val
 *
 * @brief   app_update_batt_val
 *
 * @return  none
 */
void app_update_batt_val(uint8_t batt_val, uint8_t is_charge)
{
    uint8_t First_Bate = 1;
    if(First_Bate && batt_val_percent == 0xff)
    {
        batt_val_percent = batt_val;
    }
    if(batt_val==0xFF)
    {
        return;
    }
    PRINT("batt_val = %d,batt_val_percent = %d\n",batt_val,batt_val_percent);
    if(is_charge)
    {
        if(batt_val<batt_val_percent)
            batt_val = batt_val_percent;
    }
    else {
        if(batt_val>batt_val_percent)
            batt_val = batt_val_percent;
    }
    if(batt)
    {   
        batt = 0;
        batt_val_percent = batt_val;
    }
    if(batt_val>100)
        batt_val = 100;

    if(batt_val>batt_val_percent || charge_full == 1)
    {
//        if((original_batt_val - batt_val)>=30)
//        {
//            new_batt_val = original_batt_val;
//        }
//        else {
        batt_val_percent = batt_val_percent+1;
//        }
    }
    else if(batt_val<batt_val_percent)
    {
//        if((batt_val - original_batt_val)>=30)
//        {
//            new_batt_val = original_batt_val;
//        }
//        else {
        batt_val_percent = batt_val_percent-1;
//        }
    }
    else {
    }

//    PRINT("11： %d\n",batt_val_percent);
    if(batt_val_percent>100)
    {
        batt_val_percent = 100;
    }

//    if(charge_max == TRUE)
//    {
//        batt_val_percent = 100;
//    }
}

/*********************************************************************
 * @fn      app_init
 *
 * @brief   app_init
 *
 * @return  none
 */
void app_init(void)
{
    app_taskId = TMOS_ProcessEventRegister( app_ProcessEvent );
    samping_rate = KEY_SCAN_FREQ;
     app_con_status = APP_CON_IDEL;
//    tmos_start_reload_task(app_taskId, APP_IDEL_TIMEOUT_EVT, 16000);
    // 演示100ms检测一次是否发生模式切换
     tmos_start_reload_task(app_taskId, APP_MODE_CHECK_EVT, 160);
    app_switch_work_mode(work_mode);
   
}

/*********************************************************************
 * @fn      peripheral_pairing_cb
 *
 * @brief
 *
 * @return  none
 */
void peripheral_pairing_cb()
{
    app_con_status = APP_CON_PAIRING;
    keyscan_sleep_update();
    PRINT( "pairing_cb\r\n" );
}

/*********************************************************************
 * @fn      peripheral_no_bond_cb
 *
 * @brief
 *
 * @return  none
 */
void peripheral_no_bond_cb()
{
    app_con_status = APP_CON_IDEL;
    PRINT( "no_bond_cb\r\n" );
#if AUTO_PAIR
    // 20250928 修改未连接过设备时，自动进入配对
    if(work_mode==MODE_BLE)
    {
        // 20250522 修改蓝牙通道未连接过设备时，自动进入配对
        access_ctl_process(CTL_PAIRING);
    }
    if(work_mode==MODE_2_4G)
    {
        RF_ReStart();
    }
#endif
    keyscan_sleep_update();
}

/*********************************************************************
 * @fn      peripheral_connecting_cb
 *
 * @brief
 *
 * @return  none
 */
void peripheral_connecting_cb()
{
    app_con_status = APP_CON_CONNECTING;
    last_app_con_status = APP_CON_CONNECTING;
    keyscan_sleep_update();
    PRINT( "connecting_cb\r\n" );
}

/*********************************************************************
 * @fn      peripheral_disconnected_cb
 *
 * @brief
 *
 * @return  none
 */
void peripheral_disconnected_cb()
{
    app_con_status = APP_CON_IDEL;
    last_led_data = 0xFF;
    keyboard_pilot_led_receive(0);
//    keyscan_sleep_update();
    PRINT( "disconnected_cb\r\n" );
    if(nvs_flash_info.led_onoff  && work_mode != MODE_USB && power_save_mode && led_mode != LED_PWR_MODE)
	{
		peripheral_exit_power_save();
	}
    tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
    tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
}

/*********************************************************************
 * @fn      peripheral_connected_cb
 *
 * @brief
 *
 * @return  none
 */
void peripheral_connected_cb()
{
    app_con_status = APP_CON_CONNECTED;
    keyscan_sleep_update();
    // if(led_onoff && work_mode != MODE_USB && !power_save_mode && led_mode != LED_PWR_MODE)
	// {
	// 	peripheral_enter_power_save();
    //     PRINT("$$ %d\n",__LINE__);
	// }
    PRINT( "connected_cb\r\n" );
}

/*********************************************************************
 * @fn      peripheral_pilot_led_receive
 *
 * @brief   peripheral_pilot_led_receive
 *
 * @return  none
 */
void peripheral_pilot_led_receive(uint8_t led)
{
    //keyscan_sleep_update();
    if(work_mode==MODE_BLE)
    {
        // 收到LED数据说明枚举已经完成了，可以发包了
//        TMR0_Enable();
    }
    if(work_mode==MODE_2_4G)
    {
        // 收到LED数据说明dongle可以正常通讯了，可以发包了

//        PRINT("%d %d\n",__LINE__,report_rate);
//        app_switch_report_rate(report_rate, TRUE);
    }
}

/*******************************************************************************
 * @fn      peripheral_enter_sleep
 *
 * @brief   2.4G或蓝牙在进入睡眠之前会调用此函数，需要在此函数中，配置硬件外设相关的睡眠唤醒和功耗设置等
 *
 * @return  None.
 */
void peripheral_enter_sleep()
{
    keyscan_enter_sleep();
}

/*******************************************************************************
 * @fn      peripheral_enter_power_save
 *
 * @brief   进入省电模式
 *
 * @return  None.
 */
 __HIGH_CODE
void peripheral_enter_power_save()
{
    PRINT("进入省电模式\n");
    // memset(RGB_data_light,0,339);
    // IC5283_send_data(RGB_data_light);
    set_flash_flag = 0;
    frequency_save_mode = 0;
    ledoff_save_mode = 0;
    DelayMs(5);
    if ( (nvs_flash_info.led_onoff  && nvs_flash_info.BLED_off  ) &&(win_lock || bmFnMakeFlag || f_Bat_Check || (LED_MASK & 0x04) || ((!KEY_CABLE_ST || batt_val_percent < 6)&& work_mode != MODE_USB)) )
    {
        LED_POWER_ON();
    }
    else 
    {
        LED_POWER_OFF();
    }
    power_save_mode = 1;
    entern_power_save_mode = 1;
    if(work_mode != MODE_USB)
    {
        TMR1_Disable();
    }
    tmos_stop_task(IC5283_taskID, IC5283_REFRESH_EVENT);
    tmos_stop_task(keydefine_taskID, KEYDEFINE_RESET_EVENT);
    if(work_mode == MODE_2_4G)
    {
        app_switch_samping_rate(125, RF_check_con_status(RF_CON_CONNECTED));
    }
}

/*******************************************************************************
 * @fn      peripheral_exit_power_save
 *
 * @brief   退出省电模式
 *
 * @return  None.
 */
void peripheral_exit_power_save()
{
    
    PRINT("退出省电模式\n");
    power_save_mode = 0;
    entern_power_save_mode =0;
    frequency_save_mode = 0;
    set_flash_flag = 0;
    LED_POWER_ON();
    LED_POWER_ON();
    TMR1_Enable();
    led_lvd_flag = 1;
    ch58x_led_controller_init(CH58X_LED_OUT_MODE_SINGLE, 24);
    tmos_start_reload_task(IC5283_taskID, IC5283_REFRESH_EVENT, 1600/60);
    tmos_start_reload_task(keydefine_taskID, KEYDEFINE_RESET_EVENT, 1600/250);
    // if(led_onoff )
    // {
    //     if(work_mode == MODE_2_4G)
    //     {
    //         app_switch_samping_rate(125, RF_check_con_status(RF_CON_CONNECTED));
    //     }
    // }
    // else 
    {
        if(work_mode == MODE_2_4G)
        {
            app_switch_samping_rate(1000, RF_check_con_status(RF_CON_CONNECTED));
        }
    }
}


/*******************************************************************************
 * @fn      peripheral_exit_power_save
 *
 * @brief   退出降频模式
 *
 * @return  None.
 */
void peripheral_exit_Frequency_save()
{
    PRINT("退出降频模式\n");
    power_save_mode = 0; 
    frequency_save_mode = 0;                                   
    TMR1_Enable();
    if(work_mode == MODE_2_4G)                                                                  
    {
        app_switch_samping_rate(1000, RF_check_con_status(RF_CON_CONNECTED));
    }
}
/******************************** endfile @ main ******************************/
/*******************************************************************************
 * @fn      peripheral_enter_power_save
 *
 * @brief   进入降频模式
 *
 * @return  None.
 */
void peripheral_enter_Frequency_save()
{
    PRINT("进入降频模式\n");
    power_save_mode = 1;
    frequency_save_mode = 1;   
    entern_power_save_mode = 1;
    if(work_mode != MODE_USB)
    {
        TMR1_Disable();
    }
    tmos_stop_task(IC5283_taskID, IC5283_REFRESH_EVENT);
    tmos_stop_task(keydefine_taskID, KEYDEFINE_RESET_EVENT);
    if(work_mode == MODE_2_4G)
    {
        app_switch_samping_rate(125, RF_check_con_status(RF_CON_CONNECTED));
    }
}

/*******************************************************************************
 * @fn      peripheral_exit_power_save
 *
 * @brief   退出关灯模式
 *
 * @return  None.
 */
void peripheral_exit_ledoff_save()
{
    PRINT("退出关灯模式\n");
    LED_POWER_ON();
    ch58x_led_controller_init(CH58X_LED_OUT_MODE_SINGLE, 24);
    memset(RGB_data_light,0,339);
    IC5283_send_data(RGB_data_light);
    ledoff_save_mode = 1;
    
   //tmos_start_reload_task(IC5283_taskID, IC5283_REFRESH_EVENT, 1600/60);
}
/******************************** endfile @ main ******************************/
