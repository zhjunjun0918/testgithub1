/********************************** (C) COPYRIGHT *******************************
 * File Name          : keyboard.c
 * Author             : Hikari
 * Version            : V1.0
 * Date               : 2024/01/18
 * Description        :
 *
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * SPDX-License-Identifier: Apache-2.0
 *******************************************************************************/

/******************************************************************************/
/* 头文件包含 */
#include <keyscan.h>
#include <app.h>
#include "hidkbd.h"
#include "hiddev.h"
#include "battservice.h"
#include "nvs_flash.h"
#include "keyboard.h"
#include "EC10.h"
#include "IC5283.h"
#include "access.h"
#include "manu.h"
#include "RF.h"
#include "usb_desc.h"
#include "ch58x_drv_ledc.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */

#define VBAT_INFO_DEBUG            1

uint8_t CHECK_BATE_CNT = 7;
uint8_t keyboard_taskID=0;
uint8_t vbat_info=0;
uint8_t keyboard_lock=0;
uint8_t last_peer_mac[6]={0};
uint8_t last_device_id=0;
signed short RoughCalib_Value = 0; // ADC粗调偏差值
/*********************************************************************
 * GLOBAL TYPEDEFS
 */

/*********************************************************************
 * @fn      keyboard_process_event
 *
 * @brief   keyboard 事件处理
 *
 * @param   task_id - 任务ID
 * @param   events  - 事件标志
 *
 * @return  未完成事件
 */
uint16_t keyboard_process_event(uint8_t task_id, uint16_t events)
{
    if(events & KEYBOARD_VBAT_INFO_EVENT)
    {
        vbat_info = keyboard_get_batt_info();
        CHECK_BATE_CNT++;
        if(CHECK_BATE_CNT >= 9)
        {
            CHECK_BATE_CNT = 0;
            app_update_batt_val(vbat_info, !KEY_CABLE_ST);
            if( work_mode == MODE_BT )
            {
                hidDevBattCB(BATT_LEVEL_NOTI_ENABLED);
            }
       }
        PRINT("bat： %d%%\n",batt_val_percent);
        PRINT("KEY_CABLE_ST = %x,KEY_CHARGE_ST = %x\n",KEY_CABLE_ST,KEY_CHARGE_ST);
        if(work_mode_cur != MODE_USB && work_mode == MODE_USB)
        work_mode_cur = MODE_USB;
        //当低于3.0V时进入关机状态
        if((!batt_val_percent)&&(KEY_CABLE_ST))
        {
            idel_sleep_flag = TRUE;
            tmos_stop_task(keyscan_taskID, IDEL_SLEEP_EVENT);
            tmos_stop_task(keyscan_taskID, DEEP_SLEEP_EVENT);
            if(work_mode == MODE_BLE)
            {
                AllKey_Release();
                access_enter_idel_sleep();
            }
            else if(work_mode == MODE_2_4G)
            {
                AllKey_Release();
                RF_enter_deep_sleep();
            }
//            PWR_PeriphWakeUpCfg( DISABLE, RB_SLP_RTC_WAKE, Long_Delay );
//            LowPower_Shutdown(0);
        }
        return events ^ KEYBOARD_VBAT_INFO_EVENT;
    }

    return 0;
}
/*******************************************************************************
 * @fn      mouse_init
 *
 * @brief   mouse_init
 *
 * @return  None.
 */
void keyboard_init()
{
    keyboard_taskID = TMOS_ProcessEventRegister(keyboard_process_event);
    GPIOB_ModeCfg(LED_CAP|LED_NUML, GPIO_ModeOut_PP_5mA);
    ADC_ExtSingleChSampInit(SampleFreq_8_or_4, ADC_PGA_0);
    RoughCalib_Value = ADC_DataCalib_Rough(); // 用于计算ADC内部偏差，记录到全局变量 RoughCalib_Value中
    PRINT("ADC RC =%d \n", RoughCalib_Value);
    keyboard_get_batt_info();
    keyboard_get_batt_info();
    keyboard_get_batt_info();
    keyboard_get_batt_info();
    //vbat_info = keyboard_get_batt_info();
    // 建议在连接之前就设初始值，否侧刚连上会随机显示值。
    batt_val_percent = 95;
   // app_update_batt_val(vbat_info, KEY_CABLE_ST);
    //每次电量改变后，需要调用此接口，将电量同步上报。
    //  hidDevBattCB(BATT_LEVEL_NOTI_ENABLED);
    batt = 1;
    tmos_start_reload_task(keyboard_taskID, KEYBOARD_VBAT_INFO_EVENT, GET_VBAT_INFO_INTERVAL);
}

