/* 头文件包含 */
#include "hal.h"
#include "CONFIG.h"
#include <rf.h>
#include <keyscan.h>
#include "IC5283.h"
#include "ch58x_drv_ledc.h"
#include "nvs_flash.h"
#include "access.h"
#include "hidkbd.h"
#include "app.h"
#include "manu.h"
#include "LED_Code.h"
#include "Led_display.h"
#include "key_code.h"
#include "keyscan.h"
#include "key_function.h"
#include "keyboard.h"
#include "usb.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */

// RGB_data 顺序 GRB
uint8_t IC5283_taskID=0;
uint8_t RGB_data[LED_NUM*3];
uint8_t RGB_data_light[LED_NUM*3];
#define IC5283_DATA_NUM     (LED_NUM*3+3)/4*3+10
uint32_t IC5283_data[IC5283_DATA_NUM] = {0};
uint8_t rPWM_DutyBuf[LED_NUM];
uint8_t set_flash_flag=0;
uint8_t set_flash_RGB_G=0;
uint8_t set_flash_RGB_R=0;
uint8_t set_flash_RGB_B=0;
uint8_t set_flash_key_idx=0;
uint8_t RPWM_Base_Buf[LED_NUM];
uint8_t GPWM_Base_Buf[LED_NUM];
uint8_t BPWM_Base_Buf[LED_NUM];
uint8_t  led_lvd_flag = 1; //低功耗灯闪处理
uint8_t coeff = 1;

#define BLINK_INT      8
#define PAIR_COEFF     1
#define CON_COEFF       2

#define LOW_POWER_BLINK_INT      LOW_FREQ


static uint8_t blink_cnt=0; //闪烁计数
uint8_t light_cnt=0; //常亮计数

uint8_t charge_full=1;
uint16_t charge_full_cnt = 0;
uint16_t sys_ARDN_cnt, sys_MAC_cnt,  sys_WIN_cnt = 0;
uint16_t charge_notfull_cnt = 0;
uint16_t charge_cnt=0;
uint8_t fLED_LVD;
/*********************************************************************
 * GLOBAL TYPEDEFS
 */

/*********************************************************************
 * @fn      IC5283_set_flash_key
 *
 * @brief   键盘灯闪烁配置
 *
 * @return  null
 */
void IC5283_set_flash_key(uint8_t idx)
{
    set_flash_key_idx = idx;
}

/*********************************************************************
 * @fn      IC5283_cfg_flash
 *
 * @brief   键盘灯闪烁配置
 *
 * @return  null
 */
void IC5283_cfg_flash(uint8_t count, uint8_t RGB_G, uint8_t RGB_R, uint8_t RGB_B )
{
    if(!nvs_flash_info.led_onoff)
    {
        set_flash_flag = 30*count;
        set_flash_RGB_G = RGB_G;
        set_flash_RGB_R = RGB_R;
        set_flash_RGB_B = RGB_B;
    }

}

/*********************************************************************
 * @fn      IC5283_special_effect_1_refresh
 *
 * @brief   键盘灯特效刷新，这里模拟随机彩色跑马灯
 *
 * @return  null
 */
