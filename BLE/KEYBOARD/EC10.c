/********************************** (C) COPYRIGHT *******************************
 * File Name          : EC10.c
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
#include "EC10.h"
#include "app.h"
#include "keyboard.h"
#include <keyscan.h>
#include "key_code.h"
#include "IC5283.h"
#include "key_function.h"
#include "nvs_flash.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
uint8_t Vol_Release_Cnt;
#define	VOL_RELEASE_CNT					5
#define	WHEEL_EN    1
volatile uint8_t wheel_value=0;
/*********************************************************************
 * GLOBAL TYPEDEFS
 */

/*********************************************************************
 * @fn      EC10_init
 *
 * @brief   EC10_init
 *
 * @return  null
 */
void EC10_init()
{
    GPIOB_ModeCfg(EC_A|EC_B ,GPIO_ModeIN_PU);
}

/*****************************************************************************
* Function		: Wheel1_Scan
* Description	: 编码器调节音量加减
* Input			: None
* Output		: None
* Return		: None
* Note			: None
* 00：A相低，B相低
* 01：A相高，B相低
* 10：A相低，B相高
* 11：A相高，B相高
*****************************************************************************/
__HIGH_CODE
void Wheel1_Scan(void)
{
#if WHEEL_EN 
    static uint8_t lastState = 0;
    static uint8_t currentState = 0;
    static int8_t counter = 0;
    const int8_t threshold = 2; // 灵敏度阈值，可调整


    // 读取当前状态（使用低位2位）
    currentState = 0;
    if(EC_A_ST != 0)
        currentState |= 0x01;
    if(EC_B_ST != 0)
        currentState |= 0x02;
    
    // 只有当状态变化时才处理
    if(currentState != lastState)
    {
        // 检测状态变化序列来确定方向
        // 标准EC11编码器状态序列:
        // 顺时针: 00→10→11→01→00
        // 逆时针: 00→01→11→10→00
        
        uint8_t stateChange = (lastState << 2) | currentState;
        
        switch(stateChange)
        {
            case 0b0001: // 00→01 - 逆时针第一步
            case 0b0111: // 01→11 - 逆时针第二步  
            case 0b1110: // 11→10 - 逆时针第三步 
            case 0b1000: // 10→00 - 逆时针完成
                counter--;
                break;
                
            case 0b0010: // 00→10 - 顺时针第一步
            case 0b1011: // 10→11 - 顺时针第二步
            case 0b1101: // 11→01 - 顺时针第三步
            case 0b0100: // 01→00 - 顺时针完成
                counter++;
                break;
        }
        
        lastState = currentState;
        if(counter >= threshold)
        {
			bmSendKBFlag = 1;
            if(nvs_flash_info.WHELL_Mode == 0)
            {
                bmSendConsumerFlag = 1;
                Vol_Release_Cnt = VOL_RELEASE_CNT;
                // bmKBMakeFlag = 1;	
                // key_index = 6;	
                // if(*(volatile uint8_t *)(API_KEY_ADDR + API_KEY_LEN*4 - 1) == 0xA5)
                // {			
                //     nKB_CR_Code = keyboard_api_pos_tab[key_index]);
                // }	
                // else
                // {
                //     nKB_CR_Code = keyboard_usage_tab[key_index];
                //     KB_FnFunction();							
                // }		
                bufKB_Consumer[1] = CSMKEY_VOLINC & 0xFF;
                bufKB_Consumer[2] = (CSMKEY_VOLINC >> 8) & 0xFF;
                trans_send_data(bufKB_Consumer, 3);
                keyscan_sleep_update();
                Vol_Release_Cnt = VOL_RELEASE_CNT;
                counter = 0;					

                // KB_WhellKeyReleaseSet(KEY_API_VOLINC,nKB_CR_Code);	
            }
            else
            {
                if(nvs_flash_info.led_light < LIGHT_MODE_MAX)
                {
                    nvs_flash_info.led_light ++;
                    LED_Light_Update();
                    nvs_flash_store();
                    if(nvs_flash_info.led_light == LIGHT_MODE_MAX)
                    {
                        IC5283_cfg_flash(3,0,255,0);
                    }
                }
                else
                {
                    IC5283_cfg_flash(3,0,255,0);
                }					 
            }
                counter = 0;					 
            }
            else if(counter <= -threshold)
            {
                bmSendKBFlag = 1;					
                if(nvs_flash_info.WHELL_Mode == 0)
                {			
                    // 逆时针旋转 - 音量减少
                    bufKB_Consumer[1] = CSMKEY_VOLDEC & 0xFF;
                    bufKB_Consumer[2] = (CSMKEY_VOLDEC >> 8) & 0xFF;
                    trans_send_data(bufKB_Consumer, 3);
                    keyscan_sleep_update();
                    Vol_Release_Cnt = VOL_RELEASE_CNT;
                    counter = 0;	
                //     bmSendConsumerFlag = 1;				  
                // // 逆时针旋转 - 音量减少
                // //            bufKB_Consumer[1] = CSMKEY_VOLDEC & 0xFF;
                // //            bufKB_Consumer[2] = (CSMKEY_VOLDEC >> 8) & 0xFF;
                // Vol_Release_Cnt = VOL_RELEASE_CNT;
                // bmKBMakeFlag = 1;	
                // key_index = 7;						
                // if(*(volatile uint8_t *)(API_KEY_ADDR + API_KEY_LEN*4 - 1) == 0xA5)
                // {			
                //     nKB_CR_Code = *(volatile uint8_t *)(API_KEY_ADDR + keyboard_api_pos_tab[key_index]);
                // }	
                // else
                // {
                //     nKB_CR_Code = keyboard_usage_tab[key_index];
                //     KB_FnFunction();							
                // }						

                //     KB_WhellKeyReleaseSet(KEY_API_VOLDEC,nKB_CR_Code);	
                }
                else
                {
                    if(nvs_flash_info.led_light > 1)
                    {
                        nvs_flash_info.led_light --;	
                        LED_Light_Update();
                        nvs_flash_store();
                        if(nvs_flash_info.led_light == 1)
                        {
                            IC5283_cfg_flash(3,0,255,0);
                        }
                    }
                    else
                    {
                        IC5283_cfg_flash(3,0,255,0);
                    }					    
                }
                counter = 0;					 
            }
        // 达到阈值时触发动作
        // if(counter >= threshold)
        // {
        //     // 顺时针旋转 - 音量增加
        //     bufKB_Consumer[1] = CSMKEY_VOLINC & 0xFF;
        //     bufKB_Consumer[2] = (CSMKEY_VOLINC >> 8) & 0xFF;
        //     trans_send_data(bufKB_Consumer, 3);
        //     keyscan_sleep_update();
        //     Vol_Release_Cnt = VOL_RELEASE_CNT;
        //     counter = 0;
        // }
        // else if(counter <= -threshold)
        // {
        //     // 逆时针旋转 - 音量减少
        //     bufKB_Consumer[1] = CSMKEY_VOLDEC & 0xFF;
        //     bufKB_Consumer[2] = (CSMKEY_VOLDEC >> 8) & 0xFF;
        //     trans_send_data(bufKB_Consumer, 3);
        //     keyscan_sleep_update();
        //     Vol_Release_Cnt = VOL_RELEASE_CNT;
        //     counter = 0;
        // }
    }

    
#endif
}
__HIGH_CODE
void Vol_Release_Fun(void)
{
	if(Vol_Release_Cnt != 0)
	{
		Vol_Release_Cnt --;
		if(Vol_Release_Cnt == 0)
		{
			bufKB_Consumer[1] = 0;
			bufKB_Consumer[2] = 0;
            trans_send_data(bufKB_Consumer, 3);			
		}
	}
}