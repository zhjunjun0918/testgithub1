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

// Task ID
uint8_t app_taskId = INVALID_TASK_ID;

uint8_t next_work_mode=0;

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

volatile uint32_t report_rate = 250;
#define USB_REPORT_RATE          (4000)

#define HEARTBEAT_LATENCY_MAX(a)    (a/30) // CH572做dongle
//#define HEARTBEAT_LATENCY_MAX(a)    (a/10) // 非CH572做dongle

#define SLEEP_RTC_COUNT(a)          (CAB_LSIFQ/a)
volatile uint32_t last_rtc_count = 0;
volatile uint32_t next_rtc_set = 0;
uint8_t packet_tx_complete = 1;
uint32_t heartbeat_latency = 0;
uint8_t heartbeat_complete = 1;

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

app_con_status_t app_con_status;

void get_diff_xy(uint8_t *data_x, uint8_t *data_y)
{
}

/*********************************************************************
 * @fn      mouse_8k_test
 *
 * @brief   mouse_8k_test
 *
 * @return  none
 */

__HIGH_CODE
void mouse_8k_test_process( void )
{
    static uint8_t cnt=0;
    uint8_t state=0;

    if(work_mode==MODE_USB)
    {
#if (USB_HS_MODE)
        if( USBHS_DevSleepStatus == 0x03 )
        {
            USBHS_Send_Resume();
            PRINT("Wake_up\n");
            DelayMs(5);
            return;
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
        }
#endif
    }
    else
    {
        if(mouse_scan_flag)
        {
            mouse_scan_flag = 0;
            if(work_mode==MODE_BLE)
            {
                access_weakup();
                tmos_start_reload_task(app_taskId, APP_BLE_MOUSE_DATA_EVT, 12);
            }
            else
            {
//                RF_weakup();
            }
        }
    }
    if(mouse_8k_flag)
    {
        tmos_memset(MS_Data_Pack, 0, 5);
        MS_Data_Pack[0]= 0x86;
        //画方
//        if(cnt%4==0)
//        {
//            MS_Data_Pack[3] = 0x20;
//        }
//        else if(cnt%4==1)
//        {
//            MS_Data_Pack[2] = 0x20;
//        }
//        else if(cnt%4==2)
//        {
//            MS_Data_Pack[3] = 0xE0;
//        }
//        else if(cnt%4==3)
//        {
//            MS_Data_Pack[2] = 0xE0;
//        }
        //画圆
        get_diff_xy(&MS_Data_Pack[3], &MS_Data_Pack[2]);

        if(work_mode==MODE_USB)
        {
#if (USB_HS_MODE)
            /* Load mouse data to endpoint 1 */
            state = USBHS_Endp_DataUp( DEF_UEP1, &MS_Data_Pack[1], 4, DEF_UEP_CPY_LOAD );
#else
            state = USB_mouse_report( &MS_Data_Pack[1], 4);
#endif
            }
        else if(work_mode==MODE_2_4G)
        {
            state = RF_send_data(MS_Data_Pack, 5);
        }
        else if(work_mode==MODE_BLE)
        {
            state = hidEmu_mouse_report(&MS_Data_Pack[1], 4);
        }
        if(!state)
        {
            tx_count++;
            cnt++;
            mouse_8k_flag = 0;

            last_mouse_data_idx = mouse_data_idx;
            mouse_data_idx++;
            if(mouse_data_idx>=3600)
                mouse_data_idx=0;
//            PRINT( "s %x\r\n",state );
        }
        else {
//            PRINT( "s %x\r\n",state );
        }
    }
}

/*********************************************************************
 * @fn      mouse_8k_test
 *
 * @brief   mouse_8k_test
 *
 * @return  none
 */