void  LED_iPWMBuf_Update(void)
{
    uint8_t i,j;

    for(j =0;j<LED_SNAKE_TAB_LEN;j++)
	{
		i = LED_SNAKE_TAB[j];
        if(i == LED_LEFTGUI && win_lock)
        {
            if(win_lock)
            {
                RGB_data_light[LED_LEFTGUI * 3] = 128;
                RGB_data_light[LED_LEFTGUI * 3 + 1] = 128;
                RGB_data_light[LED_LEFTGUI * 3 + 2] = 128;
            }
            else
            {
                RGB_data_light[LED_LEFTGUI * 3] = 0;
                RGB_data_light[LED_LEFTGUI * 3 + 1] = 0;
                RGB_data_light[LED_LEFTGUI * 3 + 2] = 0;
            }
        }
        
        else if((i == LED_1)&&(f_Bat_Check))
		{
            if(batt_val_percent > 0 && batt_val_percent < 40)
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 255;
                RGB_data_light[i*3+2] = 0;

            }
			else if(batt_val_percent >= 40 )
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
            else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_2)&&(f_Bat_Check))
		{
			if(batt_val_percent >=20 && batt_val_percent < 40)
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 255;
                RGB_data_light[i*3+2] = 0;

            }
			else if(batt_val_percent > 40 )
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
            else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_3)&&(f_Bat_Check))
		{
			if(batt_val_percent >=30 && batt_val_percent < 40)
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 255;
                RGB_data_light[i*3+2] = 0;

            }
			else if(batt_val_percent > 40 )
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
            else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_4)&&(f_Bat_Check))
		{
			if(batt_val_percent >= 40)
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;

            }
			else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_5)&&(f_Bat_Check))
		{
			if(batt_val_percent >= 50)
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;

            }
			else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_6)&&(f_Bat_Check))
		{
			if(batt_val_percent >= 60)
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;

            }
			else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_7)&&(f_Bat_Check))
		{
			if(batt_val_percent >= 70)
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;

            }
			else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_8)&&(f_Bat_Check))
		{
			if(batt_val_percent >= 80)
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;

            }
			else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_9)&&(f_Bat_Check))
		{
			if(batt_val_percent >= 90)
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;

            }
			else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }
		}
		else if((i == LED_0)&&(f_Bat_Check))
		{
			if(batt_val_percent >= 95)
            {
                RGB_data_light[i*3] = 255;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;

            }
			else
            {
                RGB_data_light[i*3] = 0;
                RGB_data_light[i*3+1] = 0;
                RGB_data_light[i*3+2] = 0;
            }

		}
        else
        {
            if(bAPP_LED_Customize == 0)
            {
                
                if(led_mode == LED_RESET_MODE ||  led_mode == LED_PWR_MODE || (!f_Bat_Check && !fLED_LVD && !nvs_flash_info.led_onoff ))
                {
                    RGB_data_light[i*3] = ((GPWM_Base_Buf[i]*rPWM_DutyBuf[i]*rLED_LightParam)>>16);
                    RGB_data_light[i*3 + 1]  = ((RPWM_Base_Buf[i]*rPWM_DutyBuf[i]*rLED_LightParam)>>16);
                    RGB_data_light[i*3 + 2] = ((BPWM_Base_Buf[i]*rPWM_DutyBuf[i]*rLED_LightParam)>>16);
                }
                else
                {
                    RGB_data_light[i*3] = 0;
                    RGB_data_light[i*3 + 1] = 0;
                    RGB_data_light[i*3 + 2] = 0;
                }	    

            }
        }
        //LED_SetRFUpdate(i,RGB_data_light[i*3] ,RGB_data_light[i*3 + 1] ,RGB_data_light[i*3 + 2],j);    
	}
}


/*********************************************************************
 * @fn      IC5283_low_power_blink_refresh
 *
 * @brief   3.3V低电报警（低电指示灯，2秒一次红光闪烁指示），低电压期间会自动关闭背光
 *
 * @return  null
 */
