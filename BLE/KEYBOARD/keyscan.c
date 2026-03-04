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
#include "CH58x_common.h"
#include "nvs_flash.h"
#include "keyboard.h"
#include "EC10.h"
#include "IC5283.h"
#include "ch58x_drv_ledc.h"
#include "access.h"
#include "app.h"
#include "keydefine.h"
#include "RF.h"
#include "key_code.h"
#include <keyscan.h>
#include "keyboard.h"
#include "usb.h"
#include "Led_display.h"
#include "BLED.h"
#include "manu.h"
#include "key_function.h"
#include "Oled_display.h"

/*********************************************************************
 * GLOBAL TYPEDEFS
 */
#define KEY_SCAN_FREQ_BLE                   125
// 20250529 修改只在睡眠唤醒时生效
#define KEY_SCAN_FILTER_COUNT_MAX       1   // 0表示但单次采样即输出，n表示n+1次采样相等才输出键值

#define KEY_DETECTE_DELAY_US        5
#define KEY_DETECTE_DELAY()      DelayUs(KEY_DETECTE_DELAY_US)



#define KEY_TABLE_R             7
#define KEY_TABLE_C             17
#define KEY_TABLE_C_A           3
#define KEY_TABLE_C_B           14

#define KEY_F4_VAL              0x3D
#define KEY_WIN_IDX              86
#define KEY_ALT_IDX              87

#define KEY_TIMEOUT_NUM     14

#define KEY_BYTE_NUM_MAX     5
uint32_t Sleep_Mode ;
volatile uint8_t key_scan_flag=0;

uint8_t keyscan_taskID=0;

uint8_t work_mode = MODE_USB;
uint8_t work_mode_cur = MODE_USB;
uint16_t KEY_SCAN_FREQ  = 1000;
uint8_t rOS_mode ;
volatile uint8_t idel_sleep_flag=0; // 一档睡眠
volatile uint8_t deep_sleep_flag=0; // 二档睡眠

void keyscan_scan(void);

uint8_t class_key_report_flag=0;
uint8_t all_key_report_flag=0;

uint32_t connecting_10s_flag=0;
uint8_t power_save_mode=0;
uint8_t ledoff_save_mode=0;
uint8_t frequency_save_mode=0;
uint8_t entern_power_save_mode = 0;
uint8_t queueHead = 0;
uint8_t queueTail = 0;
KeyEvent_t keyEventQueue[KEY_EVENT_QUEUE_SIZE];
/******************************** endfile @rf ******************************/
uint8_t bmKeyScanTimer;
uint8_t bmSendKBFlag;
uint8_t bmSendConsumerFlag;
uint8_t bmSendSystemFlag;
uint8_t bmSendKB1KeyFlag;
uint8_t bmSendFNFlag;
uint8_t bmSendMouseFlag;
uint8_t bmSendNameFlag;
uint8_t bmSendUSBVendorFlag;
uint8_t bufKB_Usage[9] = {0xA1,};    //9
uint8_t bufKB_Consumer[3]= {0xA3,};
uint8_t bufKB_System[3];
uint8_t bufKB_bUsage[16] = {0xA2,};
uint8_t bufKB_Mouse[6] = {0xA8,};
uint8_t bufKB_USBVendor[4];
uint32_t bufKB_InMap[KB_TABLE_COLUMN_SIZE];
uint32_t bufKB_ChkMap[KB_TABLE_COLUMN_SIZE];
uint32_t bufKB_ChgMap[KB_TABLE_COLUMN_SIZE];
uint32_t bufKB_OldMap[KB_TABLE_COLUMN_SIZE];
uint8_t bufKB_Map[KB_TABLE_COLUMN_SIZE];
uint8_t KB_DebounceCnt[KB_TABLE_COLUMN_SIZE];
//debounce time about 16ms@PWM/48
uint32_t KB_change_map;
uint8_t col_index;
uint8_t row_index;
uint8_t key_index;
uint8_t nKB_CR_Code;
uint8_t nKB_SendKBCnt;
uint8_t bufKB_FnBeforeMap[8];
uint8_t bufKB_FnCombMap[8];
uint32_t KB_RowCurrentStatus;
uint8_t bmFnMakeFlag;
uint8_t bmKBMakeFlag;
uint8_t row_index_cnt;
uint8_t rKBDelayMode ;
uint8_t rLKey_Cnt;											//3隆猫隆茫隆盲隆茫隆盲?篓鹿??篓潞隆脌
uint8_t rMacro_NO;
uint8_t rMacro_mode,rMacro_mode_Old;
uint8_t rMacro_RepeatTime[2];
uint32_t rMacro_addr;
uint16_t rMacro_num[2];
uint8_t f_MacroPlay;
uint32_t rMacro_DelayCnt[2];
uint8_t f_API_MacroPlayTimer;
uint8_t f_MacroPlay_Break;
uint8_t f_MacroPlayMode4_Make;
uint8_t f_MacroPlayMode4_Break;
uint8_t bmDoubleClickPlay;
uint8_t KB_MacroPalyDelay;
uint8_t rMacro_AddrIndex;
uint32_t rMacor_StartAddr;
uint8_t* KEY_TAP;
/*********************************************************************
 * GLOBAL TYPEDEFS
 */

/*********************************************************************
 * @fn      keyscan_process_event
 *
 * @brief   keyboard 事件处理
 *
 * @param   task_id - 任务ID
 * @param   events  - 事件标志
 *
 * @return  未完成事件
 */
uint16_t keyscan_process_event(uint8_t task_id, uint16_t events)
{

    if(events & IDEL_SLEEP_EVENT)
    {
        PRINT("@S\n");
        idel_sleep_flag = TRUE;
        keyscan_enter_sleep();
        if(work_mode == MODE_BLE)
        {
            access_enter_idel_sleep();
        }
        else if(work_mode == MODE_2_4G)
        {
            RF_enter_idel_sleep();
        }
        return events ^ IDEL_SLEEP_EVENT;
    }

    if(events & DEEP_SLEEP_EVENT)
    {
        PRINT("@Deep_sleep\n");
        deep_sleep_flag = TRUE;
        if(work_mode == MODE_BLE)
        {
            access_enter_deep_sleep();
        }
        else if(work_mode == MODE_2_4G)
        {
            RF_enter_deep_sleep();
        }
        return events ^ DEEP_SLEEP_EVENT;
    }

    if(events & CONNECTING_10S_LED_EVENT)
    {
		if(nvs_flash_info.led_onoff  && work_mode != MODE_USB && power_save_mode && led_mode != LED_PWR_MODE)
		{
			peripheral_exit_power_save();
		}
		keyscan_sleep_update();
        connecting_10s_flag = TRUE;
		last_app_con_status = app_con_status;
        app_con_status = APP_CON_CONNECTING;
        tmos_start_task(keyscan_taskID, CONNECTING_10S_TIMEOUT_EVENT, CONNECTING_IDEL_SLEEP_TIMEOUT);
        return events ^ CONNECTING_10S_LED_EVENT;
    }

    if(events & CONNECTING_10S_TIMEOUT_EVENT)
    {
        if(connecting_10s_flag)
        {
            connecting_10s_flag = FALSE;
            app_con_status = APP_CON_IDEL;
            deep_sleep_flag = TRUE;
            if(work_mode == MODE_BLE)
            {
				tmos_set_event(keyscan_taskID, IDEL_SLEEP_EVENT);
				tmos_set_event(keyscan_taskID, DEEP_SLEEP_EVENT);
            }
            else if(work_mode == MODE_2_4G)
            {
				TMR0_Disable();
                RF_enter_deep_sleep();
            }
        }
		else
        {
            if(app_con_status == APP_CON_CONNECTING)
            {
                app_con_status = last_app_con_status;
            }
        }
		last_app_con_status = APP_CON_IDEL;
        return events ^ CONNECTING_10S_TIMEOUT_EVENT;
    }

    if(events & UPDATE_SLEEP_EVENT)
    {
		PRINT("$$ %d\n",__LINE__);
        keyscan_sleep_update();
        return events ^ UPDATE_SLEEP_EVENT;
    }
    return 0;
}