/*********************************************************************
 * @fn      keyboard_disconnected
 *
 * @brief
 *
 * @return  none
 */
void keyboard_disconnected()
{
}
/*********************************************************************
 * @fn      keyboard_get_batt_info
 *
 * @brief   电源信息
 *
 * @return  none
 */
uint8_t keyboard_get_batt_info()
{
    uint16_t adcBuff[4];
    uint8_t ret;                                   //电量百分比
    uint8_t powerper;                                   //电量百分比
    static uint8_t lastper=0;                                   //上次电量百分比
    static uint8_t lastper_1=0;                                   //上2次电量百分比
    static uint8_t lastper_2=0;                                   //上3次电量百分比
    static uint8_t lastper_3=0;                                   //上4次电量百分比

                                                        //ADC采样通道需要和ADC引脚对应
    GPIOA_ModeCfg( VBAT_ADC_PIN, GPIO_ModeIN_Floating );  //浮空输入模式
    ADC_ChannelCfg( VBAT_ADC_CHANNAL );

    ADC_ExtSingleChSampInit( SampleFreq_8_or_4, ADC_PGA_0 );
    for(uint8_t i = 0; i < 4; i++)
    {
        adcBuff[i] = ADC_ExcutSingleConver() + RoughCalib_Value; // 连续采样
    }
    for(uint8_t i = 0; i < 4; i++)
    {
        adcBuff[i] = ADC_ExcutSingleConver() + RoughCalib_Value; // 连续采样
    }
#if VBAT_INFO_DEBUG
    PRINT("电压： %d %d %d %d\n",adcBuff[0],adcBuff[1],adcBuff[2],adcBuff[3]);
#endif
    adcBuff[0] = (adcBuff[0]+adcBuff[1]+adcBuff[2]+adcBuff[3]+2)/4;

    adcBuff[0] = (uint32_t)adcBuff[0] * 1050 / 2048;
#if VBAT_INFO_DEBUG                    //测量点电压
    PRINT("电阻电压： %d\n",adcBuff[0]);
#endif
    //电池电压
    adcBuff[0] = (uint32_t)adcBuff[0] * 3 / 1 - 80;
#if VBAT_INFO_DEBUG                       //电池电压
    PRINT("电池电压： %d\n",adcBuff[0]);
#endif
    
    if( adcBuff[0] <= 3000 )
    {
        powerper = 0;
    }
    else if( adcBuff[0] <= 3300 && adcBuff[0] > 3000 )
    {
        for( uint16_t i = 0; i <= 300; i += 60 )
        {
            if( adcBuff[0] < 3000 + i )
            {
                powerper = i/40;
                break;
            }
        }
    }
    else
    {
        uint8_t i;
        for( i = 0; i <= 100; i++ )
        {
            if( adcBuff[0] < 3300 + i * 8 )
            {
                powerper = i;
                break;
            }
        }
        if( i >= 100 )
        {
            powerper = 100;
        }
    }
#if VBAT_INFO_DEBUG
    PRINT("powerper： %d\n",powerper);
#endif
    if(lastper > 1)
    {
        powerper = (lastper+powerper+1)/2;
    }
    if(lastper_3!= 0)
    {
        ret = (lastper_3+lastper_2+lastper_1+lastper+powerper+2)/5;
    }
    else {
        ret = powerper;
    }
    lastper_3 = lastper_2;
    lastper_2 = lastper_1;
    lastper_1 = lastper;
    lastper = powerper;
#if VBAT_INFO_DEBUG
    PRINT("池子： %d %d %d %d %d\n",lastper_3,lastper_2,lastper_1,lastper,powerper);
    PRINT("电量： %d\n",ret);
#endif
    return powerper;
}
uint8_t LED_MASK;
/*********************************************************************
 * @fn      keyboard_fn_press_timeout
 *
 * @brief   keyboard_fn_press_timeout
 *
 * @return  none
 */
void keyboard_pilot_led_receive(uint8_t led)
{
    LED_MASK = led;
    if(led & CAP_MASK)
    {
        LED_CAP_ON();
    }
    else
    {
        LED_CAP_OFF();
    }

    if(led & NUM_MASK)
    {
        LED_NUML_ON();
    }
    else
    {
        LED_NUML_OFF();
    }
}