uint8_t charge_notfull_led_cnt,charge_notfull_led_flag,sys_mode_led_cnt; 
__HIGH_CODE
void IC5283_low_power_blink_refresh()
{
    // 充电状态呈现红色，充满后绿灯常亮；
//    PRINT("batt %d, CABLE %x\n",batt_val_percent,KEY_CABLE_ST);
    GPIOB_ModeCfg(KEY_CABLE,GPIO_ModeIN_PU);
    GPIOB_ModeCfg(KEY_CHARGE,GPIO_ModeIN_PU);
    
    if(!KEY_CABLE_ST)
    {
        fLED_LVD = 0;
        if(batt_val_percent < 100)
        {
            charge_full_cnt = 0;
            RGB_data_light[LED_FN*3] = 0;
            RGB_data_light[LED_FN*3+1] = 255/2;
            RGB_data_light[LED_FN*3+2] = 0;
        }
        else if((batt_val_percent == 100) && charge_full_cnt<200)
        {             
            charge_full_cnt++;
            RGB_data_light[LED_FN*3] = 255/2;
            RGB_data_light[LED_FN*3+1] = 0;
            RGB_data_light[LED_FN*3+2] = 0;
        }
        if(KEY_CHARGE_ST)
        {
            charge_cnt++;
            if(charge_cnt>60)
            {
                charge_full = 1;
                charge_cnt = 0;
            }
        }
        else if((!KEY_CHARGE_ST))
        {
            charge_cnt++;
            if(charge_cnt>(60*5))
            {
                charge_full = 0;
                charge_cnt = 0;
            }
        }
        else
        {
            charge_cnt = 0;
        }
    } 
    else if(batt_val_percent<6)
    {
        static uint8_t blink_cnt=0;
        charge_full = 0;
            charge_cnt = 0;
            fLED_LVD = 1;
            blink_cnt++;
            //插上充电线会自动检测USB供电，背光才会被开启
            // 2秒一次红光闪烁指示
             if(blink_cnt<LOW_POWER_BLINK_INT)
             {
                 RGB_data_light[LED_FN*3] = 0;
                 RGB_data_light[LED_FN*3+1] = 255/2;
                 RGB_data_light[LED_FN*3+2] = 0;
             }
             else {
                 RGB_data_light[LED_FN*3] = 0;
                 RGB_data_light[LED_FN*3+1] = 0;
                 RGB_data_light[LED_FN*3+2] = 0;
             }
            if(blink_cnt>LOW_POWER_BLINK_INT*2)
            {
                blink_cnt = 0;
            }
        }
        else {
            // RGB_data_light[LED_FN*3] = 0;
            // RGB_data_light[LED_FN*3+1] = 0;
            // RGB_data_light[LED_FN*3+2] = 0;
            charge_full = 0;
            charge_cnt = 0;
            fLED_LVD = 0;
    }

    // 系统模式闪灯
    if( (SYS_ARDN_FLAG )&& sys_ARDN_cnt <= 200 )//&& batt_val_percent < 100&& charge_notfull_cnt < 610
    {
        static uint8_t blink_cnt=0;
        blink_cnt++;
        sys_ARDN_cnt ++;
        //插上充电线会自动检测USB供电，背光才会被开启
        // 2秒一次红光闪烁指示
        if(blink_cnt<30)
        {
            RGB_data_light[LED_Q*3] = 0;
            RGB_data_light[LED_Q*3+1] = 255/2;
            RGB_data_light[LED_Q*3+2] = 0;
        }
        else {
            RGB_data_light[LED_Q*3] = 0;
            RGB_data_light[LED_Q*3+1] = 0;
            RGB_data_light[LED_Q*3+2] = 0;
        }
        if(blink_cnt>30*2)
        {
            blink_cnt = 0;
            // sys_mode_cnt = 0;
        }
        if(sys_MAC_cnt == 200)
        {
            SYS_flag = 1;
        }
        // if((nvs_flash_info.rOS_mode == SYS_ANDR) sys_ARDN_cnt)
        //         {
        //             RGB_data_light[(LED_Q)*3+0] = 128;
        //             RGB_data_light[(LED_Q)*3+1] = 128;
        //             RGB_data_light[(LED_Q)*3+2] = 128;
        //         }
                // else if((nvs_flash_info.rOS_mode == SYS_WIN)&& SYS_flag   )
                // {
                //     RGB_data_light[(LED_W)*3+0] = 128;
                //     RGB_data_light[(LED_W)*3+1] = 128;
                //     RGB_data_light[(LED_W)*3+2] = 128;
                // }
                // else if((nvs_flash_info.rOS_mode == SYS_MAC)&& SYS_flag  )
                // {
                //     RGB_data_light[(LED_E)*3+0] = 128;
                //     RGB_data_light[(LED_E)*3+1] = 128;
                //     RGB_data_light[(LED_E)*3+2] = 128;
                // }

    }
    else if( (SYS_WIN_FLAG )&& sys_WIN_cnt <= 200 )//&& batt_val_percent < 100&& charge_notfull_cnt < 610
    {
        static uint8_t blink_cnt=0;
        blink_cnt++;
        sys_WIN_cnt ++;
        //插上充电线会自动检测USB供电，背光才会被开启
        // 2秒一次红光闪烁指示
        if(blink_cnt<30)
        {
            RGB_data_light[LED_W*3] = 0;
            RGB_data_light[LED_W*3+1] = 255/2;
            RGB_data_light[LED_W*3+2] = 0;
        }
        else {
            RGB_data_light[LED_W*3] = 0;
            RGB_data_light[LED_W*3+1] = 0;
            RGB_data_light[LED_W*3+2] = 0;
        }
        if(blink_cnt>30*2)
        {
            blink_cnt = 0;
            // sys_mode_cnt = 0;
           
        }
        if(sys_WIN_cnt == 200)
        {
            SYS_flag = 1;
        }
        

    }
    else if( (SYS_MAC_FLAG )&& sys_MAC_cnt <= 200 )//&& batt_val_percent < 100&& charge_notfull_cnt < 610
    {
        static uint8_t blink_cnt=0;
        blink_cnt++;
        sys_MAC_cnt ++;
        //插上充电线会自动检测USB供电，背光才会被开启
        // 2秒一次红光闪烁指示
        if(blink_cnt<30)
        {
            RGB_data_light[LED_E*3] = 0;
            RGB_data_light[LED_E*3+1] = 255/2;
            RGB_data_light[LED_E*3+2] = 0;
        }
        else {
            RGB_data_light[LED_E*3] = 0;
            RGB_data_light[LED_E*3+1] = 0;
            RGB_data_light[LED_E*3+2] = 0;
        }
        if(blink_cnt>30*2)
        {
            blink_cnt = 0;
            // sys_mode_cnt = 0;
            
        }
        if(sys_MAC_cnt == 200)
        {
            SYS_flag = 1;
        }

    }
    // else {
    //     SYS_WIN_FLAG = 0;
    //     SYS_MAC_FLAG = 0;
    //     // sys_MAC_cnt = 0;
    //     // sys_ARDN_cnt = 0;
    //     // sys_WIN_cnt = 0;
    //     SYS_ARDN_FLAG = 0;
    // }
   
}

