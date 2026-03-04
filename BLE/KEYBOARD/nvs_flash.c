/********************************** (C) COPYRIGHT *******************************
 * File Name          : nvs_flash.c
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
#include "HAL.h"
#include "CH58x_common.h"
#include "nvs_flash.h"
#include "ch58x_drv_ledc.h"
#include "IC5283.h"
#include "Led_display.h"
#include "BLED.h"
#include "ota.h"
#include "manu.h"
#include "key_code.h"
#include "keyboard.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */


nvs_flash_info_t nvs_flash_info;

static const uint8_t nvs_flash_usb_prod_info[] = "USB Device";
// Device name
static CONST uint8_t nvs_flash_device_name[] = "HP-GT108 5.0$";

/*********************************************************************
 * @fn      nvs_flash_padding_check_sum
 *
 * @brief   nvs_flash_padding_check_sum
 *
 * @return  none
 */
__HIGH_CODE
static void nvs_flash_padding_check_sum(void)
{
    uint8_t i;
    uint8_t *p;
    p = (uint8_t*)&nvs_flash_info;
    nvs_flash_info.check_sum=0;
    for(i=0; i<sizeof(nvs_flash_info_t)-1; i++)
    {
        nvs_flash_info.check_sum += p[i];
    }
}

/*********************************************************************
 * @fn      nvs_flash_check_check_sum
 *
 * @brief   nvs_flash_check_check_sum
 *
 * @return  none
 */