/*******************************************************************************
 * @fn      keyscan_sleep_update
 *
 * @brief   keyscan_sleep_update
 *
 * @return  None.
 */
__HIGH_CODE
void keyscan_enter_sleep()
{
    PRINT("enter_sleep\n");
	LED_NUML_OFF();
    LED_CAP_OFF();
    LED_POWER_OFF();
    LED_MASK = 0;
    tmos_stop_task(IC5283_taskID, IC5283_REFRESH_EVENT);
	tmos_stop_task(keydefine_taskID, KEYDEFINE_RESET_EVENT);
	TMR1_Disable();
	TMR0_Disable();
	key_scan_flag = 0;
	if(work_mode == MODE_BT)
	{
		tmos_stop_task(app_taskId, APP_BLE_MOUSE_DATA_EVT);
	}
	
    GPIOB_ModeCfg(KEY_C_3|KEY_C_4|KEY_C_5|
        KEY_C_6|KEY_C_7|KEY_C_8|KEY_C_9|KEY_C_10|
        KEY_C_11|KEY_C_12|KEY_C_13|KEY_C_14|KEY_C_15|
        KEY_C_16, GPIO_ModeOut_PP_20mA);
    GPIOA_ModeCfg(KEY_C_0|KEY_C_1|KEY_C_2, GPIO_ModeOut_PP_20mA);
    GPIOB_SetBits(KEY_C_3|KEY_C_4|KEY_C_5|
        KEY_C_6|KEY_C_7|KEY_C_8|KEY_C_9|KEY_C_10|
        KEY_C_11|KEY_C_12|KEY_C_13|KEY_C_14|KEY_C_15|
        KEY_C_16);
    GPIOA_SetBits(KEY_C_0|KEY_C_1|KEY_C_2);
    GPIOA_ClearITFlagBit(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6);
	GPIOB_ClearITFlagBit(EC_A | EC_B);
	DelayMs(20);
    {
        uint8_t i=0;
        for(i=0 ;i<32; i++)
        {
            if((!(R32_PA_DIR & (1<<i))))//&& (i != 1))
            {
                if(GPIOA_ReadPortPin(1<<i) )
                    GPIOA_ModeCfg(1<<i ,GPIO_ModeIN_PU);
                else
                    GPIOA_ModeCfg(1<<i ,GPIO_ModeIN_PD);
            }
        }
		GPIOA_ModeCfg(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6 ,GPIO_ModeIN_PD);
        for(i=0 ;i<32; i++)
        {
            if((work_mode == MODE_USB) && ((i==10)||(i==11)))
            {

            }
            else
            {
                if(!(R32_PB_DIR & (1<<i)))
                {
                    if(GPIOB_ReadPortPin(1<<i))
                        GPIOB_ModeCfg(1<<i ,GPIO_ModeIN_PU);
                    else
                        GPIOB_ModeCfg(1<<i ,GPIO_ModeIN_PD);
                }
            }
        }
    }
	GPIOB_ModeCfg(EC_A|EC_B ,GPIO_ModeIN_PU);
	if(EC_A_ST)//?????
	{
		GPIOB_ITModeCfg(EC_A, GPIO_ITMode_LowLevel);
	}
    else 
	{
		GPIOB_ITModeCfg(EC_A, GPIO_ITMode_HighLevel);
	}
    if(EC_B_ST)
	{
		GPIOB_ITModeCfg(EC_B, GPIO_ITMode_LowLevel);
	}
    else
	{
		GPIOB_ITModeCfg(EC_B, GPIO_ITMode_HighLevel);
	}
    // GPIOA_ModeCfg(KEY_2_4G|KEY_BT ,GPIO_ModeIN_PU);
    // if(KEY_2_4G_ST)
    // {
    //     GPIOA_ITModeCfg( KEY_2_4G, GPIO_ITMode_LowLevel ); // 下降沿唤醒
    // }
    // if(KEY_BT_ST)
    // {
    //     GPIOA_ITModeCfg( KEY_BT, GPIO_ITMode_LowLevel ); // 下降沿唤醒
    // }
   if(KEY_CABLE_ST && !batt_val_percent)
    {
        GPIOB_ITModeCfg( KEY_CABLE, GPIO_ITMode_LowLevel ); // 下降沿唤醒
        PFIC_EnableIRQ( GPIO_B_IRQn );
    }
	else 
	{                
    	GPIOA_ITModeCfg( KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6, GPIO_ITMode_HighLevel ); // 上升沿唤醒
		// GPIOB_ITModeCfg( KEY_CABLE, GPIO_ITMode_LowLevel ); // 下降沿唤醒
    	GPIOA_ClearITFlagBit( 0xFFFF );
   		// GPIOB_ClearITFlagBit( 0xFFFF );
   	 	PFIC_EnableIRQ( GPIO_A_IRQn );
        // PFIC_EnableIRQ( GPIO_B_IRQn );

		if(KEY_CABLE_ST)
		{
			GPIOB_ITModeCfg( KEY_CABLE, GPIO_ITMode_LowLevel ); // 下降沿唤醒
			PFIC_EnableIRQ( GPIO_B_IRQn );
		}
	}
	GPIOA_ModeCfg( VBAT_ADC_PIN, GPIO_ModeIN_PU );  //          
	GPIOB_ClearITFlagBit( 0xFFFF );
	PFIC_EnableIRQ( GPIO_B_IRQn );        
	PWR_PeriphWakeUpCfg( ENABLE, RB_SLP_GPIO_WAKE, Long_Delay );
} 

/*******************************************************************************
 * @fn      keyscan_exit_sleep
 *
 * @brief   非按键唤醒，可能是收到了上位机数据唤醒
 *
 * @return  None.
 */
