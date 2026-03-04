/********************************** (C) COPYRIGHT *******************************
 * File Name          : manu.c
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
#include "hal.h"
#include "app.h"
#include "usb.h"
#include "rf.h"
#include "access.h"
#include "keyboard.h"
#include <keyscan.h>
#include "usb_desc.h"
#include "IC5283.h"
#include "manu.h"
#include "Led_display.h"
#include "Led_code.h"
#include "key_code.h"
#include "key_function.h"
#include "ota.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
uint8_t manu_taskID;
uint8_t bAPP_LED_Customize;
manu_buffer_t manu_buffer;
uint8_t rAPI_OnLineCnt ;
manu_TFT_buffer_t manu_TFT_buffer;
led_effect_t *led_effect_st;

uint8_t MANU_REPORT_ACK[3] = {MANU_HEAD_INPUT};
uint8_t manu_data_buf[EEPROM_BLOCK_SIZE] = {0};
uint8_t musicLed_Buf[256];
uint8_t baseinfo[MANU_FLASH_BASE_INFO_SIZE] = {0};
uint8_t gamemode[MANU_FLASH_GAME_MODE_SIZE] = {0};
uint8_t key_define[MANU_FLASH_KEY_DEFINE_SIZE] = {0};
uint8_t led_effect[64] = {0};
uint8_t led_custom[MANU_FLASH_LED_CUSTOM_SIZE] = {0};
uint8_t macro[MANU_FLASH_MACRO_SIZE] = {0};
uint8_t fn_combo[512] = {0};
uint8_t led_music_data[512] = {0};
uint8_t RF_CMD;
uint8_t PKT_SIZE ;
uint8_t led_bringht[512] = {0};
#if MODE_4K
#define RF_send_data rf_send_data
#endif
/*********************************************************************
 * @fn      manu_falsh_check
 *
 * @brief   manu_falsh_check
 *
 * @return  null
 */
uint8_t manu_falsh_check(uint8_t *pData, uint16_t len)
{
    if((pData[len-1] != 0x55) || (pData[len-2] != 0xAA))
    {
        return 0xFF;
    }
    return 0;
}

/*********************************************************************
 * @fn      manu_falsh_add_check
 *
 * @brief   manu_falsh_add_check
 *
 * @return  null
 */
void manu_falsh_add_check(uint8_t *pData, uint16_t len)
{
    pData[len-1] = 0x55;
    pData[len-2] = 0xAA;
}

/*********************************************************************
 * @fn      manu_falsh_read
 *
 * @brief   manu_falsh_read
 *
 * @return  null
 */
void manu_falsh_read_baseinfo(uint8_t *pData)
{
    EEPROM_READ(MANU_FLASH_BASE_INFO_ADDRESS, manu_data_buf, MANU_FLASH_BASE_INFO_SIZE);
    if( !manu_falsh_check(manu_data_buf, MANU_FLASH_BASE_INFO_SIZE))
    {
        tmos_memcpy(pData, manu_data_buf, MANU_FLASH_BASE_INFO_SIZE);
    }
    else
    {
        tmos_memset(pData, 0, MANU_FLASH_BASE_INFO_SIZE);
    }
}

void manu_falsh_read_gamemode(uint8_t *pData)
{
    EEPROM_READ(MANU_FLASH_GAME_MODE_1_ADDRESS, manu_data_buf, MANU_FLASH_GAME_MODE_SIZE);
    if( manu_falsh_check(manu_data_buf, MANU_FLASH_GAME_MODE_SIZE))
    {
        memcpy(gamemode, API_GM1_RESET_TAB, sizeof(API_GM1_RESET_TAB));
        manu_falsh_write_gamemode(gamemode);
        tmos_memcpy(pData, gamemode, MANU_FLASH_GAME_MODE_SIZE);
    }
    else
    {
        tmos_memcpy(pData, manu_data_buf, MANU_FLASH_GAME_MODE_SIZE);
    }
}

void manu_falsh_read_key_define(uint8_t *pData)
{
    EEPROM_READ(MANU_FLASH_KEY_DEFINE_1_ADDRESS, manu_data_buf, MANU_FLASH_KEY_DEFINE_SIZE);
    if( manu_falsh_check(manu_data_buf, MANU_FLASH_KEY_DEFINE_SIZE))
    {
        memcpy(key_define, API_KEY_RESET_TAB, sizeof(API_KEY_RESET_TAB));
        manu_falsh_write_key_define(key_define);
        tmos_memcpy(pData, key_define, MANU_FLASH_KEY_DEFINE_SIZE);
    }
    else
    {
        tmos_memcpy(pData, manu_data_buf, MANU_FLASH_KEY_DEFINE_SIZE);
    }
}

void manu_falsh_read_led_effect(uint8_t *pData)
{
    EEPROM_READ(MANU_FLASH_LED_EFFECT_1_ADDRESS+nvs_flash_info.profile*MANU_FLASH_LED_EFFECT_SPACE, manu_data_buf, MANU_FLASH_LED_EFFECT_SIZE);
    if( !manu_falsh_check(manu_data_buf, MANU_FLASH_LED_EFFECT_SIZE))
    {
        tmos_memcpy(pData, manu_data_buf, MANU_FLASH_LED_EFFECT_SIZE);
    }
    else
    {
        tmos_memset(pData, 0, MANU_FLASH_LED_EFFECT_SIZE);
    }
}

void manu_falsh_read_led_custom(uint8_t *pData)
{
    EEPROM_READ(MANU_FLASH_LED_CUSTOM_1_ADDRESS+nvs_flash_info.profile*MANU_FLASH_LED_CUSTOM_SPACE, manu_data_buf, MANU_FLASH_LED_CUSTOM_SIZE);
    if( !manu_falsh_check(manu_data_buf, MANU_FLASH_LED_CUSTOM_SIZE))
    {
        tmos_memcpy(pData, manu_data_buf, MANU_FLASH_LED_CUSTOM_SIZE);
    }
    else
    {
        tmos_memset(pData, 0, MANU_FLASH_LED_CUSTOM_SIZE);
    }
}