// /*********************************************************************
//  * @fn      keyboard_fn_press_timeout
//  *
//  * @brief   keyboard_fn_press_timeout
//  *
//  * @return  none
//  */
// void keyboard_fn_press_timeout(uint8_t key)
// {
//     PRINT("p t %x\n",key);
//     switch(key)
//     {
//         case 0x39://Caps Caps/Ctrl_L位置对调
//         {
// //            if(nvs_flash_info.caps_ctrl_mode)
// //            {
// //                nvs_flash_info.caps_ctrl_mode = 0;
// //            }
// //            else
// //            {
// //                nvs_flash_info.caps_ctrl_mode = 1;
// //            }
// //            nvs_flash_store();
//             break;
//         }
//         case 0x04://A Win系统(默认)——长按3S切换(A/S键白光闪烁3次）
//         {
//             if(nvs_flash_info.mac_mode != SYS_WIN)
//             {
//                 nvs_flash_info.mac_mode = SYS_WIN;
//                 nvs_flash_store();
//             }
//             IC5283_set_flash_key(LED_A_IDX);
//             IC5283_cfg_flash(3,128,128,255);
//             break;
//         }
//         case 0x16://S Mac系统——长按3S切换(A/S键白光闪烁3次）
//         {
//             if(nvs_flash_info.mac_mode != SYS_MAC)
//             {
//                 nvs_flash_info.mac_mode = SYS_MAC;
//                 nvs_flash_store();
//             }
//             IC5283_set_flash_key(LED_S_IDX);
//             IC5283_cfg_flash(3,128,128,255);
//             break;
//         }
//         case 0x14://Q
//                   //长按FN+Q组合键3秒进入配对，Q键灯光（对应蓝色）快速闪烁3HZ进入对码模式，连接成功后常亮2S，灯光恢复到正常灯效
//         {
//             if(work_mode==MODE_BT)
//             {
//                 access_ctl_process(CTL_MODE_BLE_1);
//                 access_pairing_process(CTL_MODE_BLE_1);
//             }
//             break;
//         }
//         case 0x1A://W
//         {
//             if(work_mode==MODE_BT)
//             {
//                 access_ctl_process(CTL_MODE_BLE_2);
//                 access_pairing_process(CTL_MODE_BLE_2);
//             }
//             break;
//         }
//         case 0x08://E
//         {
//             if(work_mode==MODE_BT)
//             {
//                 access_ctl_process(CTL_MODE_BLE_3);
//                 access_pairing_process(CTL_MODE_BLE_3);
//             }
//             break;
//         }
//         case 0x15://R
//         {
//             if(work_mode==MODE_2_4G)
//             {
//                 nvs_flash_info.rf_device_id = RF_ROLE_ID_INVALD;
//                 tmos_memset(nvs_flash_info.peer_mac, 0, 6);
//                 RF_ReStart();
//             }
//             break;
//         }
//         case 0x11://N 开启/关闭极致省电模式
//             //操作说明：整把键盘进入极致省电模式，关闭所有耗电功能，只维持最基本的键盘功能。备注：带断电记忆
//         {
//             if(nvs_flash_info.power_save_mode)
//             {
//                 nvs_flash_info.power_save_mode = 0;
//             }
//             else
//             {
//                 nvs_flash_info.power_save_mode = 1;
//             }
//             nvs_flash_store();
//             break;
//         }
//         case 0x13://P 长按3秒进入配对状态
//         {
//             if(work_mode==MODE_BT)
//             {
//                 access_ctl_process(CTL_PAIRING);
//             }
//             else if(work_mode==MODE_2_4G)
//             {
//                 nvs_flash_info.rf_device_id = RF_ROLE_ID_INVALD;
//                 tmos_memset(nvs_flash_info.peer_mac, 0, 6);
//                 RF_ReStart();
//             }
//             break;
//         }
//         case 0x29://ESC
//         {
//             // 按住FN＋ESC，长按3秒，键盘背光绿色闪烁3下，恢复出厂设置
//             EEPROM_ERASE(MANU_FLASH_BASE_INFO_ADDRESS, EEPROM_BLOCK_SIZE*3);
//             tmos_memset(baseinfo, 0, MANU_FLASH_BASE_INFO_SIZE);
//             tmos_memset(gamemode, 0, MANU_FLASH_GAME_MODE_SIZE);
//             tmos_memset(key_define, 0, MANU_FLASH_KEY_DEFINE_SIZE);
//             tmos_memset(led_effect, 0, 64);
//             tmos_memset(led_custom, 0, MANU_FLASH_LED_CUSTOM_SIZE);
//             tmos_memset(macro, 0, MANU_FLASH_MACRO_SIZE);
//             tmos_memset(fn_combo, 0, MANU_FLASH_MACRO_SIZE);