void keyscan_exit_sleep()
{
    // 关中断
    idel_sleep_flag = FALSE;
    deep_sleep_flag = FALSE;
	
    R16_PA_INT_EN = 0;
    R16_PB_INT_EN = 0;
//    if(led_onoff)
    if(!power_save_mode)
    {
        LED_POWER_ON();
		TMR1_Enable();
        tmos_start_reload_task(IC5283_taskID, IC5283_REFRESH_EVENT, 1600/60);
		tmos_start_reload_task(keydefine_taskID, KEYDEFINE_RESET_EVENT, 1600/250);
    }
	if(nvs_flash_info.led_onoff  && work_mode == MODE_USB)
	{
		LED_POWER_ON();
		TMR1_Enable();
		tmos_start_reload_task(IC5283_taskID, IC5283_REFRESH_EVENT, 1600/60);
		tmos_start_reload_task(keydefine_taskID, KEYDEFINE_RESET_EVENT, 1600/250);
	}
	if((nvs_flash_info.led_onoff   ) &&(  app_con_status != APP_CON_CONNECTED ||  f_MacroPlay || win_lock || bmFnMakeFlag || f_Bat_Check || ((!KEY_CABLE_ST || batt_val_percent<6 ) && work_mode != MODE_USB)))
	{
		LED_POWER_ON();
		entern_power_save_mode = 1;
	}
    if(work_mode == MODE_USB)
    {
        if(KB_LED_Last_Status!=0xFF)
            keyboard_pilot_led_receive(KB_LED_Last_Status);
    }
    else
    {
        if(last_led_data!=0xFF)
            keyboard_pilot_led_receive(last_led_data);
    }
    ch58x_led_controller_init(CH58X_LED_OUT_MODE_SINGLE, 24);
	EC10_init();
	GPIOB_ModeCfg(KEY_C_3|KEY_C_4|KEY_C_5|
        KEY_C_6|KEY_C_7|KEY_C_8|KEY_C_9|KEY_C_10|
        KEY_C_11|KEY_C_12|KEY_C_13|KEY_C_14|KEY_C_15|
        KEY_C_16, GPIO_ModeIN_PU);
    GPIOA_ModeCfg(KEY_C_0|KEY_C_1|KEY_C_2, GPIO_ModeIN_PU);
	GPIOA_SetBits(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6);
	GPIOA_ModeCfg(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6 ,GPIO_ModeOut_PP_20mA);
	DelayMs(10);
    access_weakup();
    PRINT("exit_sleep\n");
}
__HIGH_CODE
void keyscan_sleep_update()
{
    if( work_mode != MODE_USB)
    {
        PRINT("update %x,%x\n",idel_sleep_flag,deep_sleep_flag);
        if(idel_sleep_flag||deep_sleep_flag)
        {
			if(connecting_10s_flag)
            {
                connecting_10s_flag = FALSE;
            }
            keyscan_exit_sleep();
        }
        else if(connecting_10s_flag)
        {
            connecting_10s_flag = FALSE;
            access_state.deep_sleep_flag = TRUE;
            keyscan_exit_sleep();
        }

        if(app_con_status == APP_CON_PAIRING)
        {
            tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, PAIR_IDEL_SLEEP_TIMEOUT);
            tmos_start_task(keyscan_taskID, DEEP_SLEEP_EVENT, PAIR_DEEP_SLEEP_TIMEOUT);
        }
		else if(((app_con_status == APP_CON_CONNECTING) || (app_con_status == APP_CON_IDEL)) && (last_app_con_status != APP_CON_CONNECTED || work_mode == MODE_BT))//????
        {
            tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, CONNECTING_IDEL_SLEEP_TIMEOUT);
            tmos_start_task(keyscan_taskID, DEEP_SLEEP_EVENT, CONNECTING_DEEP_SLEEP_TIMEOUT);
            tmos_start_task(keyscan_taskID, CONNECTING_10S_TIMEOUT_EVENT, CONNECTING_IDEL_SLEEP_TIMEOUT);			
        }
		else if((app_con_status == APP_CON_CONNECTING && last_app_con_status == APP_CON_CONNECTED && work_mode == MODE_2_4G))
		{
			tmos_start_task(keyscan_taskID, CONNECTING_10S_TIMEOUT_EVENT, CONNECTING_IDEL_SLEEP_TIMEOUT);
		}		
        else
        {
			if(Sleep_Mode )
			{	
				if(work_mode == MODE_2_4G)
				{
					tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, 1600*Sleep_Mode*70);
					tmos_start_task(keyscan_taskID, DEEP_SLEEP_EVENT, 1600*Sleep_Mode*60);
				}
				else 
				{
					tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, 1600*Sleep_Mode*60);
					tmos_start_task(keyscan_taskID, DEEP_SLEEP_EVENT, DEEP_SLEEP_TIMEOUT);
				}

			}
            else 
			{
				// tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, IDEL_SLEEP_TIMEOUT);
            	// tmos_start_task(keyscan_taskID, DEEP_SLEEP_EVENT, DEEP_SLEEP_TIMEOUT);
                   tmos_stop_task(keyscan_taskID, IDEL_SLEEP_EVENT);
                   tmos_stop_task(keyscan_taskID, DEEP_SLEEP_EVENT);				
			}
            tmos_stop_task(keyscan_taskID, CONNECTING_10S_TIMEOUT_EVENT);
        }
    }
    else {
        if(idel_sleep_flag||deep_sleep_flag)
        {
            keyscan_exit_sleep();  
        }
        tmos_stop_task(keyscan_taskID, IDEL_SLEEP_EVENT);
        tmos_stop_task(keyscan_taskID, DEEP_SLEEP_EVENT);
    }
}
/*********************************************************************
 * @fn      GPIOB_IRQHandler
 *
 * @brief   GPIOB中断函数,说明被唤醒了
 *
 * @return  none
 */
__INTERRUPT
__HIGH_CODE
void GPIOA_IRQHandler( void )
{
    GPIOA_ClearITFlagBit( 0xFFFF );
//    // 停止睡眠,接用deep_sleep_flag标志未作为判断睡眠依据，来触发idel睡眠更新
    // deep睡眠直接shutdown了
    idel_sleep_flag = FALSE;
    deep_sleep_flag = TRUE;
    R16_PA_INT_EN = 0;
//    if(work_mode==MODE_BT)
    {
//        TMR0_Enable();
        key_scan_flag = 40;
    }
    tmos_set_event(keyscan_taskID, UPDATE_SLEEP_EVENT);
    PRINT("A\n");
}

/*********************************************************************
 * @fn      GPIOB_IRQHandler
 *
 * @brief   GPIOB中断函数,说明被唤醒了
 *
 * @return  none
 */
__INTERRUPT
__HIGH_CODE
void GPIOB_IRQHandler( void )
{
    GPIOB_ClearITFlagBit( 0xFFFF );
    if(idel_sleep_flag)
    {
        // 停止睡眠
        idel_sleep_flag = FALSE;
        deep_sleep_flag = TRUE;
//        if(work_mode==MODE_BT)
        {
//            TMR0_Enable();
            key_scan_flag = 40;
        }
        tmos_set_event(keyscan_taskID, UPDATE_SLEEP_EVENT);
    }
    R16_PB_INT_EN = 0;
    PRINT("B\n");
}

/*******************************************************************************
 * @fn      mouse_init
 *
 * @brief   mouse_init
 *
 * @return  None.
 */