void manu_falsh_read_macro(uint8_t *pData)
{
    EEPROM_READ(MANU_FLASH_MACRO_ADDRESS, manu_data_buf, MANU_FLASH_MACRO_SIZE);

    if( manu_falsh_check(manu_data_buf, MANU_FLASH_MACRO_SIZE))
    {
        //tmos_memcpy(pData, manu_data_buf, MANU_FLASH_MACRO_SIZE);
        tmos_memset(pData, 0, MANU_FLASH_MACRO_SIZE);
    }
    else
    {
        memcpy(pData, manu_data_buf, MANU_FLASH_MACRO_SIZE);
    }
}

void manu_falsh_read_fn_combo(uint8_t *pData)
{
    EEPROM_READ(MANU_FLASH_FN_LAYER_ADDRESS, manu_data_buf, MANU_FLASH_FN_LAYER_SIZE);
    if( manu_falsh_check(manu_data_buf, MANU_FLASH_FN_LAYER_SIZE))
    {
        memcpy(fn_combo, API_FN_RESET_TAB, sizeof(API_FN_RESET_TAB));
        manu_falsh_write_fn_combo(fn_combo);
        tmos_memcpy(pData, fn_combo, MANU_FLASH_FN_LAYER_SIZE);
    }
    else
    {
        tmos_memcpy(pData, manu_data_buf, MANU_FLASH_FN_LAYER_SIZE);
    }
}
/*********************************************************************
 * @fn      manu_falsh_write
 *
 * @brief   manu_falsh_write
 *
 * @return  null
 */


void manu_falsh_write_gamemode(uint8_t *pData)
{
    tmos_memcpy(manu_data_buf, pData, MANU_FLASH_GAME_MODE_SIZE);
    manu_falsh_add_check(manu_data_buf, MANU_FLASH_GAME_MODE_SIZE);
    EEPROM_ERASE(MANU_FLASH_GAME_MODE_1_ADDRESS, EEPROM_PAGE_SIZE);
    EEPROM_WRITE(MANU_FLASH_GAME_MODE_1_ADDRESS, manu_data_buf, MANU_FLASH_GAME_MODE_SIZE);
}

void manu_falsh_write_key_define(uint8_t *pData)
{
    tmos_memcpy(manu_data_buf, pData, MANU_FLASH_KEY_DEFINE_SIZE);
    manu_falsh_add_check(manu_data_buf, MANU_FLASH_KEY_DEFINE_SIZE);
    EEPROM_ERASE(MANU_FLASH_KEY_DEFINE_1_ADDRESS, MANU_FLASH_KEY_DEFINE_SIZE);
    EEPROM_WRITE(MANU_FLASH_KEY_DEFINE_1_ADDRESS, manu_data_buf, MANU_FLASH_KEY_DEFINE_SIZE);

}

void manu_falsh_write_led_effect(uint8_t *pData)
{
    tmos_memcpy(manu_data_buf, pData, MANU_FLASH_LED_EFFECT_SIZE);
    manu_falsh_add_check(manu_data_buf, MANU_FLASH_LED_EFFECT_SIZE);
    EEPROM_ERASE(MANU_FLASH_LED_EFFECT_1_ADDRESS+nvs_flash_info.profile*MANU_FLASH_LED_EFFECT_SPACE, EEPROM_PAGE_SIZE);
    EEPROM_WRITE(MANU_FLASH_LED_EFFECT_1_ADDRESS+nvs_flash_info.profile*MANU_FLASH_LED_EFFECT_SPACE, manu_data_buf, MANU_FLASH_LED_EFFECT_SIZE);
}

void manu_falsh_write_led_custom(uint8_t *pData)
{
    tmos_memcpy(manu_data_buf, pData, MANU_FLASH_LED_CUSTOM_SIZE);
    manu_falsh_add_check(manu_data_buf, MANU_FLASH_LED_CUSTOM_SIZE);
    EEPROM_ERASE(MANU_FLASH_LED_CUSTOM_1_ADDRESS+nvs_flash_info.profile*MANU_FLASH_LED_CUSTOM_SPACE, MANU_FLASH_LED_CUSTOM_SIZE);
    EEPROM_WRITE(MANU_FLASH_LED_CUSTOM_1_ADDRESS+nvs_flash_info.profile*MANU_FLASH_LED_CUSTOM_SPACE, manu_data_buf, MANU_FLASH_LED_CUSTOM_SIZE);
}

void manu_falsh_write_macro(uint8_t *pData)
{
    tmos_memcpy(manu_data_buf, pData, MANU_FLASH_MACRO_SIZE);
    manu_falsh_add_check(manu_data_buf, MANU_FLASH_MACRO_SIZE);
    EEPROM_ERASE(MANU_FLASH_MACRO_ADDRESS, MANU_FLASH_MACRO_SIZE);
    EEPROM_WRITE(MANU_FLASH_MACRO_ADDRESS, manu_data_buf, MANU_FLASH_MACRO_SIZE);
}

void manu_falsh_write_fn_combo(uint8_t *pData)
{
    tmos_memcpy(manu_data_buf, pData, MANU_FLASH_FN_LAYER_SIZE);
    manu_falsh_add_check(manu_data_buf, MANU_FLASH_FN_LAYER_SIZE);
    EEPROM_ERASE(MANU_FLASH_FN_LAYER_ADDRESS, MANU_FLASH_FN_LAYER_SIZE);
    EEPROM_WRITE(MANU_FLASH_FN_LAYER_ADDRESS, manu_data_buf, MANU_FLASH_FN_LAYER_SIZE);

}

/*********************************************************************
 * GLOBAL TYPEDEFS
 */
uint16_t manu_process_event(uint8_t task_id, uint16_t events);

/*********************************************************************
 * @fn      manu_init
 *
 * @brief   manu_init
 *
 * @return  null
 */