// //            if(work_mode == MODE_2_4G)
// //            {
// //                if(tmos_isbufset( nvs_flash_info.peer_mac, 0, 6 ))
// //                {
// //                    peripheral_no_bond_cb();
// //                }
// //                else {
// //                    RF_ReStart();
// //                }
// //            }
//             led_onoff = TRUE;
//             nvs_flash_info.caps_ctrl_mode = FALSE;
//             nvs_flash_info.mac_mode = FALSE;
//             nvs_flash_info.game_lock = FALSE;
//             nvs_flash_info.win_lock = FALSE;
//             nvs_flash_info.led_mode = LED_MODE_0;
//             nvs_flash_info.triangle_led_mode = 1;
//             nvs_flash_info.BLED_mode = BLED_mode_1;
//             nvs_flash_info.BLED_color = BLED_color_1;
//             nvs_flash_info.profile = 0;
//             nvs_flash_info.con_intval = 28;
//             nvs_flash_info.con_timeout = 600;
//             nvs_flash_info.usb_vid_pid[0] = DEF_USB_VID&0xFF;
//             nvs_flash_info.usb_vid_pid[1] = (DEF_USB_VID>>8)&0xFF;
//             nvs_flash_info.usb_vid_pid[2] = DEF_USB_PID&0xFF;
//             nvs_flash_info.usb_vid_pid[3] = (DEF_USB_PID>>8)&0xFF;
//             nvs_flash_info.capacitance = 5;
// //            nvs_flash_info.usb_prod_info_len = sizeof(nvs_flash_usb_prod_info);
// //            tmos_memcpy(nvs_flash_info.usb_prod_info, nvs_flash_usb_prod_info, nvs_flash_info.usb_prod_info_len);
// //            nvs_flash_info.ble_name_len = sizeof(nvs_flash_device_name)-1;
// //            tmos_memcpy(nvs_flash_info.ble_name_data, nvs_flash_device_name, nvs_flash_info.ble_name_len);
//             nvs_flash_store();

// #if BLE_RESET
//             nvs_flash_info.ble_idx = BLE_INDEX_1;
//             nvs_flash_info.ble_bond_flag = 0;
//             tmos_memset(nvs_flash_info.ble_irk_flag, 0, 6);
//             tmos_memset(nvs_flash_info.ble_addr_type, 0, 6);
//             nvs_flash_store();
//             ble.SNVAddr = BLE_SNV_ADDR;
//             GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
//             ble.SNVAddr = BLE_SNV_ADDR + 0x100;
//             GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
//             ble.SNVAddr = BLE_SNV_ADDR + 0x200;
//             GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
//             ble.SNVAddr = BLE_SNV_ADDR + 0x300;
//             GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
//             ble.SNVAddr = BLE_SNV_ADDR + 0x400;
//             GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
//             if(work_mode == MODE_BT)
//             {
//                 access_ctl_process(CTL_MODE_BLE_1);
//                 hidEmu_disconnect();
//                 hidEmu_adv_enable( DISABLE, FALSE );
//             }
// #endif
//             IC5283_cfg_flash(3,255,0,0);
//             break;
//         }
//     }
// }