void keyscan_init()
{
    keyscan_taskID = TMOS_ProcessEventRegister(keyscan_process_event);
	// GPIOB_ModeCfg(LED_NUML|LED_CAP, GPIO_ModeOut_PP_20mA);//???i/o
	// LED_NUML_ON();
	manu_falsh_read_gamemode(gamemode);
    Sleep_Mode = gamemode[3];
    rKBDelayMode = gamemode[4];
    GPIOB_ModeCfg(KEY_C_3|KEY_C_4|KEY_C_5|
        KEY_C_6|KEY_C_7|KEY_C_8|KEY_C_9|KEY_C_10|
        KEY_C_11|KEY_C_12|KEY_C_13|KEY_C_14|KEY_C_15|
        KEY_C_16, GPIO_ModeIN_PU);
    GPIOA_ModeCfg(KEY_C_0|KEY_C_1|KEY_C_2, GPIO_ModeIN_PU);//?C?
	GPIOA_SetBits(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6);
	GPIOA_ModeCfg(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6 ,GPIO_ModeOut_PP_20mA);//?R?
    TMR0_ITCfg(ENABLE, TMR0_3_IT_CYC_END);
    PFIC_EnableIRQ(TMR0_IRQn);
    PFIC_SetPriority(TMR0_IRQn,0x00);
	if(rKBDelayMode > 1)
    {
        KEY_SCAN_FREQ  = 1000;
		TMR0_TimerInit(FREQ_SYS/KEY_SCAN_FREQ);
    }
    else 
    {
        KEY_SCAN_FREQ  = 8000;
		TMR0_TimerInit(FREQ_SYS/KEY_SCAN_FREQ);
    }
    TMR0_Disable();
	TMR1_ITCfg(ENABLE, TMR0_3_IT_CYC_END);
    PFIC_EnableIRQ(TMR1_IRQn);
    PFIC_SetPriority(TMR1_IRQn,0x80);
    TMR1_TimerInit(FREQ_SYS/2000);
    TMR1_Enable();
    keyscan_sleep_update();
}

/*********************************************************************
 * @fn      keyscan_scan_process
 *
 * @brief   keyscan_scan_process
 *
 * @return  none
 */
__HIGH_CODE
void keyscan_scan_process()
{
    if(key_scan_flag)
    {
        key_scan_flag--;
    	keyscan_scan();
        //20250529 睡眠唤醒时需要滤波
        if(deep_sleep_flag)
        {
            keyscan_scan();
        }
		Wheel1_Scan();
		

    }
}
/*********************************************************************
 * @fn      keyscan_scan
 *
 * @brief   keyscan_scan
 *
 * @return  none
 */
__HIGH_CODE
void keyscan_scan()
{
    uint8_t code_temp,make_temp;
	code_temp = nKB_CR_Code;
	make_temp = bmKBMakeFlag;
	KB_Scan();//??
	nKB_CR_Code = code_temp;
	bmKBMakeFlag = make_temp;
	fnKB_UsbSend();
 }

/*********************************************************************
 * @fn      fnKB_UsbSend
 *
 * @brief   fnKB_UsbSend
 *
 * @return  none
 */
__HIGH_CODE
void fnKB_UsbSend(void)
{
    if(bmSendKBFlag) {
    	if(!trans_send_data(bufKB_Usage,8+1))
		{
			bmSendKBFlag = 0;
		}
		// else {
		// 	key_scan_flag = 1;
		// }
    }

	if(bmSendConsumerFlag)
	{
		if(!trans_send_data(bufKB_Consumer, 2+1))
		{
			bmSendConsumerFlag = 0;
		}
		// else {
		// 	key_scan_flag = 1;
		// }
	}
   
    if(bmSendKB1KeyFlag) {
        if(!trans_send_data(bufKB_bUsage,15+1))
		{
			bmSendKB1KeyFlag = 0;
		}
		// else {
		// 	key_scan_flag = 1;
		// }
    }

	
	if(bmSendMouseFlag )
	{
		if(!trans_send_data(bufKB_Mouse, 5))
		{
			bmSendMouseFlag = 0;
		}
	}
}
SysTM	Sys1ms,Sys2ms,Sys100ms;
/*********************************************************************
 * @fn      TMR0_IRQHandler
 *
 * @brief   TMR0_IRQHandler 发送时间等于 200us+8us+发送长度*4us
 *
 * @return  none
 */
__INTERRUPT
__HIGH_CODE
void TMR0_IRQHandler(void)
{
    if (TMR0_GetITFlag(TMR0_3_IT_CYC_END)) {
        TMR0_ClearITFlag(TMR0_3_IT_CYC_END);
    }
   keyscan_scan();
}

__INTERRUPT
__HIGH_CODE
void TMR1_IRQHandler(void)
{
    if (TMR1_GetITFlag(TMR0_3_IT_CYC_END)) {
        TMR1_ClearITFlag(TMR0_3_IT_CYC_END);
    }
	LED_Darken_chat();
    OLED_Darken_chat();
	LED_Update_Chat();
	Wheel1_Scan();
    Sys1ms.cnt++;
	if(Sys1ms.cnt>=2)
	{
		KB_API_MacroPaly();
		Sys1ms.cnt = 0;	
		Sys1ms.flag = 1;
	}

	Sys2ms.cnt++;
	if(Sys2ms.cnt >= 4)
	{
		OLED_Update_Chat();
		BLED_Update_Chat();
		Sys2ms.cnt = 0;
		Sys2ms.flag = 1;    
	}
}
/******************************** endfile @rf ******************************/

__HIGH_CODE
void KB_ConvertUsage(void)
{
	uint8_t key_api,i;
	for(col_index =0;col_index<KB_TABLE_COLUMN_SIZE;col_index++)
	{
		if((KB_change_map&0x01) == 0x01)
		{
			key_index =((col_index<<3) + row_index);
			bmKBMakeFlag = 0;
			if((KB_RowCurrentStatus&0x01) == 1)
			{
				bmKBMakeFlag = 1;	
				key_api = keyboard_api_pos_tab[key_index];
				if(f_MacroPlay == 1 && KB_marcoApiIndex != key_api)
				{
					KB_API_MacroRelease();
					f_MacroPlay = 0;
				}	
			}
			nKB_CR_Code = keyboard_usage_tab[key_index];
			keyscan_sleep_update();
			if(!nvs_flash_info.led_onoff)
			{
				if(nKB_CR_Code != KEY_WinLock )
				{
					fnKB_LEDDisPlayInit(key_index, bmKBMakeFlag);
				}
			}

			KB_MakeFunction();
            //fnKB_BufferUsbKey();
		}
		KB_RowCurrentStatus >>= 1;
		KB_change_map >>= 1;
	}
}