__HIGH_CODE
void mouse_8k_test( void )
{
    /* Initialize timer for Keyboard and mouse scan timing */

    nvs_flash_info.ble_idx = 0x01;  //演示切换到通道1

    if(work_mode==MODE_USB)
    {
        TMR0_TimerInit(FREQ_SYS / (USB_REPORT_RATE-1));
        TMR0_Enable();
        TMR0_ITCfg(ENABLE, TMR0_3_IT_CYC_END);
        PFIC_EnableIRQ(TMR0_IRQn);
    }
    PRINT( "mouse_8k_test Init OK!\r\n" );
}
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
    if(mode == MODE_BLE)
    {
        TMR0_Disable();
        keyboard_pilot_led_receive(0);
        tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
        tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
//        RFRole_SwitchMode(0);
        access_ctl_process( nvs_flash_info.ble_idx + CTL_MODE_BLE_1 - BLE_INDEX_1);
        tmos_start_reload_task(app_taskId, APP_BLE_MOUSE_DATA_EVT, 12);
    }
    else if(mode == MODE_2_4G)
    {
//        RFRole_SwitchMode(1);
        keyboard_pilot_led_receive(0);
        if(tmos_isbufset( nvs_flash_info.peer_mac, 0, 6 ))
        {
            peripheral_no_bond_cb();
        }
        else {
            RF_ReStart();
        }
        TMR0_Enable();
        tmos_stop_task(app_taskId, APP_BLE_MOUSE_DATA_EVT);
    }
    else
    {
        enum_check_flag = 0;
#if (USB_HS_MODE)
        USBHS_Device_Init(ENABLE);
#else
        KB_LED_Last_Status = 0xFF;
        USB_Init();
        PRINT("$$ %d\n",__LINE__);
        TMR0_Enable();
#endif
        tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
        tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
        tmos_stop_task(app_taskId, APP_BLE_MOUSE_DATA_EVT);
        keyscan_sleep_update();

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
    if(events & APP_IDEL_TIMEOUT_EVT)
    {
//        if(work_mode==MODE_BLE)
//        {
////            TMR0_Disable();
//            tmos_stop_task(app_taskId, APP_BLE_MOUSE_DATA_EVT);
//            // 演示进入睡眠
//            access_enter_idel_sleep();
////            access_enter_deep_sleep();
//        }
//        else if(work_mode==MODE_2_4G)
//        {
//            TMR0_Disable();
//            tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
//            tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
//            RF_enter_deep_sleep();
//        }
        return (events ^ APP_IDEL_TIMEOUT_EVT);
    }

    if(events & APP_BLE_MOUSE_DATA_EVT)
    {
        if(work_mode==MODE_BLE)
        {
//            static uint32_t cnt=0;
            key_scan_flag = 1;
//            cnt++;
//            if(cnt>=133)
//            {
//                LOG( "tx %d \r\n",tx_count);
//                cnt = 0;
//                tx_count=0;err_count=0;
//            }
        }
        return (events ^ APP_BLE_MOUSE_DATA_EVT);
    }

    if(events & APP_LOWPOWER_SEND_PACKET_EVT)
    {
        if(work_mode==MODE_2_4G)
        {
//             此处获取传感器数据或键盘扫描键值
            if(1)   //模拟采集到有效数据，或者无有效数据
//            if(0)     //模拟无有效数据
            {
                key_scan_flag = 1;
            }
        }
        return (events ^ APP_LOWPOWER_SEND_PACKET_EVT);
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
                if(tmos_get_task_timer(taskID, SBP_RF_DISCONNECT_EVT))
                {
                    RF_stop_connect(FALSE);
                    access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
                }
                else
                {
                    RF_stop_connect(TRUE);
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

//        PRINT("CABLE_ST %x \n",KEY_CABLE_ST);
        GPIOA_ModeCfg(KEY_BT|KEY_2_4G ,GPIO_ModeIN_PU);
        GPIOB_ModeCfg(KEY_CABLE|KEY_CHARGE ,GPIO_ModeIN_PU);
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

//        PRINT("%d\n",__LINE__);
        return (events ^ APP_MODE_CHECK_EVT);
    }

    if(events & APP_CHANGE_REPORT_EVT)
    {
//        static uint8_t temp=0;
//        temp++;
//        // 切换需要根据连接状态传参
//        if((temp%2)==1)
//        {
//            app_switch_report_rate(1000, RF_check_con_status(RF_CON_CONNECTED));
//        }
//        else {
//            app_switch_report_rate(125, RF_check_con_status(RF_CON_CONNECTED));
//        }
        return (events ^ APP_CHANGE_REPORT_EVT);
    }


    if(events & APP_SLEEP_EVENT)
    {
        if(work_mode==MODE_2_4G)
        {
        }
        return (events ^ APP_SLEEP_EVENT);
    }
    return 0;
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
    if(batt_val==0xFF)
    {
        return;
    }

    if(is_charge)
    {
        if(batt_val<batt_val_percent)
            batt_val = batt_val_percent;
    }
    else {
        if(batt_val>batt_val_percent)
            batt_val = batt_val_percent;
    }

    if(batt_val>100)
        batt_val = 100;

    if(batt_val>batt_val_percent)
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
    report_rate = 1000;
//    // 演示10秒切换一下上报率
//    tmos_start_reload_task(app_taskId, APP_CHANGE_REPORT_EVT, 16000);
    // 演示100ms检测一次是否发生模式切换
    tmos_start_reload_task(app_taskId, APP_MODE_CHECK_EVT, 160);
    app_switch_work_mode(work_mode);
    app_con_status = APP_CON_IDEL;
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
    // 20250522 修改蓝牙通道第一次上电未连接过设备时，自动进入配对
//    access_ctl_process(CTL_PAIRING);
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
    tmos_stop_task(app_taskId, APP_LOWPOWER_SEND_PACKET_EVT);
    tmos_stop_task(app_taskId, APP_SLEEP_EVENT);
    tmos_stop_task(app_taskId, APP_IDEL_TIMEOUT_EVT);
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
    keyscan_sleep_update();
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

/******************************** endfile @ main ******************************/