/*********************************************************************
 * @fn      IC5283_pair_light_refresh
 *
 * @brief   配对相关灯效刷新
 *
 * @return  null
 */
__HIGH_CODE
void IC5283_pair_light_refresh()
{
    if(work_mode == MODE_BT)
    {
        uint8_t ble_state;
//        GAPRole_GetParameter(GAPROLE_STATE, &ble_state);
//        if(access_state.pairing_state || ((ble_state == GAPROLE_ADVERTISING)&&(!hidEmu_is_ble_bonded(con_work_mode))))
        if(app_con_status == APP_CON_PAIRING)
        {
            blink_cnt++;
            light_cnt = LOW_FREQ*3;
            // 配对状态 快速蓝光闪烁
            if(blink_cnt<PAIR_COEFF*BLINK_INT &&(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE))
            {
                if(con_work_mode == 1)
                {
                    RGB_data_light[(LED_1)*3+0] = 0;
                    RGB_data_light[(LED_1)*3+1] = 0;
                    RGB_data_light[(LED_1)*3+2] = 255;
                }
                else if(con_work_mode == 2)
                {
                    RGB_data_light[(LED_2)*3+0] = 0;
                    RGB_data_light[(LED_2)*3+1] = 0;
                    RGB_data_light[(LED_2)*3+2] = 255;
                }
                else if(con_work_mode == 3)
                {
                    RGB_data_light[(LED_3)*3+0] = 0;
                    RGB_data_light[(LED_3)*3+1] = 0;
                    RGB_data_light[(LED_3)*3+2] = 255;
                }

            }
            else if(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE){
                RGB_data_light[(LED_1+1-con_work_mode)*3+0] = 0;
                RGB_data_light[(LED_1+1-con_work_mode)*3+1] = 0;
                RGB_data_light[(LED_1+1-con_work_mode)*3+2] = 0;
            }
            if(blink_cnt>PAIR_COEFF*BLINK_INT*2)
            {
                blink_cnt = 0;
            }
        }
//        else if(ble_state == GAPROLE_CONNECTED)
        else if(app_con_status == APP_CON_CONNECTED)
        {
            if(light_cnt)
            {
                light_cnt--;
                if(con_work_mode == 1)
                {
                    RGB_data_light[(LED_1)*3+0] = 0;
                    RGB_data_light[(LED_1)*3+1] = 0;
                    RGB_data_light[(LED_1)*3+2] = 255;
                }
                else if(con_work_mode == 2)
                {
                    RGB_data_light[(LED_2)*3+0] = 0;
                    RGB_data_light[(LED_2)*3+1] = 0;
                    RGB_data_light[(LED_2)*3+2] = 255;
                }
                else if(con_work_mode == 3)
                {
                    RGB_data_light[(LED_3)*3+0] = 0;
                    RGB_data_light[(LED_3)*3+1] = 0;
                    RGB_data_light[(LED_3)*3+2] = 255;
                }
                

            }
        }
        // 20250516 改为只要没连接就闪烁
//                    else if(app_con_status == APP_CON_CONNECTING)
        else
        {
            blink_cnt++;
            light_cnt = LOW_FREQ*3;
            // 回连状态 通道的按键亮蓝灯并且慢速闪烁
            if(blink_cnt<CON_COEFF*BLINK_INT &&(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE))
            {

               if(access_state.ble_idx == 1)
                {
                    RGB_data_light[(LED_1)*3+0] = 0;
                    RGB_data_light[(LED_1)*3+1] = 0;
                    RGB_data_light[(LED_1)*3+2] = 255;
                }
                else if(access_state.ble_idx == 2)
                {
                    RGB_data_light[(LED_2)*3+0] = 0;
                    RGB_data_light[(LED_2)*3+1] = 0;
                    RGB_data_light[(LED_2)*3+2] = 255;
                }
                else if(access_state.ble_idx == 3)
                {
                    RGB_data_light[(LED_3)*3+0] = 0;
                    RGB_data_light[(LED_3)*3+1] = 0;
                    RGB_data_light[(LED_3)*3+2] = 255;
                }

            }
            else if(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE){
                RGB_data_light[(LED_1+1-access_state.ble_idx)*3+0] = 0;
                RGB_data_light[(LED_1+1-access_state.ble_idx)*3+1] = 0;
                RGB_data_light[(LED_1+1-access_state.ble_idx)*3+2] = 0;
            }
            if(blink_cnt>CON_COEFF*BLINK_INT*2)
            {
                blink_cnt = 0;
            }
        }
    }
    else if (work_mode == MODE_2_4G)
    {

//        else if(!RF_check_con_status(RF_CON_CONNECTED))
        // #ifdef Auto_Match
        // if(tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
        // #else
        if(app_con_status == APP_CON_PAIRING)
       // #endif
        {
            blink_cnt++;
            light_cnt = LOW_FREQ*3;
            // 配对状态 快速蓝光闪烁(20250519 改为绿灯闪烁)
            if(blink_cnt<PAIR_COEFF*BLINK_INT &&(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE))
            {
                RGB_data_light[(LED_GAT)*3+0] = 255;
                RGB_data_light[(LED_GAT)*3+1] = 0;
                RGB_data_light[(LED_GAT)*3+2] = 255;
            }
            else if(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE){
                RGB_data_light[(LED_GAT)*3+0] = 0;
                RGB_data_light[(LED_GAT)*3+1] = 0;
                RGB_data_light[(LED_GAT)*3+2] = 0;
            }
            if(blink_cnt>PAIR_COEFF*BLINK_INT*2)
            {
                blink_cnt = 0;
            }
        }
        else if(app_con_status!=APP_CON_CONNECTED)
        {
            blink_cnt++;
            light_cnt = LOW_FREQ*3;
            // 回连状态 通道的按键亮蓝灯并且慢速闪烁
            if(blink_cnt<CON_COEFF*BLINK_INT &&(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE))
            {
                RGB_data_light[(LED_GAT)*3+0] = 255;
                RGB_data_light[(LED_GAT)*3+1] = 0;
                RGB_data_light[(LED_GAT)*3+2] = 255;
            }
            else if(led_mode != LED_PWR_MODE && led_mode != LED_RESET_MODE){
                RGB_data_light[(LED_GAT)*3+0] = 0;
                RGB_data_light[(LED_GAT)*3+1] = 0;
                RGB_data_light[(LED_GAT)*3+2] = 0;
            }
            if(blink_cnt>CON_COEFF*BLINK_INT*2)
            {
                blink_cnt = 0;
            }
        }
        else
        {
            if(light_cnt)
            {
                light_cnt--; 
                RGB_data_light[(LED_GAT)*3+0] = 255;
                RGB_data_light[(LED_GAT)*3+1] = 0;
                RGB_data_light[(LED_GAT)*3+2] = 255;
            }
        }
    }
    else if (work_mode == MODE_USB)
    {
        // light_cnt = LOW_FREQ*2;
        if(light_cnt)
        {
            light_cnt--; 
            RGB_data_light[(LED_4)*3+0] = 128;
            RGB_data_light[(LED_4)*3+1] = 128;
            RGB_data_light[(LED_4)*3+2] = 128;
        }
       
    }
    else
    {
        light_cnt = 0;
    }
}