// /*********************************************************************
//  * @fn      keyboard_fn_press
//  *
//  * @brief   keyboard_fn_press
//  *
//  * @return  none
//  */
// void keyboard_fn_press(uint8_t key)
// {
//     PRINT("p %x\n",key);
//     switch(key)
//     {
//         case 0x3A://F1
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//多媒体播放器 TODO ////我的电脑
//             {
//                 sys_data_byte[1] = 0x83; //0x94;
//                 sys_data_byte[2] = 0x01; //0x01
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//降低显示屏亮度
//             {
//                 sys_data_byte[1] = 0x70;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x3B://F2
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//计算器   ////浏览器主页 TODO
//             {
//                 sys_data_byte[1] = 0x92; //0x23;
//                 sys_data_byte[2] = 0x01; //0x01
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//加显示屏亮度
//             {
//                 sys_data_byte[1] = 0x6F;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x3C://F3
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)
//             {
// //                sys_data_byte[1] = 0x8A;//电子邮件
// //                sys_data_byte[2] = 0x01;
// //                trans_send_data(sys_data_byte,2+1);
//                 uint8_t key_data[8+1] = {0};
//                 // WIN+TAB
//                 key_data[0] = CMD_CLASS_KEYBOARD;
//                 key_data[1] = 0x08;
//                 key_data[3] = 0x2B;
//                 trans_send_data(key_data,8+1);
//                 if(work_mode==MODE_USB)
//                 {
//                     // USB没有缓存，等待上一包传完
//                     DelayMs(5);
//                 }
//                 key_data[1] = 0x00;
//                 key_data[3] = 0x00;
//                 trans_send_data(key_data,8+1);
//             }
//             else
//             {
//                 //多窗口显示
// //                sys_data_byte[1] = 0x92;
// //                sys_data_byte[2] = 0x02;
// //                trans_send_data(sys_data_byte,2+1);
//                 //开放任务控制
// //                sys_data_byte[1] = 0xA1;
// //                sys_data_byte[2] = 0x01;
//                 sys_data_byte[1] = 0x63;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x3D://F4
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)
//             {
// //                sys_data_byte[1] = //0x87;
// //                sys_data_byte[2] = 0x00;
// //                trans_send_data(sys_data_byte,2+1);
//                 uint8_t key_data[8+1] = {0};
//                 // WIN+E
//                 key_data[0] = CMD_CLASS_KEYBOARD;
//                 key_data[1] = 0x08;
//                 key_data[3] = 0x08;
//                 trans_send_data(key_data,8+1);
//                 if(work_mode==MODE_USB)
//                 {
//                     // USB没有缓存，等待上一包传完
//                     DelayMs(5);
//                 }
//                 key_data[1] = 0x00;
//                 key_data[3] = 0x00;
//                 trans_send_data(key_data,8+1);

//             }
//             else//返回桌面
//             {
// //                sys_data_byte[1] = 0xAA;
// //                sys_data_byte[2] = 0x01;
//                 sys_data_byte[1] = 0x76;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x3E://F5
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//上一曲
//             {
// //                sys_data_byte[1] = 0xB6;
// //                sys_data_byte[2] = 0x00;
// //                trans_send_data(sys_data_byte,2+1);

//                 //背光亮度减,调至整体背光关闭
//                 if(led_effect_st->light==LED_LIGHT_0)
//                 {
//     //                IC5283_white_flash(3);
//                 }
//                 else
//                 {
//                     led_effect_st->light+=LED_LIGHT_MAX-1;
//                     led_effect_st->light%=LED_LIGHT_MAX;;
//                     if(led_onoff == FALSE)
//                     {
//                         led_onoff = TRUE;
//                         nvs_flash_store();
//                     }
//                     manu_falsh_write_led_effect(led_effect);
//                 }
//             }
//             else// /
//             {
//                 //背光亮度减,调至整体背光关闭
//                 if(led_effect_st->light==LED_LIGHT_0)
//                 {
//     //                IC5283_white_flash(3);
//                 }
//                 else
//                 {
//                     led_effect_st->light+=LED_LIGHT_MAX-1;
//                     led_effect_st->light%=LED_LIGHT_MAX;;
//                     if(led_onoff == FALSE)
//                     {
//                         led_onoff = TRUE;
//                         nvs_flash_store();
//                     }
//                     manu_falsh_write_led_effect(led_effect);
//                 }
//             }
//             break;
//         }
//         case 0x3F://F6
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//下一曲
//             {
// //                sys_data_byte[1] = 0xB5;
// //                sys_data_byte[2] = 0x00;
// //                trans_send_data(sys_data_byte,2+1);