/*****************************************************************************
* Function		 : KB_Scan
* Description	 : 125us篓娄隆搂篓掳?隆盲?隆锚??篓庐3篓麓隆脕??篓卢娄脤?隆茫隆盲?篓鹿篓庐D隆脌??隆楼?篓陋篓娄隆搂?篓篓隆锚?????娄脤?隆脕隆盲篓卢?篓娄隆搂篓陋篓潞篓掳?篓篓|?篓麓debounce
* Input	(Global) : None
* Input	(Local)	 : None
* Output (Global): None
* Return (Local) : None
*****************************************************************************/
// uint8_t bufKB_Debounce[168] = {0};
// uint32_t powers[17] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536};
// uint8_t key_index_col[17]={ 0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
// __HIGH_CODE
// void KB_Scan(void)
// {
//     uint8_t i,rDebounce,key_api;
// 	uint8_t KB_DebounceIndex,j;
// 	uint32_t Q_KB_change_map;
// 	if(rKBDelayMode == 0x01)
//         rDebounce = 1;                        
//     else if(rKBDelayMode == 0x02)
//         rDebounce = 10;
//     else if(rKBDelayMode == 0x03)
//         rDebounce = 15;
//     else if(rKBDelayMode == 0x04)
//         rDebounce = 20;
//     else if(rKBDelayMode == 0x05)
//         rDebounce = 30;
//     else
//         rDebounce = 10;   
// 	for(row_index=0;row_index<7;row_index++)        
//         	bufKB_InMap[row_index] = KB_GetColStatus();   
// 	if(rDebounce == 1)
// 	{          
//         for(i=0;i<7;i++)
//         {
//             row_index = i;
// 			if(rDebounce == 1)
// 			{
// 				for(j = 0; j<17;j++)
// 				{
// 					col_index = j;
// 					key_index = (col_index<<3)+i;
// 					if(bufKB_Debounce[key_index] != 0)
// 					{
// 						bufKB_Debounce[key_index]++;
// 						if(bufKB_Debounce[key_index] == 50)
// 						{
// 							bufKB_Debounce[key_index] = 0;
// 						}
// 					}
// 					else if((bufKB_ChkMap[i] & (0x01<<j) ) != (bufKB_InMap[i] & (0x01<<j)))
// 					{
// 						if(bufKB_Debounce[key_index] == 0)			//?????
// 						{		
// 							bufKB_Debounce[key_index]  = 1;
// 							bufKB_ChkMap[i] = (bufKB_InMap[i] & (0x01 << j)) ? (bufKB_ChkMap[i] | (0x01 << j)) : (bufKB_ChkMap[i] & ~(0x01 << j));
// 							bmKBMakeFlag = 0;
// 							if(((bufKB_ChkMap[i]>>j)&0x01) == 0x01)
// 							{
// 								bmKBMakeFlag = 1;
// 								key_api = keyboard_api_pos_tab[key_index];
// 							}
// 							nKB_CR_Code = keyboard_usage_tab[key_index];
// 							if(nKB_CR_Code != 0)
// 							{
// 								KB_MakeFunction();	
// 							}
// 						}
// 					}
// 				}
// 			}

//             if(bufKB_InMap[i] != bufKB_ChkMap[i] && rDebounce != 1)		//?????
//             {
// /*---------------------------------------????????------------------------------------------------------*/				
// 				if(bufKB_Debounce[i] == 0)
// 				{
// 					bufKB_ChkMap[i] = bufKB_InMap[i];
//             		KB_DebounceCnt[i] = 0x01;
// 				}				
// /*---------------------------------------------------------------------------------------------*/
//             }
//             if(KB_DebounceCnt[i] != 0)
//             {
//                 KB_DebounceCnt[i]++;                                
//                 if(KB_DebounceCnt[i]>= rDebounce)
//                 {
//                     KB_DebounceCnt[i] = 0;
//                     KB_change_map = bufKB_ChkMap[i] ^ bufKB_OldMap[i];
//                     if(KB_change_map != 0)
//                     {
//                         KB_RowCurrentStatus = bufKB_ChkMap[i];
//                         bufKB_OldMap[i] = bufKB_ChkMap[i];
//                         KB_ConvertUsage();
//                     }                              
//                 }
//             }
//         }        
//     }
// }

__HIGH_CODE
void fnKB_OneRow_OutputLOW(uint8_t index)
{
	switch(index)
	{
		case(0):
			ROW0_OUT_LOW; 
			break;
		case(1):
			ROW1_OUT_LOW; 
			break;
		case(2):
			ROW2_OUT_LOW; 
			break;
		case(3):
			ROW3_OUT_LOW; 
			break;
		case(4):
			ROW4_OUT_LOW; 
			break;
		case(5):
			ROW5_OUT_LOW; 
			break;
		case(6):
			ROW6_OUT_LOW; 
			break;
		default:
			break;
	}
}
__HIGH_CODE
void All_Row_Set_HIGH(void)
{
    GPIOA_SetBits(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6);
}

