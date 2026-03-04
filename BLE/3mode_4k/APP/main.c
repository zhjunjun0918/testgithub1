/********************************** (C) COPYRIGHT *******************************
 * File Name          : rf_test.c
 * Author             : WCH
 * Version            : V1.0
 * Date               : 2022/03/15
 * Description        : rf收发测试例程，单向发送
 *                      PB15低电平为发送模式，默认为接收模式
 * REVISION	    Date				Description
 * 1.01			2026/01/15	    	1.修改规格测试问题点
 * 1.02			2026/01/17	    	1.修复低电关机功耗 2.修改有按键无法进入低电关机
 * 1.03			2026/01/19	    	1.修复低功耗亮通道指示灯 2.低电报警亮复位指示灯
 * 1.05			2026/01/19	    	1.修改1档扫键hold键问题 2.增加宏播放会被任意按键打断 
 *                                      3.修改电量满电检测逻辑
 * 1.06			2026/01/26	    	1.修改2.4g多次重复应用GIF概率导致掉驱动或数据混乱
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
#include "hiddev.h"
#include "hidkbd.h"
#include "usb.h"
#include <keyscan.h>
#include "keyboard.h"
#include "keydefine.h"
#include "EC10.h"
#include <manu.h>
#include "IC5283.h"
#include "Led_display.h"
#include "keyscan.h"
#include "key_code.h"
#include "key_function.h"
#include "LED_Code.h"
void LowPower_TimeBase_Func(void);
void WWDG_Config(void)
{
    WWDG_SetCounter(0);//喂狗处理
    WWDG_ITCfg(ENABLE);//配置看门狗中断
    WWDG_ResetCfg(ENABLE);//看门狗中断生效后不复位,如果需要产生看门狗中断后立即复位,则参数填写ENABLE
    PFIC_EnableIRQ(WDOG_BAT_IRQn);//使能看门狗中断生效
}
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
__attribute__((__aligned__(4))) uint32_t MEM_BUF[BLE_MEMHEAP_SIZE / 4];
const uint8_t VER[]={"V-1.01"};

__attribute__((used))
__HIGH_CODE
void process_main( void )
{
    while(1)
    {
        TMOS_SystemProcess();//每次循环推一次tmos任务
        access_recv_usb_data_process();//USB端点（led指示灯,驱动,升级)
        keyscan_scan_process();//扫键任务
        TimeBase_Func();//时基轮询任务
        LowPower_TimeBase_Func();//低功耗时基轮询任务
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
        if(work_mode==MODE_2_4G)
        {
            if(samping_rate && (samping_rate>500) && (R8_TMR0_CTRL_MOD & RB_TMR_COUNT_EN))
            {
                LowPower_Idle();
            }
        }
#endif
    }
}

/*******************************************************************************
* Function Name  : main
* Description    : 主函数
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
int main( void )
{
#if(defined(DCDC_ENABLE)) && (DCDC_ENABLE == TRUE)
    PWR_DCDCCfg(ENABLE);
#endif
    HSECFG_Capacitance(HSECap_18p);
    HSECFG_Current(HSE_RCur_100);
    SetSysClock( CLK_SOURCE_HSE_PLL_78MHz );
    SysTick_Config(0xFFFFFFFF);
    PFIC_DisableIRQ(SysTick_IRQn);
    mDelaymS(2);
    R32_PA_DIR &= 0;
    R32_PB_DIR &= 0;
    R32_PA_PU |= 0xFFFFFFBB;
    R32_PB_PU |= 0xFF5FC3FF;
    R8_UART0_IER = 0;
#ifdef DEBUG
    GPIOB_ResetBits( 1<<23 );
    GPIOB_ModeCfg( 1<<23, GPIO_ModeOut_PP_5mA );
    UART2_DefInit( );
    UART2_BaudRateCfg( 921600 );
    GPIOPinRemap(ENABLE, RB_PIN_UART2);
#endif
    //WWDG_Config();
    GPIOA_ModeCfg(KEY_BT|KEY_2_4G ,GPIO_ModeIN_PU);
   GPIOB_ModeCfg(KEY_CABLE ,GPIO_ModeIN_PU);//|KEY_OSmode
    GPIOB_ModeCfg(KEY_CABLE,GPIO_ModeIN_PU);
    GPIOB_ModeCfg(KEY_CHARGE ,GPIO_ModeIN_PU);
    PRINT("start. %s %s\n",__DATE__,VER);
    PRINT( "%s\n", VER_LIB );
    PRINT("reset reason : %x\n",R8_RESET_STATUS);
    nvs_flash_init();

//    if(!KEY_CABLE_ST)
//    {
//        work_mode = MODE_USB;
//    }

	batt = 1;
//    else if(!KEY_2_4G_ST)
    if(!KEY_2_4G_ST)
    {
        GPIOA_ModeCfg(KEY_2_4G ,GPIO_ModeIN_PD);
        work_mode = MODE_2_4G;
    }
    else if(!KEY_BT_ST)
    {
        GPIOA_ModeCfg(KEY_BT ,GPIO_ModeIN_PD);
        work_mode = MODE_BLE;
    }
    else
    {
        work_mode = MODE_USB;
        light_cnt = LOW_FREQ*2;
    }

    PRINT( "work_mode %x\n", work_mode );

    // if(KEY_OSmode_ST)
    // {
    //     rOS_mode = SYS_WIN;
    // }
    // else 
    // {
    //     rOS_mode = SYS_MAC;
    // }
    // PRINT( "rOS_mode %x\n", rOS_mode );
    BLE_Init();
    if(work_mode == MODE_USB)
    {
#if (USB_HS_MODE)
        /* Initialize USBHS interface to communicate with the host  */
        USBHS_Device_Init(ENABLE);