//                 //背光亮度加 所有模式下有效（）
//                 //调至极限时整体背光红色闪烁3次
//                 if(led_effect_st->light==LED_LIGHT_5)
//                 {
//                     IC5283_cfg_flash(3,0,255,0);
//                     if(led_onoff == FALSE)
//                     {
//                         led_onoff = TRUE;
//                         nvs_flash_store();
//                     }
//                 }
//                 else
//                 {
//                     led_effect_st->light++;
//                     led_effect_st->light%=LED_LIGHT_MAX;
//                     if(led_onoff == FALSE)
//                     {
//                         led_onoff = TRUE;
//                         nvs_flash_store();
//                     }
//                     manu_falsh_write_led_effect(led_effect);
//                 }
//             }
//             else// /
//             {
//                 //背光亮度加 所有模式下有效（0%-25%-50%-75%-100%默认）
//                 //调至极限时整体背光红色闪烁3次
//                 if(led_effect_st->light==LED_LIGHT_5)
//                 {
//                     IC5283_cfg_flash(3,0,255,0);
//                     if(led_onoff == FALSE)
//                     {
//                         led_onoff = TRUE;
//                         nvs_flash_store();
//                     }
//                 }
//                 else
//                 {
//                     led_effect_st->light++;
//                     led_effect_st->light%=LED_LIGHT_MAX;
//                     if(led_onoff == FALSE)
//                     {
//                         led_onoff = TRUE;
//                         nvs_flash_store();
//                     }
//                     manu_falsh_write_led_effect(led_effect);
//                 }
//             }
//             break;
//         }
//         case 0x40://F7
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//上一曲
//             {
//                 sys_data_byte[1] = 0xB6;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//上一曲
//             {
//                 sys_data_byte[1] = 0xB6;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x41://F8
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//暂停/播放
//             {
//                 sys_data_byte[1] = 0xCD;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//暂停/播放
//             {
//                 sys_data_byte[1] = 0xCD;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x42://F9
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//下一曲
//             {
//                 sys_data_byte[1] = 0xB5;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//下一曲
//             {
//                 sys_data_byte[1] = 0xB5;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x43://F10
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//静音
//             {
//                 sys_data_byte[1] = 0xE2;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//静音
//             {
//                 sys_data_byte[1] = 0xE2;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x44://F11
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN)//音量减
//             {
//                 sys_data_byte[1] = 0xEA;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//音量减
//             {
//                 sys_data_byte[1] = 0xEA;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }
//         case 0x45://F12
//         {
//             if(nvs_flash_info.mac_mode==SYS_WIN) //音量加
//             {
//                 sys_data_byte[1] = 0xE9;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             else//音量加
//             {
//                 sys_data_byte[1] = 0xE9;
//                 sys_data_byte[2] = 0x00;
//                 trans_send_data(sys_data_byte,2+1);
//             }
//             break;
//         }


//         case 0xE3://LWin 锁Win键
// //        case 0xE7://RWin 锁Win键
//         {
//             // 20250513 取消功能，改为三角
// //            nvs_flash_info.win_lock ^= TRUE;
//             break;
//         }
//         case 0x2B://屏蔽/开启按键宏
//         {
//             break;
//         }
//         case 0xF5://三角形指示灯颜色调节循环切换
//         {

//             break;
//         }
//         case 0x2F://【大括号左 切换旋钮背光灯效
//         {
//             nvs_flash_info.BLED_mode++;
//             nvs_flash_info.BLED_mode%=BLED_mode_MAX;
//             nvs_flash_store();
//             break;
//         }
//         case 0x30://】大括号右 切换旋钮背光颜色
//         {
//             nvs_flash_info.BLED_color++;
//             nvs_flash_info.BLED_color%=BLED_color_MAX;
//             nvs_flash_store();
//             break;
//         }