/*********************************************************************
 * @fn      IC5283_process_event
 *
 * @brief   IC5283 事件处理
 *
 * @param   task_id - 任务ID
 * @param   events  - 事件标志
 *
 * @return  未完成事件
 */
__HIGH_CODE
uint16_t IC5283_process_event(uint8_t task_id, uint16_t events)
{
//    PRINT("%d 4 %x\n",task_id,events);
    if(events & IC5283_REFRESH_EVENT)
    {
        //闪光控制
        
        if(set_flash_flag)
        {
            //闪一次白光 （20250512 整体闪烁改为自定义）
            
            set_flash_flag--;
            // if(f_RecordLED && set_flash_flag == 0)
            // {
            //     // set_flash_flag = 60;
            // }
            if((set_flash_flag<15))
            {
                if(set_flash_key_idx)
                {
                    RGB_data_light[set_flash_key_idx*3] = set_flash_RGB_G;
                    RGB_data_light[set_flash_key_idx*3+1] = set_flash_RGB_R;
                    RGB_data_light[set_flash_key_idx*3+2] = set_flash_RGB_B;
                }
                else
                {
                    if(f_RecordLED)
                    {
                        LED_CAP_ON();
                    }
                    else 
                    {
                        for(int i=0; i<((106)); i++)
                        {
                            RGB_data_light[i*3] = set_flash_RGB_G;
                            RGB_data_light[i*3+1] = set_flash_RGB_R;
                            RGB_data_light[i*3+2] = set_flash_RGB_B;
                        }
                    }

                }
            }
            else if((set_flash_flag>30)&&(set_flash_flag<45))
            {
                if(set_flash_key_idx)
                {
                    //LED_CAP_ON();
                    RGB_data_light[set_flash_key_idx*3] = set_flash_RGB_G;
                    RGB_data_light[set_flash_key_idx*3+1] = set_flash_RGB_R;
                    RGB_data_light[set_flash_key_idx*3+2] = set_flash_RGB_B;
                }
                else
                {
                    if(f_RecordLED)
                    {
                        LED_CAP_ON();
                    }
                    else 
                    {
                        for(int i=0; i<((106)); i++)
                        {
                            RGB_data_light[i*3] = set_flash_RGB_G;
                            RGB_data_light[i*3+1] = set_flash_RGB_R;
                            RGB_data_light[i*3+2] = set_flash_RGB_B;
                        }
                    }
                }
            }
            else if((set_flash_flag>60)&&(set_flash_flag<75))
            {
                if(set_flash_key_idx)
                {
                    RGB_data_light[set_flash_key_idx*3] = set_flash_RGB_G;
                    RGB_data_light[set_flash_key_idx*3+1] = set_flash_RGB_R;
                    RGB_data_light[set_flash_key_idx*3+2] = set_flash_RGB_B;
                }
                else
                {
                    if(f_RecordLED)
                    {
                        LED_CAP_ON();
                    }
                    else 
                    {
                        for(int i=0; i<((106)); i++)
                        {
                            RGB_data_light[i*3] = set_flash_RGB_G;
                            RGB_data_light[i*3+1] = set_flash_RGB_R;
                            RGB_data_light[i*3+2] = set_flash_RGB_B;
                        }
                    }
                }
            }
            else
            {
                if(set_flash_key_idx)
                {
                    RGB_data_light[set_flash_key_idx*3] = 0;
                    RGB_data_light[set_flash_key_idx*3+1] = 0;
                    RGB_data_light[set_flash_key_idx*3+2] = 0;
                }
                else
                {
                    if(f_RecordLED)
                    {
                        LED_CAP_OFF() ;
                    }
                    else 
                    {
                        for(int i=0; i<((106)); i++)
                        {
                            RGB_data_light[i*3] = 0;
                            RGB_data_light[i*3+1] = 0;
                            RGB_data_light[i*3+2] = 0;
                        }
                    }
                }

            }
            if(!set_flash_flag)
            {
                set_flash_key_idx = 0;
            }
            // 假设 低电报警状态灯 优先级 高于闪光控制
            IC5283_low_power_blink_refresh();
        }
        else
        {
            
           // 假设 低电报警状态灯 优先级 小于配对/连接 状态灯
            IC5283_low_power_blink_refresh();
            // 假设 Fn 按下 优先级 小于配对/连接 状态灯 ：Fn 按下，显示当前通道/系统，对应指示灯显白光,背光不灭
            if(bmFnMakeFlag)
            {

                //配对成功以后按住FN键，当前通道（Q/W/E）的按键亮白灯。R键背光展示为白色
                if(work_mode==MODE_BT)
                {
                    if(con_work_mode == 1)
                    {
                        RGB_data_light[(LED_1)*3+0] = 128;
                        RGB_data_light[(LED_1)*3+1] = 128;
                        RGB_data_light[(LED_1)*3+2] = 128;
                    }
                    else if(con_work_mode == 2)
                    {
                        RGB_data_light[(LED_2)*3+0] = 128;
                        RGB_data_light[(LED_2)*3+1] = 128;
                        RGB_data_light[(LED_2)*3+2] = 128;
                    }
                    else if(con_work_mode == 3)
                    {
                        RGB_data_light[(LED_3)*3+0] = 128;
                        RGB_data_light[(LED_3)*3+1] = 128;
                        RGB_data_light[(LED_3)*3+2] = 128;
                    }
                }
                else if(work_mode==MODE_2_4G)
                {
                    RGB_data_light[(LED_GAT)*3+0] = 128;
                    RGB_data_light[(LED_GAT)*3+1] = 128;
                    RGB_data_light[(LED_GAT)*3+2] = 128;
                }
                else if(work_mode==MODE_USB)
                {
                    RGB_data_light[(LED_4)*3+0] = 128;
                    RGB_data_light[(LED_4)*3+1] = 128;
                    RGB_data_light[(LED_4)*3+2] = 128;
                }

                if((nvs_flash_info.rOS_mode == SYS_ANDR) && SYS_flag )
                {
                    RGB_data_light[(LED_Q)*3+0] = 128;
                    RGB_data_light[(LED_Q)*3+1] = 128;
                    RGB_data_light[(LED_Q)*3+2] = 128;
                }
                else if((nvs_flash_info.rOS_mode == SYS_WIN)&& SYS_flag   )
                {
                    RGB_data_light[(LED_W)*3+0] = 128;
                    RGB_data_light[(LED_W)*3+1] = 128;
                    RGB_data_light[(LED_W)*3+2] = 128;
                }
                else if((nvs_flash_info.rOS_mode == SYS_MAC)&& SYS_flag  )
                {
                    RGB_data_light[(LED_E)*3+0] = 128;
                    RGB_data_light[(LED_E)*3+1] = 128;
                    RGB_data_light[(LED_E)*3+2] = 128;
                }

            }
            // 配对/连接 状态灯 蓝色灯光慢闪1HZ，持续10S，进入回连状态，回连成功后常亮2S，灯光恢复到正常灯效
            IC5283_pair_light_refresh();
        }
        if(coeff)
        {   
            LED_POWER_ON();
            coeff = 0;
        }
        IC5283_send_data(RGB_data_light);
        return events ^ IC5283_REFRESH_EVENT;
    }

    return 0;
}