#else
//        USB_Init();
//        while(1)
//        {
//            static uint16_t wait_cnt=0;
//            wait_cnt++;
//            if(!usb_enum_success_flag)
//            {
//                DelayMs(1);
//            }
//            else
//            {
//                break;
//            }
//            if(wait_cnt>1000)
//            {
//                cable_flag = 1;
//                USB_Uinit();
//                if(!KEY_BT)
//                {
//                    work_mode = MODE_BT;
//                }
//                else
//                {
//                    work_mode = MODE_2_4G;
//                }
//                break;
//            }
//        }
//        PRINT("usb_enum_success_flag %x %x\n",usb_enum_success_flag,work_mode );

#endif
    }
    RF_Init();
    IC5283_init();
    keyboard_init();
    keyscan_init();
    EC10_init();
    OTA_Init();
    app_init();
    manu_init();
    keydefine_init();
    process_main( );
}

/******************************** endfile @ main ******************************/


uint16_t USBenum_Wait_cnt = 1;
/******************************** endfile @ main ******************************/
void TimeBase_Func(void)
{
	uint8_t i;
	
    if (Sys1ms.flag)
    {
        Sys1ms.flag = 0;
        //KB_MacroPlay();
		Process_LED_Events();
        KB_MT_DelayCnt();
        KB_CB_Make();
		KB_CB_Release();
        Vol_Release_Fun();
    }
/*************************System 2ms*************************/	
	if(Sys2ms.flag)
	{
		Sys2ms.flag = 0;
		Sys100ms.cnt++;
		if(Sys100ms.cnt>=50)
		{
			Sys100ms.cnt = 0;
			Sys100ms.flag = 1;
            KB_MT_Release();
            if(rAPI_OnLineCnt != 0)						//音乐律动或灯效同步
			{
				rAPI_OnLineCnt--;	
				if(rAPI_OnLineCnt == 0)	
                {
                    bAPP_LED_Customize = 0;
                }					
			}
 			if(f_SaveParam == 1 && (bmFnMakeFlag == 0))
			{
				nvs_flash_store();
				f_SaveParam = 0;
			}	           
            // if(set_led)
            // {
            //     set_led --;
            //     if(set_led == 0)
            //     manu_falsh_write_led_effect(led_effect);
            // }
            if(bAPP_LED_Customize == 1 && work_mode != MODE_USB)
            {
              keyscan_sleep_update();               
            }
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
                            IC5283_set_flash_key(LED_LOGO6);
                            IC5283_cfg_flash(3,128,0,0);
                            
                        }
                        else
                        {
                            nvs_flash_info.WHELL_Mode = 1;	
                            IC5283_set_flash_key(LED_LOGO6);
                            IC5283_cfg_flash(3,0,0,128);
                        }
                        nvs_flash_store();
                        rHoldKey_Status &= ~0x02;
                        
                    }
                    // else if (rHoldKey_Status&0x02)
                    // {
                    //     if(nvs_flash_info.mac_mode != SYS_WIN)
                    //     {
                    //         nvs_flash_info.mac_mode = SYS_WIN;
                    //         nvs_flash_store();
                            
                    //     }
                    //     IC5283_set_flash_key(LED_A_IDX);
                    //     IC5283_cfg_flash(3,128,128,255);
                    // }
                    // else if  (rHoldKey_Status&0x04)
                    // {
                    //     if(nvs_flash_info.mac_mode != SYS_MAC)
                    //     {
                    //         nvs_flash_info.mac_mode = SYS_MAC;
                    //         game_lock = 0;
                    //         nvs_flash_store();
                    //     }
                    //     IC5283_set_flash_key(LED_S_IDX);
                    //     IC5283_cfg_flash(3,128,128,255);
                    // }
					else if( (rHoldKey_Status&0x08)&&(work_mode == MODE_BT))
					{
                        access_pairing_process(CTL_MODE_BLE_1);
                        tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, PAIR_IDEL_SLEEP_TIMEOUT);
					}
                    else if((rHoldKey_Status&0x10)&&(work_mode == MODE_BT))
					{
                        access_pairing_process(CTL_MODE_BLE_2);
                        tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, PAIR_IDEL_SLEEP_TIMEOUT);
					}
                    else if((rHoldKey_Status&0x20)&&(work_mode == MODE_BT))
					{
                        access_pairing_process(CTL_MODE_BLE_3);
                        tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, PAIR_IDEL_SLEEP_TIMEOUT);
					}
                    else if((rHoldKey_Status&0x40)&&(work_mode == MODE_2_4G))
                    {
                        if(!tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
                        {
                            last_device_id = nvs_flash_info.rf_device_id;
                            tmos_memcpy(last_peer_mac, nvs_flash_info.peer_mac, 6);
                            tmos_memset(nvs_flash_info.peer_mac, 0, 6);
                            nvs_flash_info.rf_device_id ++;
                        }
                        RF_ReStart();
                        tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, PAIR_IDEL_SLEEP_TIMEOUT);
                    }
				}
			}
            if(work_mode == MODE_USB && usb_enum_success_flag == 0 && USBenum_Wait_cnt != 0)
            {
                USBenum_Wait_cnt++;
                if(USBenum_Wait_cnt > 100)
                {
                    USBenum_Wait_cnt = 0;
                    if(GPIOB_ReadPortPin(GPIO_Pin_10) && GPIOB_ReadPortPin(GPIO_Pin_11))
                    {
                       USB_Uinit(); 
                    }
                    else
                    {
                      
                    }
                    MCU_Sleep_Wakeup_Operate();//键盘休眠
                }
            }
		}
	}
}