//         case 0x25://8* 灯光模式循环正向调节
//         {
//             break;
//         }
//         case 0x26://9( 灯光模式循环反向调节
//         {
//             break;
//         }
//         case 0x27://0） 背光灯效颜色切换
//         {
//             break;
//         }
//         case 0x2D:// -（退格键左边）
//         {
//             //两组灯光录制
//             break;
//         }
//         case 0x2E:// +（退格键左边）
//         {
//             //两组灯光录制
//             break;
//         }
//         case 0x56:// - 灯光自定义模式
//         {
//             //两组灯光录制
//             break;
//         }
//         case 0x57:// + 灯光自定义模式
//         {
//             //两组灯光录制
//             break;
//         }
//         case 0x52:// UP 背光亮度加
//         {
//             //背光亮度加 所有模式下有效（0%-25%-50%-75%-100%默认）
//             //调至极限时整体背光红色闪烁3次
//             if(led_effect_st->light==LED_LIGHT_5)
//             {
//                 IC5283_cfg_flash(3,0,255,0);
//                 if(led_onoff == FALSE)
//                 {
//                     led_onoff = TRUE;
//                     nvs_flash_store();
//                 }
//             }
//             else
//             {
//                 led_effect_st->light++;
//                 led_effect_st->light%=LED_LIGHT_MAX;
//                 if(led_onoff == FALSE)
//                 {
//                     led_onoff = TRUE;
//                     nvs_flash_store();
//                 }
//                 manu_falsh_write_led_effect(led_effect);
//             }
//             break;
//         }
//         case 0x51:// DOWN 背光亮度减
//         {
//             //背光亮度减,调至整体背光关闭
//             PRINT("####\n");
//             if(led_effect_st->light==LED_LIGHT_0)
//             {
// //                IC5283_white_flash(3);
//             }
//             else
//             {
//                 led_effect_st->light+=LED_LIGHT_MAX-1;
//                 led_effect_st->light%=LED_LIGHT_MAX;;
//                 if(led_onoff == FALSE)
//                 {
//                     led_onoff = TRUE;
//                     PRINT("B__________________\n");
//                     nvs_flash_store();
//                 }
//                 manu_falsh_write_led_effect(led_effect);
//             }
//             break;
//         }
//         case 0x50:// LEFT 背光速度减慢
//         {
//             //背光速度减慢 所有动态模式下有效，5档速度调节调至极限值
//             if(led_effect_st->speed==LED_SPEED_0)
//             {
//                 IC5283_cfg_flash(3,0,255,0);
//                 if(led_onoff == FALSE)
//                 {
//                     led_onoff = TRUE;
//                     nvs_flash_store();
//                 }
//             }
//             else
//             {
//                 led_effect_st->speed+=LED_SPEED_MAX-1;
//                 led_effect_st->speed%=LED_SPEED_MAX;
//                 if(led_onoff == FALSE)
//                 {
//                     led_onoff = TRUE;
//                     nvs_flash_store();
//                 }
//                 manu_falsh_write_led_effect(led_effect);
//             }
//             break;
//         }
//         case 0x4F:// RIGHT 背光速度加快
//         {
//             //背光速度加快 所有动态模式下有效，5档速度调节调至极限值
//             if(led_effect_st->speed==LED_SPEED_5)
//             {
//                 IC5283_cfg_flash(3,0,255,0);
//                 if(led_onoff == FALSE)
//                 {
//                     led_onoff = TRUE;
//                     nvs_flash_store();
//                 }
//             }
//             else
//             {
//                 led_effect_st->speed++;
//                 led_effect_st->speed%=LED_SPEED_MAX;
//                 if(led_onoff == FALSE)
//                 {
//                     led_onoff = TRUE;
//                     nvs_flash_store();
//                 }
//                 manu_falsh_write_led_effect(led_effect);
//             }
//             break;
//         }

//         case 0x14: //Q // Fn+Q/W/E分别为：蓝牙设备1，蓝牙设备2，蓝牙设备3
//            // 配对操作说明：Fn+Q/W/E为单切换蓝牙通道，切换到哪个通道哪个通道的按键亮蓝灯并且慢速闪烁，配对成功以后按住FN键，当前通道（Q/W/E）的按键亮白灯。
//         {
//             if(work_mode == MODE_BLE)
//             {
//                 access_ctl_process(CTL_MODE_BLE_1);
//             }
//             break;
//         }
//         case 0x1A: //W
//         {
//             if(work_mode == MODE_BLE)
//             {
//                 access_ctl_process(CTL_MODE_BLE_2);
//             }
//             break;
//         }
//         case 0x08: //E
//         {
//             if(work_mode == MODE_BLE)
//             {
//                 access_ctl_process(CTL_MODE_BLE_3);
//             }
//             break;
//         }
//         case 0x15: //R
//         {
// //            if(work_mode == MODE_BLE)
// //            {
// //                access_ctl_process(CTL_MODE_BLE_4);
// //            }
//             break;
//         }
//         case 0x17: //T
//         {
// //            if(work_mode == MODE_BLE)
// //            {
// //                access_ctl_process(CTL_MODE_BLE_5);
// //            }
//             break;
//         }
//         // 20250522 改查询电量为组合键：FN+B时查询当前电量
//         case 0x05: //B
//         {
//             key_fn_B_flag = 1;
//             break;
//         }
//         case 0x1B: //X
//         {
//             // 开启/关闭背光（保留系统指示灯）
//             // 操作说明：整把键盘进入省电模式，关闭所有背光功能，此状态下按其他灯光组合键也可恢复灯光

//             if(led_onoff == FALSE)
//             {
//                 led_onoff = TRUE;
//             }
//             else
//             {
//                 led_onoff = FALSE;
//             }
//             nvs_flash_store();
//             break;
//         }

//     }
// }

// /*********************************************************************
//  * @fn      keyboard_fn_release
//  *
//  * @brief   keyboard_fn_release
//  *
//  * @return  none
//  */
// void keyboard_fn_release(uint8_t key)
// {
//     PRINT("r %x\n",key);
//     switch(key)
//     {
//         case 0x3A://F1
//         case 0x3B://F2
//         case 0x3C://F3
//         case 0x3D://F4
//         case 0x3E://F5
//         case 0x3F://F6
//         case 0x40://F7
//         case 0x41://F8
//         case 0x42://F9
//         case 0x43://F10
//         case 0x44://F11
//         case 0x45://F12
//         {
//             sys_data_byte[1] = 0;
//             sys_data_byte[2] = 0;
//             trans_send_data(sys_data_byte,2+1);
//             break;
//         }
//         case 0x05: //B
//         {
//             key_fn_B_flag = 0;
//             break;
//         }
//     }
// }