/*********************************************************************
 * @fn      IC5283_init
 *
 * @brief   IC5283_init
 *
 * @return  null
 */
__HIGH_CODE
void IC5283_init()
{
    IC5283_taskID = TMOS_ProcessEventRegister(IC5283_process_event);
    LED_Init();
    //led clk
    GPIOA_ModeCfg( GPIO_Pin_4, GPIO_ModeIN_PU );
    //led data
    //LED 0
    GPIOA_ModeCfg( LED_DATA, GPIO_ModeOut_PP_5mA );
    GPIOA_ModeCfg( LED_POWER, GPIO_ModeOut_PP_20mA );
    LED_POWER_ON();//上电推灯前再开电源
    //配置分频和模式选择
    ch58x_led_controller_init(CH58X_LED_OUT_MODE_SINGLE, 24);
    LED_DISABLE();
    PFIC_EnableIRQ(LED_IRQn);
    GPIOPinRemap(ENABLE, RB_PIN_PWMX);
    PWMX_CLKCfg(4);                                    // cycle = 4/Fsys
    PWMX_CycleCfg(PWMX_Cycle_64);                     // 周期 = 64*cycle
//    PWMX_ACTOUT(CH_PWM4, (32), High_Level, ENABLE);
    tmos_start_reload_task(IC5283_taskID, IC5283_REFRESH_EVENT, 1600/LOW_FREQ);
}