void manu_init()
{
    uint8_t temp[256];
    manu_taskID = TMOS_ProcessEventRegister(manu_process_event);
    manu_falsh_read_baseinfo(baseinfo);
    manu_falsh_read_key_define(key_define);
    manu_falsh_read_led_effect(led_effect);
    manu_falsh_read_led_custom(led_custom);
    manu_falsh_read_macro(macro);
    manu_falsh_read_fn_combo(fn_combo);
    // EEPROM_READ(MANU_GM1_ADDRESS,temp,256);
    // if(temp[128] != 0x55 && temp[129] != 0xAA)
    // {
    //     memcpy(temp, USER_GM1_ROM_TAB_RESET, sizeof(USER_GM1_ROM_TAB_RESET));
    //     EEPROM_ERASE(MANU_GM1_ADDRESS, 0x100);
    //     EEPROM_WRITE(MANU_GM1_ADDRESS, temp, 0x100);
    // }
    // EEPROM_READ(MANU_GM2_ADDRESS,temp,256);
    // if(temp[128] != 0x55 && temp[129] != 0xAA)
    // {
    //     memcpy(temp, USER_GM2_ROM_TAB_RESET, sizeof(USER_GM2_ROM_TAB_RESET));
    //     EEPROM_ERASE(MANU_GM2_ADDRESS, 0x100);
    //     EEPROM_WRITE(MANU_GM2_ADDRESS, temp, 0x100);
    // }
    // EEPROM_READ(MANU_GM3_ADDRESS,temp,256);
    // if(temp[128] != 0x55 && temp[129] != 0xAA)
    // {
    //     memcpy(temp, USER_GM3_ROM_TAB_RESET, sizeof(USER_GM3_ROM_TAB_RESET));
    //     EEPROM_ERASE(MANU_GM3_ADDRESS, 0x100);
    //     EEPROM_WRITE(MANU_GM3_ADDRESS, temp, 0x100);
    // }
    led_effect_st = (led_effect_t *)&led_effect;
    
}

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
uint16_t manu_process_event(uint8_t task_id, uint16_t events)
{
//    PRINT("%d %x\n",task_id,events);
    if(events & MANU_RESET_EVENT)
    {
        SYS_ResetExecute();
        return events ^ MANU_RESET_EVENT;
    }

    if(events & MANU_RECEIVE_TIMEOUT_EVENT)
    {
        tmos_memset(&manu_buffer, 0, sizeof(manu_buffer_t));
        return events ^ MANU_RECEIVE_TIMEOUT_EVENT;
    }
    return 0;
}

/*********************************************************************
 * @fn      manu_wait_usb_ready
 *
 * @brief   manu_wait_usb_ready
 *
 * @return  null
 */
void manu_wait_usb_ready()
{
    uint8_t i=0;
    while(!USB_READY_FLAG)
    {
        mDelaymS(1);
        i++;
        if(i>10)
            break;
    }
}

/*********************************************************************
 * @fn      manu_ack
 *
 * @brief   manu_ack
 *
 * @return  null
 */
void manu_ack(uint8_t cmd, uint8_t state)
{
    MANU_REPORT_ACK[1] = cmd;
    MANU_REPORT_ACK[2] = state;
    manu_wait_usb_ready();
    USB_manufacturer_report(MANU_REPORT_ACK, 3);
    manu_wait_usb_ready();
    USB_manufacturer_report(MANU_REPORT_ACK, 0);
}

/*********************************************************************
 * @fn      manu_send
 *
 * @brief   manu_send
 *
 * @return  null
 */
__HIGH_CODE 
void manu_send(uint8_t *pData, uint16_t len)
{
    uint16_t send_len=0;
    uint8_t send_buf[32+1]={0};
    send_buf[0] = CMD_MANUFACTURER;
    if(work_mode == MODE_USB)
        len = DevEP5SIZE;
    else if(work_mode == MODE_2_4G)
        len = 32;
    // USB改为64字节后，不需要这里分包处理了，保留
    while(send_len<len)
    {
        if((len-send_len)>=DevEP5SIZE)
        {
            
            if(work_mode == MODE_USB)
            {
                manu_wait_usb_ready();
                USB_manufacturer_report(&pData[send_len], DevEP5SIZE);
                send_len += DevEP5SIZE;
            }
            else if(work_mode == MODE_2_4G)
            {
                tmos_memcpy(&send_buf[1], &pData[send_len], 32);
                send_len += 32;
                RF_send_data(send_buf, 33);
//                PRINT("manu_send\n");
            }
        }
        else
        {
            if(work_mode == MODE_USB)
            {
                manu_wait_usb_ready();
                USB_manufacturer_report(&pData[send_len], (len-send_len));
            }
            else if(work_mode == MODE_2_4G)
            {
                tmos_memcpy(&send_buf[1], &pData[send_len], (len-send_len));
                RF_send_data(send_buf, (len-send_len)+1);
            }
            send_len = len;
        }
    }
}
/*********************************************************************
 * @fn      manu_report
 *
 * @brief   manu_report
 *
 * @return  null
 */
void manu_report(uint8_t cmd, uint16_t addr, uint8_t *pData, uint8_t len)
{
    if(manu_buffer.cmd == MANU_CMD_R_LED_EFFECT)
    {
        pData[0] = LED_GetUserIndex(nvs_flash_info.led_user_mode);
        if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
        {
	        pData[1] = LED_BaseColour_TAB[nvs_flash_info.led_color_mode][0];
	        pData[2] = LED_BaseColour_TAB[nvs_flash_info.led_color_mode][1];
	        pData[3] = LED_BaseColour_TAB[nvs_flash_info.led_color_mode][2];
            pData[8] = 0;
        }
        else 
        {
            pData[1] = 255;
	        pData[2] = 255;
	        pData[3] = 255;
            pData[8] = 1;
        }
	    pData[9] = nvs_flash_info.led_light;
	    pData[10] = nvs_flash_info.led_speed;
        pData[11] = nvs_flash_info.f_LEDMoveLeft;

    }
    tmos_memset(manu_data_buf, 0, len + 8);
    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = cmd;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &pData[addr], len);
    manu_send(manu_data_buf, len+8);

}