uint8_t bufKB_Debounce[168] = {0};
uint32_t powers[17] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536};
uint8_t key_index_col[17]={ 0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
__HIGH_CODE
void KB_Scan(void)
{
    uint8_t i,rDebounce,key_api;
	uint8_t KB_DebounceIndex,j;
	uint32_t Q_KB_change_map,k;
     if((led_mode == LED_PWR_MODE)||(led_mode == LED_RESET_MODE))
	return;	      
    if(rKBDelayMode == 1 &&( (nvs_flash_info.led_onoff && work_mode == MODE_USB) || (!nvs_flash_info.led_onoff && work_mode != MODE_BT)))//按键延迟1
    {
        for(row_index=0;row_index<KB_TABLE_ROW_SIZE;row_index++) 
		{
            bufKB_InMap[row_index] = KB_GetColStatus();    
                        {
                                for(j = 0; j<KB_TABLE_COLUMN_SIZE;j++)
                                {
                                        col_index = j;
                                        key_index = (col_index<<3)+row_index;
                                        if(bufKB_Debounce[key_index] != 0)
                                        {
                                                bufKB_Debounce[key_index]++;
                                                if(bufKB_Debounce[key_index] == 200)
                                                {
                                                        bufKB_Debounce[key_index] = 0;
                                                }
                                        }
                                        else if((bufKB_ChkMap[row_index] & (0x01<<j) ) != (bufKB_InMap[row_index] & (0x01<<j)))
                                        {
                                                if(bufKB_Debounce[key_index] == 0)                        //先处理按键
                                                {                
                                                        bufKB_Debounce[key_index]  = 1;
                                                        bufKB_ChkMap[row_index] = (bufKB_InMap[row_index] & (0x01 << j)) ? (bufKB_ChkMap[row_index] | (0x01 << j)) : (bufKB_ChkMap[row_index] & ~(0x01 << j));
                                                        bmKBMakeFlag = 0;
                                                        if(((bufKB_ChkMap[row_index]>>j)&0x01) == 0x01)
                                                        {
                                                                bmKBMakeFlag = 1;
																key_api = keyboard_api_pos_tab[key_index];
/*-------------------------------------------按键打断宏功能-------------------------------------------*/
																if(f_MacroPlay == 1 && KB_marcoApiIndex != key_api)
																{
																	KB_API_MacroRelease();
																	f_MacroPlay = 0;
																}	
/*-------------------------------------------按键打断宏功能-------------------------------------------*/
                                                        }
                                                        if(!nvs_flash_info.led_onoff)
                                                        {
                                                                uint8_t nextTail = (queueTail + 1) % KEY_EVENT_QUEUE_SIZE;
                                                                if(nextTail != queueHead) {
                                                                        keyEventQueue[queueTail].keyIndex = key_index;
                                                                        keyEventQueue[queueTail].makeFlag = bmKBMakeFlag;
                                                                        keyEventQueue[queueTail].valid = nKB_CR_Code;
                                                                        queueTail = nextTail;
                                                                }
                                                        }														
                                                        nKB_CR_Code = keyboard_usage_tab[key_index];
                                                        if(nKB_CR_Code != 0)
                                                        {
                                                                KB_MakeFunction();  
                                                                keyscan_sleep_update();      
                                                        }
                                                }
                                        }
                                }
                        }
            }
    }
    else 
    {
        for(row_index = 0; row_index < KB_TABLE_ROW_SIZE; row_index++) {
            bufKB_InMap[row_index] = KB_GetColStatus_Slow();                
        }
                if( work_mode == MODE_BT)
                        rDebounce = 3;
                else if((work_mode == MODE_2_4G && nvs_flash_info.led_onoff))
                {
                        rDebounce = 3;
                }
                else 
                rDebounce = 10;                      //按下松开默认debounce时间          
        for(i=0;i<KB_TABLE_ROW_SIZE;i++)
        {
            row_index = i;
            if(bufKB_InMap[i] != bufKB_ChkMap[i])
            {
                bufKB_ChgMap[i] = bufKB_ChkMap[i]^bufKB_InMap[i];
                bufKB_ChkMap[i] = bufKB_InMap[i];
                KB_DebounceCnt[i] = 0x01;
                                
            }
            if(KB_DebounceCnt[i] != 0)
            {
                KB_DebounceCnt[i]++;
                
                if(bufKB_InMap[i] == bufKB_ChgMap[i])                      //按键按下debounce        
                                {
                                        if( work_mode == MODE_BT)
                                                rDebounce = 3;
                                        else if((work_mode == MODE_2_4G && nvs_flash_info.led_onoff))
                                        {
                                                rDebounce = 3;
                                        }
                                        else 
                                        {
                                                if(rKBDelayMode == 1)
                                                                rDebounce = 1;
                                                else if(rKBDelayMode == 2)
                                                                rDebounce = 5;
                                                else if(rKBDelayMode == 3)
                                                                rDebounce = 10;
                                                else if(rKBDelayMode == 4)
                                                                rDebounce = 15;
                                                else if(rKBDelayMode == 5)
                                                                rDebounce = 20;
                                        }
                                }

                if(KB_DebounceCnt[i]>= rDebounce)
                {
                    KB_DebounceCnt[i] = 0;
                    KB_change_map = bufKB_ChkMap[i] ^ bufKB_OldMap[i];
                    if(KB_change_map != 0)
                    {
                        KB_RowCurrentStatus = bufKB_ChkMap[i];
                        bufKB_OldMap[i] = bufKB_ChkMap[i];
                        KB_ConvertUsage();
                    }                                                
                }
            }
        }        
    }
}

__HIGH_CODE
void fnKB_OneRow_OutputHIGH(uint8_t index)
{
	switch(index)
	{
		case(0):
			ROW0_OUT_HIGH; 
			break;
		case(1):
			ROW1_OUT_HIGH; 
			break;
		case(2):
			ROW2_OUT_HIGH; 
			break;
		case(3):
			ROW3_OUT_HIGH; 
			break;
		case(4):
			ROW4_OUT_HIGH; 
			break;
		case(5):
			ROW5_OUT_HIGH; 
			break;
		case(6):
			ROW6_OUT_HIGH; 
			break;
		default:
			break;
	}
}


void All_Col_SetInput(void)
{
    GPIOB_ModeCfg(KEY_C_3|KEY_C_4|KEY_C_5|
    KEY_C_6|KEY_C_7|KEY_C_8|KEY_C_9|KEY_C_10|
    KEY_C_11|KEY_C_12|KEY_C_13|KEY_C_14|KEY_C_15|
    KEY_C_16, GPIO_ModeIN_PD);
    GPIOA_ModeCfg(KEY_C_0|KEY_C_1|KEY_C_2, GPIO_ModeIN_PD);
}
__HIGH_CODE
void All_Row_Set_Low(void)
{
	//GPIOA_ModeCfg(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6 ,GPIO_ModeOut_PP_20mA);
    GPIOA_ResetBits(KEY_R_0|KEY_R_1|KEY_R_2|KEY_R_3|KEY_R_4|KEY_R_5|KEY_R_6);
}
const uint32_t bit_masks[] = {
    0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080,
    0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000
};

const uint32_t pb_bit_values[] = {
    0x00000200,  // PB9:  1 << 9
    0x00000100,  // PB8:  1 << 8
    0x00020000,  // PB17: 1 << 17
    0x00010000,  // PB16: 1 << 16
    0x00008000,  // PB15: 1 << 15
    0x00004000,  // PB14: 1 << 14
    0x00002000,  // PB11: 1 << 13
    0x00001000,  // PB10: 1 << 12
    0x00000080,  // PB7:  1 << 7
    0x00000040,  // PB6:  1 << 6
    0x00000020,  // PB5:  1 << 5
    0x00000010,  // PB4:  1 << 4
    0x00080000,  // PB19: 1 << 19
    0x00040000   // PB18: 1 << 18
};
__HIGH_CODE
uint32_t KB_GetColStatus(void)
{
	fnKB_OneRow_OutputLOW(row_index);
	All_Row_Set_HIGH();
	//DelayUs(2);
    uint32_t portb_status = GPIOB_ReadPort();
    uint32_t result = ((~GPIOA_ReadPort() >> 7) & 0x07);
	
    // ???????,????????
    result |= ((portb_status & pb_bit_values[0]) == 0) ? bit_masks[3] : 0;   // PB9 -> COL3
    result |= ((portb_status & pb_bit_values[1]) == 0) ? bit_masks[4] : 0;   // PB8 -> COL4
    result |= ((portb_status & pb_bit_values[2]) == 0) ? bit_masks[5] : 0;   // PB17 -> COL5
    result |= ((portb_status & pb_bit_values[3]) == 0) ? bit_masks[6] : 0;   // PB16 -> COL6
    result |= ((portb_status & pb_bit_values[4]) == 0) ? bit_masks[7] : 0;   // PB15 -> COL7
    result |= ((portb_status & pb_bit_values[5]) == 0) ? bit_masks[8] : 0;   // PB14 -> COL8
    result |= ((portb_status & pb_bit_values[6]) == 0) ? bit_masks[9] : 0;   // PB11 -> COL9
    result |= ((portb_status & pb_bit_values[7]) == 0) ? bit_masks[10] : 0;  // PB10 -> COL10
    result |= ((portb_status & pb_bit_values[8]) == 0) ? bit_masks[11] : 0;  // PB7 -> COL11
    result |= ((portb_status & pb_bit_values[9]) == 0) ? bit_masks[12] : 0;  // PB6 -> COL12
    result |= ((portb_status & pb_bit_values[10]) == 0) ? bit_masks[13] : 0; // PB5 -> COL13
    result |= ((portb_status & pb_bit_values[11]) == 0) ? bit_masks[14] : 0; // PB4 -> COL14
    result |= ((portb_status & pb_bit_values[12]) == 0) ? bit_masks[15] : 0; // PB19 -> COL15
    result |= ((portb_status & pb_bit_values[13]) == 0) ? bit_masks[16] : 0; // PB18 -> COL16
    return result ;
}
__HIGH_CODE
uint32_t KB_GetColStatus_Slow(void)
{
    fnKB_OneRow_OutputLOW(row_index);
	DelayUs(4);
    uint32_t portb_status = GPIOB_ReadPort();
    uint32_t result = ((~GPIOA_ReadPort() >> 7) & 0x07);
	All_Row_Set_HIGH();
    // ???????,????????
    result |= ((portb_status & pb_bit_values[0]) == 0) ? bit_masks[3] : 0;   // PB9 -> COL3
    result |= ((portb_status & pb_bit_values[1]) == 0) ? bit_masks[4] : 0;   // PB8 -> COL4
    result |= ((portb_status & pb_bit_values[2]) == 0) ? bit_masks[5] : 0;   // PB17 -> COL5
    result |= ((portb_status & pb_bit_values[3]) == 0) ? bit_masks[6] : 0;   // PB16 -> COL6
    result |= ((portb_status & pb_bit_values[4]) == 0) ? bit_masks[7] : 0;   // PB15 -> COL7
    result |= ((portb_status & pb_bit_values[5]) == 0) ? bit_masks[8] : 0;   // PB14 -> COL8
    result |= ((portb_status & pb_bit_values[6]) == 0) ? bit_masks[9] : 0;   // PB11 -> COL9
    result |= ((portb_status & pb_bit_values[7]) == 0) ? bit_masks[10] : 0;  // PB10 -> COL10
    result |= ((portb_status & pb_bit_values[8]) == 0) ? bit_masks[11] : 0;  // PB7 -> COL11
    result |= ((portb_status & pb_bit_values[9]) == 0) ? bit_masks[12] : 0;  // PB6 -> COL12
    result |= ((portb_status & pb_bit_values[10]) == 0) ? bit_masks[13] : 0; // PB5 -> COL13
    result |= ((portb_status & pb_bit_values[11]) == 0) ? bit_masks[14] : 0; // PB4 -> COL14
    result |= ((portb_status & pb_bit_values[12]) == 0) ? bit_masks[15] : 0; // PB19 -> COL15
    result |= ((portb_status & pb_bit_values[13]) == 0) ? bit_masks[16] : 0; // PB18 -> COL16
    return result ;
}

__HIGH_CODE
void Update_UsageBuf() 
{
	uint8_t i;
	
	if(f_RecordLED == 1)
	{
		bmSendKBFlag = 0;
		bmSendConsumerFlag = 0;
		return;
	}
	if(nKB_CR_Code >= KEY_LEFTCTRL && nKB_CR_Code <= KEY_RIGHTGUI) 
	{
		bmSendKBFlag = 1;
		if(bmKBMakeFlag) {
			bufKB_Usage[1] |= Mask_Table[nKB_CR_Code & 0x07];
		} else {
			bufKB_Usage[1] &= ~Mask_Table[nKB_CR_Code & 0x07];
		}
	}
	else if(nKB_CR_Code >= CSMKEY_BASE && nKB_CR_Code <= CSMKEY_BASE_END) 
	{
		bmSendConsumerFlag = 1;
		if(bmKBMakeFlag) {
			bufKB_Consumer[1] = Keyboard_USB_Consumer_Table[nKB_CR_Code - CSMKEY_BASE] & 0xFF;
			bufKB_Consumer[2] = (Keyboard_USB_Consumer_Table[nKB_CR_Code - CSMKEY_BASE] >> 8) & 0xFF;
		} else {
			    for(int j = 1; j < 3; j++)
                {
                    bufKB_Consumer[j] = 0;
                }
		}
	}
	else 
	{
		if(bmKBMakeFlag) 
		{
			if(nKB_SendKBCnt < 5) 
			{
				if(nKB_SendKBCnt != 0)
				{
						for(i =0 ;i<nKB_SendKBCnt;i++)
						{
							if(bufKB_Usage[3+i] == nKB_CR_Code)
									return;
						}
				}
				bufKB_Usage[3+nKB_SendKBCnt] = nKB_CR_Code;
				nKB_SendKBCnt ++;
				bmSendKBFlag = 1;
			}
			else 
			{
				if(nKB_CR_Code < 0x78) {
					bufKB_bUsage[(nKB_CR_Code>>3)+1] |= Mask_Table[nKB_CR_Code&0x07];
					bmSendKB1KeyFlag = 1;
				}
			}
		}
		else 
		{
			if(nKB_SendKBCnt != 0)
			{
				if(bufKB_Usage[3+nKB_SendKBCnt]==nKB_CR_Code)
				{
					bufKB_Usage[3+nKB_SendKBCnt] = 0;
					bmSendKBFlag = 1;
					nKB_SendKBCnt--;	
				}
				else
				{					
					for(i=0;i<nKB_SendKBCnt;i++)
					{
						if(bufKB_Usage[3+i]==nKB_CR_Code)
						{
							for(;i<(nKB_SendKBCnt-1);i++)
							{
								bufKB_Usage[3+i] = bufKB_Usage[4+i];
							}
							bufKB_Usage[3+i] = 0;
							bmSendKBFlag = 1;
							nKB_SendKBCnt--;
							return;
						}
					}
				}
			}
			if(nKB_CR_Code < 0x78)
			{
				bmSendKB1KeyFlag = 1;
				bufKB_bUsage[(nKB_CR_Code>>3)+1] &= (0xFF^Mask_Table[nKB_CR_Code&0x07]);				
			}

		}
	}
}

__HIGH_CODE
void AllKey_Release(void)
{
	uint8_t i,sum = 0;
	for(i=1;i<9;i++)
	{
		sum |= bufKB_Usage[i];
	}
	if(sum != 0)
	{
		bmSendKBFlag = 1;
		nKB_SendKBCnt = 0;
		for(i=1;i<9;i++)
		{
		  bufKB_Usage[i] = 0;
		}
	}
	
	sum = 0;
	for(i=1;i<16;i++)
	{
		sum |= bufKB_bUsage[i];
	}
	if(sum != 0)
	{
		bmSendKB1KeyFlag = 1;
		for(i=1;i<16;i++)
		{
		  bufKB_bUsage[i] = 0;
		}
	}
	
	sum = 0;
	for(i=1;i<3;i++)
	{
		sum |= bufKB_Consumer[i];
	}
	if(sum != 0)
	{
		bmSendConsumerFlag = 1;
		for(i=1;i<3;i++)
		{
		  bufKB_Consumer[i] = 0;
		}
	}
	
	if(bufKB_System[1] != 0)
	{
		bmSendSystemFlag = 1;
		bufKB_System[1] = 0;
	}


	sum = 0;
	for(i=1;i<6;i++)
	{
		sum |= bufKB_Mouse[i];
	}
	if(sum != 0)
	{
		bmSendMouseFlag = 1;
		for(i=1;i<6;i++)
		{
		  bufKB_Mouse[i] = 0;
		}
	}	
    rLKey_Cnt = 0;		
	rHoldKey_Status &= ~0x01;	
}


void KB_MacroPlay(void)
{
	KB_MacroPalyDelay++;
	if(KB_MacroPalyDelay >= 50)
	{
		if(bmDoubleClickPlay)
		{
			rMacro_AddrIndex++;
			if(rMacro_AddrIndex&0x01)
				KB_API_MacroRelease();	
			else 
			{
				bmKBMakeFlag = 1;
				nKB_CR_Code = *KEY_TAP + rMacro_AddrIndex;
				PRINT("nKB_CR_Code = %d",nKB_CR_Code);
				Update_UsageBuf();	
			}
			
			if(rMacro_AddrIndex>=7)
			{
				bmDoubleClickPlay = 0;				
			}
		}	
	}
}
uint8_t MacroKeyBuf[128];
uint8_t MacroKeyIndex = 0;
__HIGH_CODE
void KB_API_MacroRelease(void)
{
	uint8_t i = 0;
	uint8_t MakeTemp = bmKBMakeFlag;
	uint8_t sum;

	sum = 0;
	for(i=1;i<6;i++)
	{
		sum |= bufKB_Mouse[i];
	}
	if(sum != 0)
	{
		bmSendMouseFlag = 1;
		for(i=1;i<6;i++)
		{
		  bufKB_Mouse[i] = 0;
		}
	}	
	for(i = 0; i<128;i++)
	{
		if(MacroKeyBuf[i] != 0)
		{
			nKB_CR_Code = MacroKeyBuf[i];
			bmKBMakeFlag = 0;
			MacroKeyBuf[i] = 0;
			Update_UsageBuf();
		}
	}
	// bmKBMakeFlag = MakeTemp;

}

__HIGH_CODE
void KB_API_SetKeyBuf(uint8_t Code)
{
	uint8_t i = 0;
	if(bmKBMakeFlag == 1)
	{
		MacroKeyBuf[MacroKeyIndex] = Code;
		MacroKeyIndex++;
		if(MacroKeyIndex >= 128)
			MacroKeyIndex = 0;
	}
	else
	{
		for(i = 0; i < 128; i++)
		{
			if(MacroKeyBuf[i] == Code)
			{
				MacroKeyBuf[i] = 0;
				return;
			}
		}
	}
}
/*****************************************************************************
* Function		: KB_API_MacroPaly
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
__HIGH_CODE
void KB_API_MacroPaly(void)
{
	uint8_t f_make,i;
	uint8_t temp[2];
	uint32_t addr;
	if(f_MacroPlay == 0)
		return;
	rMacro_DelayCnt[0]++;
	if(rMacro_DelayCnt[0]>=rMacro_DelayCnt[1])
	{
		addr =  BUILD_UINT32(macro[rMacro_NO*4],macro[rMacro_NO*4+1],macro[rMacro_NO*4+2],macro[rMacro_NO*4+3]);
		rMacro_num[0] += 1;
		rMacro_DelayCnt[0] = 0;
		rMacro_DelayCnt[1] = macro[rMacro_num[0]*4+addr]|(macro[rMacro_num[0]*4+1+addr]<<8);
		temp[0] = macro[rMacro_num[0]*4 + addr + 3];
		temp[1] = macro[rMacro_num[0]*4 + addr + 2];
        PRINT("temp[0] = %d\n",temp[0]);
		PRINT("temp[1] = %d\n",temp[1]);
		PRINT("addr = %x\n",addr);
			f_make = 0;
		if((temp[0]&0x80) == 0x80) 
			f_make = 1;
		
		temp[0] = temp[0]&0x70;
		if(temp[0] == 0x10)
		{
			// for(i= 0;i < 5;i++)
			// {
			// 	bufKB_Mouse[i] = 0;
			// }      			
			bmSendMouseFlag = 1;
			if(f_make)
			 bufKB_Mouse[1] |= temp[1];
			else
			 bufKB_Mouse[1] &= ~temp[1];	
		}
		else if(temp[0] == 0x20)
		{
			bufKB_Mouse[4] = temp[1];
		}
		else if(temp[0] == 0x30)
		{
			nKB_CR_Code = temp[1];
//			if((nKB_CR_Code>=0xE0)&&(nKB_CR_Code<=0xE7))
//				nKB_CR_Code -= 0x40;
			
			bmKBMakeFlag = 0;
			if(f_make)
				bmKBMakeFlag = 1;
				 KB_API_SetKeyBuf(nKB_CR_Code);
			Update_UsageBuf();
		}
			
		
		if(rMacro_num[0]>=rMacro_num[1])				//篓潞?隆陇?2拢陇隆陇?篓陋篓潞3篓娄
		{
			if(rMacro_mode == 0)
			{
				f_MacroPlay = 0;	
				 KB_API_MacroRelease();			
			}

			else
			{
				if(rMacro_mode == 1)							//?-?隆陇隆盲?篓潞y篓潞?隆陇?篓陋篓潞3篓娄
				{
					rMacro_RepeatTime[0]++;
					if(rMacro_RepeatTime[0]>=rMacro_RepeatTime[1])
					{
						f_MacroPlay = 0;				
						 KB_API_MacroRelease();
						return;
					}
				}
				else if(rMacro_mode == 3)
				{			
					rMacro_RepeatTime[0]++; 
					if((rMacro_RepeatTime[0]>=rMacro_RepeatTime[1])&&(f_MacroPlay_Break))
					{
						f_MacroPlay_Break = 0;
						f_MacroPlay = 0;				
						KB_API_MacroRelease();	
						return;
					}
				}
				rMacro_DelayCnt[0] = 0;
				rMacro_DelayCnt[1] = 10;
				rMacro_num[0] = 0;
				rMacro_num[1] = (macro[addr]|(macro[addr+1]<<8))/2 ;
			}

		}
	}
}
__HIGH_CODE
void Process_LED_Events(void)
{
    // 添加到事件队列
    while(queueHead != queueTail) {
        // if(keyEventQueue[queueHead].valid != CSMKEY_ALCALCULATOR_INDEX &&  keyEventQueue[queueHead].valid != CSMKEY_PLAYPAUSE_INDEX && keyEventQueue[queueHead].valid != CSMKEY_NTRACK_INDEX && keyEventQueue[queueHead].valid != KEY_WinLock &&  keyEventQueue[queueHead].valid != CSMKEY_PTRACK_INDEX && keyEventQueue[queueHead].valid != CSMKEY_MUTE_INDEX)
		// if( keyEventQueue[queueHead].valid != CSMKEY_MUTE_INDEX)
        {
            // key_index = keyEventQueue[queueHead].keyIndex;
            // bmKBMakeFlag = keyEventQueue[queueHead].makeFlag;
            fnKB_LEDDisPlayInit(keyEventQueue[queueHead].keyIndex,keyEventQueue[queueHead].makeFlag);
        }
        queueHead = (queueHead + 1) % KEY_EVENT_QUEUE_SIZE;
    }
}