/*********************************************************************
 * @fn      IC5283_transfer_data
 *
 * @brief   IC5283_transfer_data
 *
 * @return  none
 */
__HIGH_CODE
uint32_t IC5283_transfer_data(uint8_t RGB)
{
    uint32_t IC5283_data=0;
    uint8_t i;
    for(i=0 ;i<8; i++)
    {
        IC5283_data <<= 3;
        IC5283_data |= (RGB>>(7-i))&1;
    }
    IC5283_data <<= 1;
    IC5283_data |= IC5283_DATA_MASK;
    return IC5283_data;
}

/*********************************************************************
 * @fn      IC5283_transfer_RGB
 *
 * @brief   IC5283_transfer_RGB
 *
 * @return  none
 */
__HIGH_CODE
void IC5283_transfer_RGB(uint8_t *pIn, uint32_t *pOut, uint32_t led_num)
{
    uint32_t data[4]={0};
    uint32_t i,j;
    for(i=0; i<(led_num*3/4); i++)
    {
        data[0] = IC5283_transfer_data(pIn[i*4+0]);
        data[1] = IC5283_transfer_data(pIn[i*4+1]);
        data[2] = IC5283_transfer_data(pIn[i*4+2]);
        data[3] = IC5283_transfer_data(pIn[i*4+3]);

        pOut[i*3+0] = ((data[1]<<8)&0xFF000000) | ((data[0]<<16)&0xFF0000) | ((data[0])&0xFF00) | ((data[0]>>16)&0xFF);
        pOut[i*3+1] = ((data[2]<<16)&0xFF000000) | ((data[2])&0xFF0000) | ((data[1]<<8)&0xFF00) | ((data[1]>>8)&0xFF);
        pOut[i*3+2] = ((data[3]<<24)&0xFF000000) | ((data[3]<<8)&0xFF0000) | ((data[3]>>8)&0xFF00) | ((data[2])&0xFF);
    }
    for(j=0; j<(led_num*3%4); j++)
    {
        data[j] = IC5283_transfer_data(pIn[i*4+j]);
    }
    for(j=0; j<(4-led_num*3%4); j++)
    {
        data[3-j] = 0;
    }
    pOut[i*3+0] = ((data[1]<<8)&0xFF000000) | ((data[0]<<16)&0xFF0000) | ((data[0])&0xFF00) | ((data[0]>>16)&0xFF);
    pOut[i*3+1] = ((data[2]<<16)&0xFF000000) | ((data[2])&0xFF0000) | ((data[1]<<8)&0xFF00) | ((data[1]>>8)&0xFF);
    pOut[i*3+2] = ((data[3]<<24)&0xFF000000) | ((data[3]<<8)&0xFF0000) | ((data[3]>>8)&0xFF00) | ((data[2])&0xFF);
    i++;
    // for(j=0; j<10; j++)
    // {
    //     pOut[i*3+j] = 0;
    // }
}
/*********************************************************************
 * @fn      IC5283_send_data
 *
 * @brief   IC5283_send_data
 *
 * @return  none
 */