/*********************************************************************
 * @fn      manu_report_baseinfo
 *
 * @brief   manu_report_baseinfo
 *
 * @return  null
 */
void manu_report_baseinfo(uint16_t addr, uint8_t len)
{
    baseinfo[0] = 0x40;    //设备总空间大小(单位KB)
    baseinfo[2] = 0;   //可存储宏资料的空间大小低字节 (单位64 bytes)
    baseinfo[3] = 0x0C;    //可存储宏资料的空间大小高字节 (单位64 bytes)
    baseinfo[4] = nvs_flash_info.usb_vid_pid[0];    //设备VID
    baseinfo[5] = nvs_flash_info.usb_vid_pid[1];    //设备VID
    baseinfo[6] = nvs_flash_info.usb_vid_pid[2];    //设备PID
    baseinfo[7] = nvs_flash_info.usb_vid_pid[3];    //设备PID
    baseinfo[8] = DEF_FILE_VERSION&0xFF;    //设备韧件版本号
    baseinfo[9] = (DEF_FILE_VERSION>>8)&0xFF;    //
    baseinfo[12] = 0x11;    //厂商编号
    baseinfo[13] = 0x00;    //
    baseinfo[14] = 0x17;    //产品编号
    baseinfo[15] = 0x00;    //
    // baseinfo[16] = 0x61;    //产品唯一识别码
    // baseinfo[17] = 0x01;    //
    baseinfo[16] = work_mode;    //0：USB 1：BT 模式 2：2.4G
    if(batt_val_percent > 100)
    batt_val_percent = 100;
    baseinfo[17] = batt_val_percent;    //电量信息0 ~ 100
    if(KEY_CABLE_ST)
    {
        baseinfo[18] =  0;//充电状态0：无充电  1：充电中  2：充满电
    }
    else {
        if(charge_full)
        {
            baseinfo[18] = 0;
        }
        else
        {
            baseinfo[18] = 0;
        }
    }
    baseinfo[21] = nvs_flash_info.profile;//当前Profile 0~3
    baseinfo[22] = 0; //轴体信息
    baseinfo[23] = 0; //轴体信息
    baseinfo[24] = 0xC8; //用户动画帧数
    baseinfo[62] = 0xAA;
    baseinfo[63] = 0x55;

    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = MANU_CMD_R_INFO;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &baseinfo[addr], len);
    manu_send(manu_data_buf, len+8);
}

/*********************************************************************
 * @fn      manu_report_gamemode
 *
 * @brief   manu_report_gamemode
 *
 * @return  null
 */
void manu_report_gamemode(uint16_t addr, uint8_t len)
{
//    gamemode[1] = 0;    //None: 00h, Option 1: Bit 0 (Disable Win key) Option 2: Bit 1 (Disable Alt + Tab) Option 3: Bit 2 (Disable Alt + F4)
//    gamemode[2] = 0;   //FN 按键使能；开: 1, 关: 0
//    gamemode[3] = 2;    //0: 不休眠0x02 1：1min 休眠 2：5min 休眠 3：30min 休眠
//    gamemode[4] = 2;    //1~5，对应5 级延迟，1 延迟最短
//    gamemode[5] = 3;    //0:125Hz 1:250Hz 2:500Hz 3:1000Hz 4:2000Hz 5:4000Hz 6:8000Hz
//    gamemode[6] = 0;    //0：Win 模式 1：Mac 模式
//    gamemode[62] = 0xAA;
//    gamemode[63] = 0x55;

    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = MANU_CMD_R_GAMEMODE;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &gamemode[addr], len);
    manu_send(manu_data_buf, len+8);
}

/*********************************************************************
 * @fn      manu_report_key_define
 *
 * @brief   manu_report_key_define
 *
 * @return  null
 */
void manu_report_key_define(uint16_t addr, uint8_t len)
{
//    EEPROM_READ(MANU_FLASH_KEY_DEFINE_1_ADDRESS, &manu_data_buf[8], MANU_FLASH_KEY_DEFINE_SIZE);

    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = MANU_CMD_R_KEY_DEFINE;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &key_define[addr], len);
    manu_send(manu_data_buf, len+8);
}

/*********************************************************************
 * @fn      manu_report_led_effect
 *
 * @brief   manu_report_led_effect
 *
 * @return  null
 */
void manu_report_led_effect(uint16_t addr, uint8_t len)
{
//    EEPROM_READ(MANU_FLASH_LED_EFFECT_1_ADDRESS, manu_flash_buf, MANU_FLASH_LED_EFFECT_SIZE);
    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = MANU_CMD_R_LED_EFFECT;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &led_effect[addr], len);
    manu_send(manu_data_buf, len+8);
}

/*********************************************************************
 * @fn      manu_report_led_custom
 *
 * @brief   manu_report_led_custom
 *
 * @return  null
 */
void manu_report_led_custom(uint16_t addr, uint8_t len)
{
//    EEPROM_READ(MANU_FLASH_LED_CUSTOM_1_ADDRESS, manu_flash_buf, MANU_FLASH_LED_CUSTOM_SIZE);
    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = MANU_CMD_R_LED_CUSTOM;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &led_custom[addr], len);
    manu_send(manu_data_buf, len+8);
}

/*********************************************************************
 * @fn      manu_report_macro
 *
 * @brief   manu_report_macro
 *
 * @return  null
 */
void manu_report_macro(uint16_t addr, uint8_t len)
{
//    EEPROM_READ(MANU_FLASH_MACRO_ADDRESS, manu_flash_buf, MANU_FLASH_MACRO_SIZE);
    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = MANU_CMD_R_MACRO;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &macro[addr], len);
    manu_send(manu_data_buf, len+8);
}

