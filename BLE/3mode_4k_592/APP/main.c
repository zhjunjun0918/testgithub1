/********************************** (C) COPYRIGHT *******************************
 * File Name          : rf_test.c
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
#include "hiddev.h"
#include "hidkbd.h"
#include "usb.h"
#include "hidkbd.h"
#include <keyscan.h>
#include "keyboard.h"
#include "keydefine.h"
#include "EC10.h"
#include <manu.h>
#include "IC5283.h"


/*********************************************************************
 * GLOBAL TYPEDEFS
 */
__attribute__((__aligned__(4))) uint32_t MEM_BUF[BLE_MEMHEAP_SIZE / 4];

const uint8_t VER[]={"V-2.30"};


__attribute__((used))
__HIGH_CODE
void process_main( void )
{
    while(1)
    {
#if DELAY_TEST
        GPIOA_ResetBits(KEY_C_1);
        DelayUs(5);
        if(!GPIOA_ReadPortPin(KEY_R_3))
        {
            extern uint32_t TEST_32k_cnt_1,TEST_32k_cnt_2,TEST_32k_cnt_3;
            if(TEST_32k_cnt_2>TEST_32k_cnt_3)
                TEST_32k_cnt_3 = RTC_GetCycle32k();
        }
        GPIOA_SetBits(KEY_C_1);
#endif
        TMOS_SystemProcess();
        access_recv_usb_data_process( );
        if(!wait_tx_flag)
        {
            if(RF_state.RF_con_status==RF_CON_CONNECTED)
            {
                if(tx_end_flag)
                {
                    keyscan_scan_process();
                    tx_end_flag = FALSE;
                }
            }
            else
            {
                keyscan_scan_process();
            }
        }
        RF_sync();
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
//        if(work_mode==MODE_2_4G)
//        {
//            if((report_rate>500) && (R8_TMR0_CTRL_MOD & RB_TMR_COUNT_EN))
//            {
//                LowPower_Idle();
//            }
//        }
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
    R32_PA_PU |= 0xFFFFFFFF;
    R32_PB_PU |= 0xFFFFC3FF;
#ifdef DEBUG
    GPIOB_ResetBits( 1<<23 );
    GPIOB_ModeCfg( 1<<23, GPIO_ModeOut_PP_5mA );
    UART2_DefInit( );
    UART2_BaudRateCfg( 921600 );
    GPIOPinRemap(ENABLE, RB_PIN_UART2);
#endif

    GPIOA_ModeCfg(KEY_BT|KEY_2_4G ,GPIO_ModeIN_PU);
    GPIOB_ModeCfg(KEY_CABLE|KEY_CHARGE ,GPIO_ModeIN_PU);

    PRINT("start. %s %s\n",__DATE__,VER);
    PRINT( "%s\n", VER_LIB );
    nvs_flash_init();

//    if(!KEY_CABLE_ST)
//    {
//        work_mode = MODE_USB;
//    }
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
    }

    PRINT( "work_mode %x\n", work_mode );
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
    RF_Init( );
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