// /*********************************************************************
//  * @fn      keyboard_ctrl_press
//  *
//  * @brief   keyboard_ctrl_press
//  *
//  * @return  none
//  */
// void keyboard_ctrl_press(uint8_t key)
// {
//     PRINT("c p %x\n",key);
//     switch(key)
//     {
//         // 蓝牙/2.4G一键对码
//         // 20250513 上一曲
//         case 0xF1:
//         {
// //            if(work_mode==MODE_BT)
// //            {
// //                access_ctl_process(CTL_PAIRING);
// //            }
// //            else if(work_mode==MODE_2_4G)
// //            {
// //                tmos_memset(nvs_flash_info.peer_mac, 0, 6);
// //                RF_ReStart();
// //            }
//             sys_data_byte[1] = 0xB6;
//             sys_data_byte[2] = 0x00;
//             trans_send_data(sys_data_byte,2+1);
//             break;
//         }
//         // 背光一键关闭/打开
//         // 20250513 下一曲
//         case 0xF2:
//         {
// //            if(led_onoff == FALSE)
// //            {
// //                led_onoff = TRUE;
// //                LED_POWER_OFF();
// //            }
// //            else
// //            {
// //                led_onoff = TRUE;
// //                LED_POWER_ON();
// //            }
//             sys_data_byte[1] = 0xB5;
//             sys_data_byte[2] = 0x00;
//             trans_send_data(sys_data_byte,2+1);
//             break;
//         }
//         // 游戏办公模式切换（游戏模式WIN键持续亮红灯）
//         // 注：游戏模式里屏蔽WIN/ALT+TAB/ALT+F4组合键功能
//         // 20250513 播放/暂停
//         case 0xF3:
//         {
// //            if(nvs_flash_info.game_lock == TRUE)
// //            {
// //                nvs_flash_info.game_lock = FALSE;
// //            }
// //            else
// //            {
// //                nvs_flash_info.game_lock = TRUE;
// //            }
// //            PRINT("game_lock %x\n",nvs_flash_info.game_lock);
//             sys_data_byte[1] = 0xCD;
//             sys_data_byte[2] = 0x00;
//             trans_send_data(sys_data_byte,2+1);
//             break;
//         }
//         // 计算器
//         case 0xF4:
//         {
//             uint8_t wheel_data[3];
//             wheel_data[0] = CMD_CONSUMER;
//             wheel_data[1] = 0x92;
//             wheel_data[2] = 0x01;
//             trans_send_data(wheel_data,3);
//             break;
//         }
//         // 全键盘锁定-解锁(20250513 三角按键：锁/解WIN键和APP键)
//         case 0xF5:
//         {
// //            keyboard_lock = keyboard_lock?0:1;
// //            if(keyboard_lock)
// //            {
// //                LED_POWER_OFF();
// //            }
// //            else
// //            {
// //                if(led_onoff)
// //                {
// //                    LED_POWER_ON();
// //                }
// //            }
//             nvs_flash_info.win_lock ^= TRUE;
//             break;
//         }
//         // 按下：静音/恢复音量
//         case 0xF6:
//         {
//             uint8_t wheel_data[3];
//             wheel_data[0] = CMD_CONSUMER;
//             wheel_data[1] = 0xE2;
//             wheel_data[2] = 0x00;
//             trans_send_data(wheel_data,3);
//             break;
//         }
//     }
// }

// /*********************************************************************
//  * @fn      keyboard_ctrl_release
//  *
//  * @brief   keyboard_ctrl_release
//  *
//  * @return  none
//  */
// void keyboard_ctrl_release(uint8_t key)
// {
//     PRINT("c r %x\n",key);
//     switch(key)
//     {
//         // 松开
//         case 0xF1:
//         case 0xF2:
//         case 0xF3:
//         case 0xF4:
//         case 0xF5:
//         {
//             uint8_t wheel_data[3];
//             wheel_data[0] = CMD_CONSUMER;
//             wheel_data[1] = 0x00;
//             wheel_data[2] = 0x00;
//             trans_send_data(wheel_data,3);
//             break;
//         }
//     }
// }

// /******************************** endfile @rf ******************************/