/*********************************************************************
 * @fn      manu_report_macro
 *
 * @brief   manu_report_macro
 *
 * @return  null
 */
void manu_report_key_fn_combo(uint16_t addr, uint8_t len)
{
//    EEPROM_READ(MANU_FLASH_MACRO_ADDRESS, manu_flash_buf, MANU_FLASH_MACRO_SIZE);
//    tmos_memset(manu_data_buf, 0, 512);
    manu_data_buf[0] = MANU_HEAD_INPUT;
    manu_data_buf[1] = MANU_CMD_R_KEY_FN_COMBO;
    manu_data_buf[2] = len;
    manu_data_buf[3] = addr&0xFF;
    manu_data_buf[4] = (addr>>8)&0xFF;
    tmos_memcpy(&manu_data_buf[8], &fn_combo[addr], len);
    manu_send(manu_data_buf, len+8);
}

/*********************************************************************
 * @fn      manu_set_gamemode
 *
 * @brief   manu_set_gamemode
 *
 * @return  null
 */
void manu_set_gamemode(uint16_t addr, uint8_t *pData, uint8_t len)
{
    tmos_memcpy(&gamemode[addr], pData, len);
    manu_falsh_write_gamemode(gamemode);
    
}

/*********************************************************************
 * @fn      manu_set_key_define
 *
 * @brief   manu_set_key_define
 *
 * @return  null
 */
void manu_set_key_define(uint16_t addr, uint8_t *pData, uint8_t len)
{
    tmos_memcpy(&key_define[addr], pData, len);
    PRINT("key_define %d\n",addr+len);
    if((addr+len)>=(MANU_FLASH_KEY_DEFINE_SIZE))
    {
        manu_falsh_write_key_define(key_define);
    }
}
uint8_t set_led;
/*********************************************************************
 * @fn      manu_set_led_effect
 *
 * @brief   manu_set_led_effect
 *
 * @return  null
 */
void manu_set_led_effect(uint16_t addr, uint8_t *pData, uint8_t len)
{
    tmos_memcpy(&led_effect[addr], pData, len);
    // set_led = 20;
    // manu_falsh_write_led_effect(led_effect);
    API_Param_Load();
}

/*********************************************************************
 * @fn      manu_set_led_custom
 *
 * @brief   manu_set_led_custom
 *
 * @return  null
 */
void manu_set_led_custom(uint16_t addr, uint8_t *pData, uint8_t len)
{
    tmos_memcpy(&led_custom[addr], pData, len);
    // if((addr+len)>=(MANU_FLASH_LED_CUSTOM_SIZE-8))
    if(manu_buffer.resv[0] == 0x01)    
    {
        manu_falsh_write_led_custom(led_custom);
        API_Param_Load();
    }
}

/*********************************************************************
 * @fn      manu_set_macro
 *
 * @brief   manu_set_macro
 *
 * @return  null
 */
void manu_set_macro(uint16_t addr, uint8_t *pData, uint8_t len)
{
    tmos_memcpy(&macro[addr], pData, len);
    PRINT("addr+len = %d\n",addr+len);
    if(manu_buffer.resv[0] == 0x01)
    {
        manu_falsh_write_macro(macro);
    }
}

/*********************************************************************
 * @fn      manu_set_fn_combo
 *
 * @brief   manu_set_fn_combo
 *
 * @return  null
 */
void manu_set_fn_combo(uint16_t addr, uint8_t *pData, uint8_t len)
{
    tmos_memcpy(&fn_combo[addr], pData, len);
    if(manu_buffer.resv[0] == 0x01)
    {
        manu_falsh_write_fn_combo(fn_combo);
    }
    
}

/*********************************************************************
 * @fn      manu_set_fn_combo
 *
 * @brief   manu_set_fn_combo
 *
 * @return  null
 */
void manu_set_muisic(uint16_t addr, uint8_t *pData, uint8_t len)
{
    tmos_memcpy(&led_music_data[addr], pData, len);
}
/*********************************************************************
 * @fn      manu_receive
 *
 * @brief   manu_receive
 *
 * @return  null
 */