static uint8_t nvs_flash_check_check_sum(void)
{
    uint8_t i;
    uint8_t *p;
    uint8_t temp=0;
    p = (uint8_t*)&nvs_flash_info;
    for(i=0; i<sizeof(nvs_flash_info_t)-1; i++)
    {
        temp += p[i];
    }
    if(temp!=nvs_flash_info.check_sum)
    {
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

/*********************************************************************
 * @fn      nvs_flash_store
 *
 * @brief   nvs_flash_store
 *
 * @return  none
 */
__HIGH_CODE
void nvs_flash_store(void)
{
    if(tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
    {
        if( !tmos_isbufset( last_peer_mac, 0, 6 ) )
        {
            nvs_flash_info.rf_device_id = last_device_id;
            tmos_memcpy(nvs_flash_info.peer_mac, last_peer_mac, 6);
            nvs_flash_padding_check_sum();
            EEPROM_ERASE(NVS_FLASH_INFO_ADDRESS, EEPROM_PAGE_SIZE);
            EEPROM_WRITE(NVS_FLASH_INFO_ADDRESS, &nvs_flash_info, sizeof(nvs_flash_info_t));
            tmos_memset(nvs_flash_info.peer_mac, 0, 6);
            return;
        }
    }
    //闪烁问题可以通过把flash放到LED中断里面写
    nvs_flash_padding_check_sum();
    EEPROM_ERASE(NVS_FLASH_INFO_ADDRESS, EEPROM_PAGE_SIZE);
    EEPROM_WRITE(NVS_FLASH_INFO_ADDRESS, &nvs_flash_info, sizeof(nvs_flash_info_t));
}

/*********************************************************************
 * @fn      nvs_flash_init
 *
 * @brief   初始化其他功能之前调用，确保使用的是flash中的数据。
 *
 * @return  none
 */
void nvs_flash_init(void)
{
    EEPROM_READ(NVS_FLASH_INFO_ADDRESS, &nvs_flash_info, sizeof(nvs_flash_info_t));
    if((nvs_flash_info.check_val_A != CHECK_VAL_A) || (nvs_flash_info.check_val_B != CHECK_VAL_B) ||
        (nvs_flash_check_check_sum() == FALSE))
    {
        EEPROM_READ(NVS_DFU_FLASH_INFO_ADDRESS, &nvs_flash_info, sizeof(nvs_flash_info_t));
        if((nvs_flash_info.check_val_A != CHECK_VAL_A) || (nvs_flash_info.check_val_B != CHECK_VAL_B) ||
            (nvs_flash_check_check_sum() == FALSE))
        {
            nvs_flash_info.check_val_A = CHECK_VAL_A;
            nvs_flash_info.check_val_B = CHECK_VAL_B;
            nvs_flash_info.led_onoff  = 0;
            nvs_flash_info.caps_ctrl_mode = FALSE;
            //nvs_flash_info.mac_mode = FALSE;
            nvs_flash_info.led_user_mode = LED_USER_ROLL;
            nvs_flash_info.led_light = USER_LIGHT_DEF;
            nvs_flash_info.led_speed = USER_SPEED_DEF;
            nvs_flash_info.led_color_mode = USER_COLOUR_DEF;
            nvs_flash_info.f_LEDMoveLeft = 0;
            nvs_flash_info.rOLED_user_mode = OLED_USER_MODE_DEF;
            nvs_flash_info.rOLED_colour_mode = OLED_USER_COLOUR_INDEX;
            nvs_flash_info.rOLED_LightMode = OLED_USER_LIGHT_DEF;
            nvs_flash_info.rOLED_SpeedMode = OLED_USER_SPEED_DEF;
            nvs_flash_info.f_OLEDMoveLeft = 0;
            nvs_flash_info.BLED_mode = BLED_USER_MODE_DEF;
            nvs_flash_info.BLED_color = BLED_USER_COLOUR_INDEX;
            nvs_flash_info.rBLED_LightMode = BLED_USER_LIGHT_DEF;
            nvs_flash_info.rBLED_SpeedMode = BLED_USER_SPEED_DEF;
            nvs_flash_info.BLED_off = 0;
            nvs_flash_info.f_OLEDStop = 0;
            nvs_flash_info.rOS_mode = 0; 
            nvs_flash_info.WHELL_Mode = 0;            
            nvs_flash_info.profile = 0;
            nvs_flash_info.ble_idx = BLE_INDEX_1;
            nvs_flash_info.ble_bond_flag = 0;
            memset(nvs_flash_info.ble_irk_flag, 0, 6);
            memset(nvs_flash_info.ble_addr_type, 0, 6);
            nvs_flash_info.ble_name_len = sizeof(nvs_flash_device_name)-1;
            memcpy(nvs_flash_info.ble_name_data, nvs_flash_device_name, nvs_flash_info.ble_name_len);
            nvs_flash_info.con_intval = 28;
            nvs_flash_info.con_timeout = 600;
            memset(nvs_flash_info.access_addr, 0, 4);
            nvs_flash_info.rf_device_id = 0;
            memset(nvs_flash_info.peer_mac, 0, 6);
            nvs_flash_info.usb_vid_pid[0] = USB_VID&0xFF;
            nvs_flash_info.usb_vid_pid[1] = (USB_VID>>8)&0xFF;
            nvs_flash_info.usb_vid_pid[2] = USB_PID&0xFF;
            nvs_flash_info.usb_vid_pid[3] = (USB_PID>>8)&0xFF;
            nvs_flash_info.capacitance = 5;
            nvs_flash_info.usb_prod_info_len = sizeof(nvs_flash_usb_prod_info);
            memcpy(nvs_flash_info.usb_prod_info, nvs_flash_usb_prod_info, nvs_flash_info.usb_prod_info_len);
        }
        else
        {
           PRINT("read DFU flash success!\n");
        }
        nvs_flash_store();
//        printf("\n");
//        for(uint8_t i = 0; i < sizeof(nvs_flash_info_t); i++)
//        {
//            printf("%02x ",((uint8_t *)&nvs_flash_info)[i]);
//        }
//        printf("\n");
//        printf("\n");
    }
    PRINT("peer mac ");
    for(uint8_t i = 0; i < 6; i++)
    {
        PRINT("%x ",nvs_flash_info.peer_mac[i]);
    }
    PRINT("\n");

    #define User_PRO_IS_APP_ADDR    0x7100
    uint8_t IAP_FLAG[4]={0};//0x01代表进入了boot下载过
    EEPROM_READ(0x7100 , IAP_FLAG , 4);
    nvs_flash_info.IAP_FLAG = IAP_FLAG[0];
    
    if(nvs_flash_info.IAP_FLAG)
    {
        IAP_FLAG[0]=0;
        EEPROM_ERASE(User_PRO_IS_APP_ADDR , EEPROM_PAGE_SIZE);
        EEPROM_WRITE(User_PRO_IS_APP_ADDR,IAP_FLAG,4);

        nvs_flash_info.IAP_FLAG = 0;
        nvs_flash_info.led_onoff  = 0;
        nvs_flash_info.caps_ctrl_mode = FALSE;
                //nvs_flash_info.mac_mode = FALSE;
        nvs_flash_info.led_user_mode = LED_USER_ROLL;
        nvs_flash_info.led_light = USER_LIGHT_DEF;
        nvs_flash_info.led_speed = USER_SPEED_DEF;
        nvs_flash_info.led_color_mode = USER_COLOUR_DEF;
        nvs_flash_info.f_LEDMoveLeft = 0;
        nvs_flash_info.BLED_mode = BLED_USER_MODE_DEF;
        nvs_flash_info.BLED_color = BLED_USER_COLOUR_INDEX;
        nvs_flash_info.rBLED_LightMode = BLED_USER_LIGHT_DEF;
        nvs_flash_info.rBLED_SpeedMode = BLED_USER_SPEED_DEF;
        nvs_flash_info.rOLED_user_mode = OLED_USER_MODE_DEF;
        nvs_flash_info.rOLED_colour_mode = OLED_USER_COLOUR_INDEX;
        nvs_flash_info.rOLED_LightMode = OLED_USER_LIGHT_DEF;
        nvs_flash_info.rOLED_SpeedMode = OLED_USER_SPEED_DEF;
        nvs_flash_info.f_OLEDMoveLeft = 0;
        nvs_flash_info.BLED_off = 0;
        nvs_flash_info.f_OLEDStop = 0;
        nvs_flash_info.profile = 0;
        nvs_flash_info.con_intval = 28;
        nvs_flash_info.con_timeout = 600;
        nvs_flash_info.capacitance = 5;
        nvs_flash_info.rOS_mode = 0;
        nvs_flash_info.WHELL_Mode = 0;
        nvs_flash_info.usb_prod_info_len = sizeof(nvs_flash_usb_prod_info);
        memcpy(nvs_flash_info.usb_prod_info, nvs_flash_usb_prod_info, nvs_flash_info.usb_prod_info_len);
        nvs_flash_info.ble_name_len = sizeof(nvs_flash_device_name)-1;
        memcpy(nvs_flash_info.ble_name_data, nvs_flash_device_name, nvs_flash_info.ble_name_len);
        nvs_flash_store();
        EEPROM_ERASE(MANU_FLASH_BASE_INFO_ADDRESS, EEPROM_BLOCK_SIZE*3);
        EEPROM_ERASE(MANU_FLASH_FN_LAYER_ADDRESS, 0x200);
        // EEPROM_ERASE(MANU_GM1_ADDRESS, 0x100);
    }
}

/******************************** endfile @ main ******************************/