void LowPower_TimeBase_Func()
{   
    static uint8_t last_bmFnMakeFlag;
    static uint8_t last_f_Bat_Check;
    static uint8_t last_win_lock;
    static uint8_t last_CABLE;
    static uint16_t entern_power_cnt;
    static uint16_t last_LED_MASK;
    if(led_mode != LED_PWR_MODE)
    {
        if( nvs_flash_info.led_onoff   )//进入低功耗打开win锁则打开推灯，如果有其他的灯在里面添加即可
        {
            if((entern_power_save_mode ) &&(  app_con_status != APP_CON_CONNECTED || (LED_MASK&0x04) || f_MacroPlay || win_lock  || f_Bat_Check || ((!KEY_CABLE_ST || batt_val_percent<6 ) && work_mode != MODE_USB)))
            {
                peripheral_exit_power_save();
            }
            else if( (!win_lock && !bmFnMakeFlag  && !f_Bat_Check && !f_MacroPlay  && !(LED_MASK&0x04) &&  (app_con_status == APP_CON_CONNECTED && !light_cnt) && ((KEY_CABLE_ST && batt_val_percent > 5 ) && work_mode != MODE_USB))&&!entern_power_save_mode)
            {
                peripheral_enter_power_save();
            }
            if(power_save_mode && ( last_bmFnMakeFlag != bmFnMakeFlag || last_win_lock != win_lock || last_CABLE != ((!KEY_CABLE_ST || batt_val_percent<6 ) && work_mode != MODE_USB)) || last_f_Bat_Check != f_Bat_Check  || last_LED_MASK != (LED_MASK&0x04))
            {
                last_bmFnMakeFlag = bmFnMakeFlag;
                last_win_lock = win_lock;
                last_CABLE = ((!KEY_CABLE_ST || batt_val_percent<6 ) && work_mode != MODE_USB);
                last_f_Bat_Check = f_Bat_Check;
                last_LED_MASK = (LED_MASK&0x04);
                peripheral_exit_power_save();
            }

            if(entern_power_save_mode == 0 && power_save_mode == 0 && (app_con_status == APP_CON_CONNECTED && !light_cnt) && !f_MacroPlay  && work_mode != MODE_USB && ((KEY_CABLE_ST && batt_val_percent > 5 ) && work_mode != MODE_USB))
            {
                if(!bmFnMakeFlag)
                {
                    entern_power_cnt++;
                }
                else 
                {
                    entern_power_cnt = 0;
                }
                if(entern_power_cnt > 3000)
                {
                    entern_power_cnt = 0;
                    last_bmFnMakeFlag = bmFnMakeFlag;
                    last_win_lock = win_lock;
                    last_CABLE = ((!KEY_CABLE_ST || batt_val_percent<6 ) && work_mode != MODE_USB);
                    last_f_Bat_Check = f_Bat_Check;
                    last_LED_MASK = (LED_MASK&0x04);
                    power_save_mode = 1;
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

            }
            
        }
        

    }
 
    if(power_save_mode && work_mode != MODE_USB)//无线模式高级键触发以及音量释放
    {
        KB_MT_DelayCnt();
        KB_CB_Make();
		KB_CB_Release();
        Vol_Release_Fun();
    }
}

uint32_t __get_MEPC(void);
uint32_t __get_MTVAL(void);
uint32_t __get_MCAUSE(void);
__attribute__((interrupt("WCH-Interrupt-fast")))
__attribute__((section(".highcode")))
void WDOG_BAT_IRQHandler(void)
{
    GPIOB_ResetBits( 1<<23 );
    GPIOB_ModeCfg( 1<<23, GPIO_ModeOut_PP_5mA );
    UART2_DefInit( );
    UART2_BaudRateCfg( 921600 );
    GPIOPinRemap(ENABLE, RB_PIN_UART2);
  uint32_t mepc = __get_MEPC();
  uint32_t mtval = __get_MTVAL();
  uint32_t mcause = __get_MCAUSE();
      PRINT("WWDG mepc = %08x\nmtval = %08x\nmcause = %08x\n",mepc,mtval,mcause); //异常后，如果没有喂狗，看门狗中断后，打印pc指针
  while(1);


}