void manu_receive(uint8_t *pData, uint8_t len)
{
    uint32_t *addr_temp;
    uint8_t musciPackNum,ledIndex,rKBDelayMode_temp;
    uint8_t length = pData[2];
    if(work_mode == MODE_USB)
    {
        if(len != DevEP5SIZE)
            return;
    }
    else {
        if(len != 32)
            return;
    }
//    if(!manu_buffer.header)
//    {
    tmos_memcpy(&manu_buffer, pData, len);    
    if(pData[1]  == MANU_CMD_W_KEY_FN_COMBO)
    {
        addr_temp = (uint8_t *)API_FN_RESET_TAB + (pData[3] + (pData[4]<<8));	
        for(int i = 0;i <length;i+=4)
        {
            if(pData[i+8] == 0 && pData[i+8+1] == 0  && pData[i+8+2] == 0 && pData[i+8+3] == 0)
            {
                memcpy(&manu_buffer.pData[i],addr_temp+i/4,4);
            }
        }
    }

    if(manu_buffer.cmd == MANU_RFCMD_W_LED_LINKAGE)
    {
        musciPackNum = LED_SNAKE_TAB_LEN/14 + (LED_SNAKE_TAB_LEN%14 ? 1:0);
        if(musciPackNum > 0)
        {
            musciPackNum--;
        }
    }
 
    if(work_mode == MODE_USB)
    {
        if(pData[1] != 0x10 && pData[1] != 0x32 )
		{
			if(f_MacroPlay == 1)
			{
				f_MacroPlay = 0;
                KB_API_MacroRelease();
			}
		}
    }
    else 
    {
        if(pData[1] != 0x10 && pData[1] != 0x35 )
		{
			if(f_MacroPlay == 1)
			{
				f_MacroPlay = 0;
                KB_API_MacroRelease();
			}
		}
    }
//        tmos_start_task(manu_taskID, MANU_RECEIVE_TIMEOUT_EVENT, 800);
//        return;
//    }
//    else
//    {
//        tmos_memcpy( (void *)(((uint32_t)&manu_buffer)+DevEP5SIZE), pData, len);
//        tmos_stop_task(manu_taskID, MANU_RECEIVE_TIMEOUT_EVENT);
//    }

//    PRINT("header %x \n",manu_buffer.header);
//    PRINT("len %x \n",manu_buffer.len);
    if(manu_buffer.header != MANU_HEAD_OUTPUT)
        return;
    // PRINT("%d\n",__LINE__);  
    if((manu_buffer.cmd >= MANU_CMD_W_GAMEMODE && manu_buffer.cmd <= MANU_CMD_W_KEY_FN_COMBO) &&  (led_mode == LED_PWR_MODE || led_mode == LED_RESET_MODE))
    {
        return;
    }
    switch(manu_buffer.cmd)
    {
        case MANU_CMD_START:
        {
            manu_ack(manu_buffer.cmd, MANU_STA_ACK);
            break;
        }
        case MANU_CMD_END:
        {
            manu_ack(manu_buffer.cmd, MANU_STA_ACK);
            break;
        }
        case MANU_CMD_RESET:
        {
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), manu_buffer.pData, manu_buffer.len);
            LED_reset_init();      
            if(work_mode != MODE_USB)
            {  
                Sleep_Mode = gamemode[3];
                PRINT("Sleep_Mode = %d\n",Sleep_Mode);
                keyscan_sleep_update();
                PRINT("$$ %d\n",__LINE__);
            }
            break;
        }
        case MANU_CMD_R_INFO:
        {
            PRINT("MANU_CMD_R_INFO\n");
            //manu_falsh_read_baseinfo(baseinfo);
            manu_report_baseinfo(manu_buffer.addr_L|(manu_buffer.addr_H<<8), manu_buffer.len);
            break;
        }

        case MANU_CMD_R_GAMEMODE:
        {
            PRINT("MANU_CMD_R_GAMEMODE %d\n");
            //manu_falsh_read_gamemode(gamemode);
            PRINT("gamemode[3] = %d,gamemode[4] = %d",gamemode[3],gamemode[4]);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), gamemode, manu_buffer.len);
            break;
        }

        case MANU_CMD_R_KEY_DEFINE:
        {
            PRINT("MANU_CMD_R_KEY_DEFINE %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            //manu_falsh_read_key_define(key_define);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), key_define, manu_buffer.len);
            break;
        }

        case MANU_CMD_R_LED_EFFECT:
        {
            PRINT("MANU_CMD_R_LED_EFFECT %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            //manu_falsh_read_led_effect(led_effect);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_effect, manu_buffer.len);
            break;
        }

        case MANU_CMD_R_LED_CUSTOM:
        {
            PRINT("MANU_CMD_R_LED_CUSTOM %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            //manu_falsh_read_led_custom(led_custom);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_custom, manu_buffer.len);
            break;
        }

        case MANU_CMD_R_MACRO:
        {
            PRINT("MANU_CMD_R_MACRO %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            //manu_falsh_read_macro(macro);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), macro, manu_buffer.len);
            break;
        }

        case MANU_CMD_R_KEY_FN_COMBO:
        {
            PRINT("MANU_CMD_R_KEY_FN_COMBO %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            
            //manu_falsh_read_fn_combo(fn_combo);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), fn_combo, manu_buffer.len);
            break;
        }

        case MANU_CMD_R_FN:
        {
            uint8_t fn_combo1[512] = {0};
            PRINT("MANU_CMD_R_FN %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            memcpy(fn_combo1, API_FN_RESET_TAB, sizeof(API_FN_RESET_TAB));
            //manu_falsh_read_fn_combo(fn_combo);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), fn_combo1, manu_buffer.len);
            break;
        }
        case 0:
        {
            PRINT("0 %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_music_data, manu_buffer.len);
            break;
        }

        case MANU_CMD_W_GAMEMODE:
        {
            PRINT("MANU_CMD_W_GAMEMODE %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            manu_set_gamemode(manu_buffer.addr_L|(manu_buffer.addr_H<<8),manu_buffer.pData,  manu_buffer.len);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), gamemode, manu_buffer.len);
            if(work_mode != MODE_USB)
            {
                Sleep_Mode = gamemode[3];
                keyscan_sleep_update();
            }
            rKBDelayMode_temp = rKBDelayMode;
            rKBDelayMode = gamemode[4];
            if(rKBDelayMode_temp > 1 && rKBDelayMode == 1)
            {
                KEY_SCAN_FREQ  = 8000;
                if(!nvs_flash_info.led_onoff)
                    TMR0_TimerInit(FREQ_SYS / KEY_SCAN_FREQ);
            }
            else if(rKBDelayMode_temp ==  1 && rKBDelayMode > 1)
            {
                KEY_SCAN_FREQ  = 1000;
                if(!nvs_flash_info.led_onoff)
                    TMR0_TimerInit(FREQ_SYS / KEY_SCAN_FREQ);
            }
            break;
        }

        case MANU_CMD_W_KEY_DEFINE:
        {
            PRINT("MANU_CMD_W_KEY_DEFINE %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            manu_set_key_define(manu_buffer.addr_L|(manu_buffer.addr_H<<8),manu_buffer.pData,  manu_buffer.len);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), key_define, manu_buffer.len);
            break;
        }

        case MANU_CMD_W_LED_EFFECT:
        {
            PRINT("MANU_CMD_W_LED_EFFECT %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            manu_set_led_effect(manu_buffer.addr_L|(manu_buffer.addr_H<<8),manu_buffer.pData,  manu_buffer.len);            
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_effect, manu_buffer.len);
            break;
        }

        case MANU_CMD_W_LED_CUSTOM:
        {
            PRINT("MANU_CMD_W_LED_CUSTOM %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            manu_set_led_custom(manu_buffer.addr_L|(manu_buffer.addr_H<<8),manu_buffer.pData,  manu_buffer.len);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_custom, manu_buffer.len); 
            break;
        }

        case MANU_CMD_W_MACRO:
        {
            PRINT("MANU_CMD_W_MACRO %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            manu_set_macro(manu_buffer.addr_L|(manu_buffer.addr_H<<8),manu_buffer.pData,  manu_buffer.len);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), macro, manu_buffer.len);
            break;
        }

        case MANU_CMD_W_KEY_FN_COMBO:
        {
            PRINT("MANU_CMD_W_KEY_FN_COMBO %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            manu_set_fn_combo(manu_buffer.addr_L|(manu_buffer.addr_H<<8),manu_buffer.pData,  manu_buffer.len);
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), fn_combo, manu_buffer.len);
            break;
        }
        
        case MANU_CMD_W_LED_LINKAGE:
        {
            if(led_mode == LED_RESET_MODE || led_mode == LED_PWR_MODE)
            {
                return;
            }
            //PRINT("MANU_CMD_W_LED_LINKAGE %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
            //manu_set_muisic(manu_buffer.addr_L|(manu_buffer.addr_H<<8),manu_buffer.pData,  manu_buffer.len);
            bAPP_LED_Customize = 1;
			rAPI_OnLineCnt = 30;
            for(int i=0;i<pData[2]/4;i++)
            {
                int j = keyboard_api_led_tab[pData[i*4 + 8]];
                if(j != LED_REC)
                {
                    if((j == LED_LEFTGUI && win_lock) ) //|| (j == LED_CAPSLOCK && (LED_MASK & CAP_MASK)
                    {
                        continue;
                    }
                    RGB_data_light[j*3] = (((pData[i*4+2 + 8] /2)*rLED_LightParam)>>8);
                    RGB_data_light[j*3 + 1] = (((pData[i*4+1 + 8] /2)*rLED_LightParam)>>8);
                    RGB_data_light[j*3 + 2] = (((pData[i*4+3 + 8]/2)*rLED_LightParam)>>8);
                } 
            }
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), manu_buffer.pData, manu_buffer.len);
            break;
        }
        // case MANU_CMD_R_LED_RGB:
        // {
        //     PRINT("MANU_CMD_R_LED_RGB %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
        //     for(uint8_t i=0;i<128;i++)
		// 	{
        //         uint8_t j = keyboard_api_led_tab[i];
        //         led_bringht[i*4+0] = i;
        //         led_bringht[i*4+1] = RGB_data_light[j*3];
        //         led_bringht[i*4+2] = RGB_data_light[j*3 + 1];
        //         led_bringht[i*4+3] = RGB_data_light[j*3 + 2];
		// 	}
        //     manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_bringht, manu_buffer.len);
        //     break;
        // }
        // case MANU_CMD_R_LED_RGB_RF :
        // {
        //     PRINT("MANU_CMD_R_LED_RGB_RF %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));
        //     for(uint8_t i =0 ; i < 14 ;i ++)
		// 	{
		// 		led_bringht[4 + i * 2] = KB_RFLedData[(pData[2] * 28) + i * 2];
		// 		led_bringht[4 + i * 2 + 1] = KB_RFLedData[(pData[2] * 28) + i * 2 + 1];						
		// 	}
		// 	led_bringht[3] = batt_val_percent;
        //     manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_bringht, manu_buffer.len);
        //     break;
        // }
        case MANU_RFCMD_W_LED_LINKAGE:
        {
            // PRINT("MANU_RFCMD_W_LED_LINKAGE %d\n",manu_buffer.addr_L|(manu_buffer.addr_H<<8));

            // for(int i=0;i<LED_COL_NUM;i++)
			// 		rMusic_LED.Value[i] = led_music_data[6+i];
            // bAPP_LED_Customize = 1;
			// rAPI_OnLineCnt = 50;
            // rMusic_LED.Mode = led_music_data[3];
			// rMusic_LED.BMode = led_music_data[4];
			// rMusic_LED.Light = led_music_data[5];
            // for(int i=0;i<LED_COL_NUM;i++)
			// 		rMusic_LED.Value[i] = led_music_data[6+i];
				
            // for(int i=0 ;i<LED_COL_NUM;i++)
            // {
            //     for(int j=0;j<6;j++)
            //     {
            //         int k = LED_POSITION_TAB[i][5-j];
            //         if(j<rMusic_LED.Value[i])
            //         {
            //             MusicLED_Switch(rMusic_LED.Mode,i,j,0);		
            //         }
            //         else
            //         {
            //             MusicLED_Switch(rMusic_LED.BMode,i,j,1);	
            //         }
            //     }
            // }
            if(led_mode == LED_RESET_MODE || led_mode == LED_PWR_MODE)
            {
                return;
            }
            bAPP_LED_Customize = 1;
            rAPI_OnLineCnt = 30;
            for(uint8_t j=0;j < 14; j++)
            {
                musicLed_Buf[(pData[2]*28)+j*2] = pData[4+j*2];
                musicLed_Buf[(pData[2]*28)+j*2+1] = pData[4+j*2+1];
            }
            if(pData[2] == musciPackNum)
            {
                for(uint8_t j=0;j<LED_SNAKE_TAB_LEN;j++)
                {
                    ledIndex = LED_SNAKE_TAB[j] ;
                    // if((ledIndex == LED_LEFTGUI && win_lock) ) //|| (ledIndex == LED_CAPSLOCK && (LED_MASK & CAP_MASK)
                    // {
                    //     continue;
                    // }
                    RGB_data_light[ledIndex*3] =((((((musicLed_Buf[j*2]&0x07)<<5) | ((musicLed_Buf[j*2+1]&0xE0)>>3)))*rLED_LightParam)>>8);
                    RGB_data_light[ledIndex*3 + 1] = ((((musicLed_Buf[j*2]&0xF8))*rLED_LightParam)>>8);
                    RGB_data_light[ledIndex*3 + 2] = (((((musicLed_Buf[j*2+1]&0x1F)<<3))*rLED_LightParam)>>8);		
                }
            }
            break;
        }
        case MANU_CMD_W_TFT_SYNC:
        {
            store_packet(manu_buffer.pData,pData);
            if(work_mode == MODE_2_4G)
                DelayMs(10);
            manu_report(manu_buffer.cmd, (manu_buffer.len << 8)|(manu_buffer.addr_L), manu_buffer.pData, manu_buffer.len);
            break;
        }
        default:
        {
            manu_report(manu_buffer.cmd, manu_buffer.addr_L|(manu_buffer.addr_H<<8), led_music_data, manu_buffer.len);
            break;
        }
    }
    tmos_memset(&manu_buffer, 0, sizeof(manu_buffer_t));
}
/******************************** endfile @rf ******************************/
__HIGH_CODE
void API_Param_Load(void)
{	
	bAPP_LED_Customize = 0;		
	
    if(led_mode != LED_GIF_MODE)
    {
        rLED_userTemp = nvs_flash_info.led_user_mode;
	    rLED_colourTemp = LED_SwitchMode_TAB[nvs_flash_info.led_user_mode][1];
    }
    nvs_flash_info.led_user_mode = LED_GetUser(led_effect[0]);
    nvs_flash_info.rDuty = led_effect[1];
    nvs_flash_info.gDuty = led_effect[2];
    nvs_flash_info.bDuty = led_effect[3]; 
    nvs_flash_info.colour = led_effect[8];       
    nvs_flash_info.led_light = led_effect[9];
	nvs_flash_info.led_color_mode = API_COLOUR_SET;
	LED_Light_Update();	
	LED_user_mode_switch();
	nvs_flash_info.led_speed = led_effect[10];
	f_LED_speed_update = 1;
	LED_Speed_Update();
    nvs_flash_info.f_LEDMoveLeft = 0;
	if(led_effect[11] == 1)
		nvs_flash_info.f_LEDMoveLeft = 1;
	else if(led_effect[11] == 2)
		nvs_flash_info.f_LEDMoveLeft = 1;      
    nvs_flash_store();
}

#define FLASH_PAGE_SIZE 256
#define FLASH_SECTOR_SIZE 4096
#define WRITE_THRESHOLD 512  // 新的写入阈值

uint8_t sector_buffer[FLASH_SECTOR_SIZE + 64];  // 缓冲区比扇区稍大
uint32_t buffer_offset = 0;                // 缓冲区当前偏移
uint32_t total_packets = 0;                // 已接收包计数
uint32_t current_sector = 0;
void store_packet(uint8_t *packet_data,uint8_t *data) {
    // 将数据包拷贝到缓冲区
    if(work_mode == MODE_USB) {
        PKT_SIZE = 56;
        memcpy(sector_buffer + buffer_offset, packet_data, PKT_SIZE);
        buffer_offset += PKT_SIZE;
    } else {
        PKT_SIZE = 24;
        memcpy(sector_buffer + buffer_offset, packet_data, PKT_SIZE);
        buffer_offset += PKT_SIZE;
    }

    
    // 缓冲区达到或超过4096字节
    if (buffer_offset >= WRITE_THRESHOLD) {
        total_packets ++;
        write_to_flash();
    }

    // 所有数据包接收完成
    if (((manu_buffer.len << 8)|(manu_buffer.addr_L)) == ((manu_buffer.addr_H << 8)|(manu_buffer.profile) - 1) ) {
        flush_remaining_data();
        current_sector = 0;
        buffer_offset = 0;
        total_packets=0;
        LED_GetGifData();
    }
    
}

void write_to_flash(void) {
    // 计算当前扇区编号（从0开始）
    uint8_t i ;
    uint32_t write_size;
    if (buffer_offset < WRITE_THRESHOLD) {
        write_size = buffer_offset;
    } else {
        write_size = WRITE_THRESHOLD;
    }
    uint32_t sector_internal_offset = (current_sector * WRITE_THRESHOLD) % FLASH_SECTOR_SIZE;
    uint32_t sector_num = current_sector * WRITE_THRESHOLD / FLASH_SECTOR_SIZE;
    uint32_t sector_addr = IMAGE_USER_START_ADD + sector_num * FLASH_SECTOR_SIZE;
    
    // 确保扇区已擦除
    if (sector_internal_offset == 0) {
        FLASH_ROM_ERASE(sector_addr, FLASH_SECTOR_SIZE);
        LED_GetGifData();
        i = FLASH_ROM_WRITE(sector_addr + sector_internal_offset, sector_buffer, write_size);
        
        // if(work_mode == MODE_2_4G)
        // DelayMs(10);//多等10ms
    }
    else
    {
    // 写入前4096字节数据
    i = FLASH_ROM_WRITE(sector_addr + sector_internal_offset, sector_buffer, write_size);
    }
    // 将超出4096字节的数据移回缓冲区开头
    uint32_t remaining_data = buffer_offset - write_size;
    if (remaining_data > 0) {
        memcpy(sector_buffer, sector_buffer + write_size, remaining_data);
    }
    buffer_offset = remaining_data;
    current_sector++;  // 移动到下一个扇区
}

void flush_remaining_data(void) {
    if (buffer_offset > 0) {
        // 计算当前扇区编号
        uint32_t sector_internal_offset = (current_sector * WRITE_THRESHOLD) % FLASH_SECTOR_SIZE;
        uint32_t sector_num = current_sector * WRITE_THRESHOLD / FLASH_SECTOR_SIZE;
        uint32_t sector_addr = IMAGE_USER_START_ADD + sector_num * FLASH_SECTOR_SIZE;
        
        // 擦除整个扇区
        if (sector_internal_offset == 0) {
        FLASH_ROM_ERASE(sector_addr, FLASH_SECTOR_SIZE);
        }
        // 写入前4096字节数据
        FLASH_ROM_WRITE(sector_addr + sector_internal_offset, sector_buffer, buffer_offset);
    }
}