__HIGH_CODE
void IC5283_send_data(uint8_t *pIn)
{
    IC5283_transfer_RGB(pIn, IC5283_data, LED_NUM);
//
    // PRINT("IC5283_send_data %d\n",__LINE__);
    while((R8_LED_CTRL_MOD & RB_LED_DMA_EN)&& (!LED_GetITFlag(RB_LED_IF_DMA_END)));
    TMR_DMACfg(ENABLE, (uint16_t)(uint32_t)IC5283_data, IC5283_DATA_NUM, Mode_Single);

    // PRINT("IC5283_send_data %d\n",__LINE__);

//    tmos_memset(&IC5283_data[3], 0, 13*4);
//    TMR_DMACfg(ENABLE, (uint16_t)(uint32_t)IC5283_data, IC5283_DATA_NUM, Mode_Single);
    R8_LED_CTRL_MOD |= RB_LED_OUT_EN;
    if(led_lvd_flag)
    {
        led_lvd_flag = 0;
        DelayUs(100);
    }
    LED_ENABLE();
    // PRINT("IC5283_send_data %d\n",__LINE__);

}

/*********************************************************************
 * @fn      LED_IRQHandler
 *
 * @brief   LED中断函数
 *
 * @return  none
 */
__INTERRUPT
__HIGH_CODE
void LED_IRQHandler(void)
{
    //清空中断标志
    if(LED_GetITFlag(RB_LED_IF_DMA_END))  // 获取中断标志
    {
       LED_ClearITFlag(RB_LED_IF_DMA_END); // 清除中断标志
       R8_LED_CTRL_MOD &= ~(RB_LED_DMA_EN);
       LED_DISABLE();
    }
    

}


