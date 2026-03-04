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
#include "CH58x_common.h"
#include "nvs_flash.h"
#include "ota.h"
#include <ch585_usbhs_device.h>
#include "usbd_composite_km.h"
#include "usb.h"
#include "access.h"


/*********************************************************************
 * GLOBAL TYPEDEFS
 */
const uint8_t VER[]={"V-1.00"};

uint16_t OTA_event=0;

__attribute__((used))
__HIGH_CODE
void process_main( void )
{
    while(1)
    {
        if(!GPIOB_ReadPortPin(1<<22))
        {
            sys_safe_access_enable();
            R16_INT32K_TUNE = 0xFFFF;
            sys_safe_access_disable();
            sys_safe_access_enable();
            R8_RST_WDOG_CTRL |= RB_SOFTWARE_RESET;
            sys_safe_access_disable();
        }
        access_recv_usb_data_process( );
        OTA_event = OTA_ProcessEvent(OTA_event);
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
    R8_UART2_IER = 0;
#ifdef DEBUG
    GPIOB_ResetBits( 1<<23 );
    GPIOB_ModeCfg( 1<<23, GPIO_ModeOut_PP_5mA );
    UART2_DefInit( );
    UART2_BaudRateCfg( 921600 );
    GPIOPinRemap(ENABLE, RB_PIN_UART2);
#endif

    PRINT("start. %s %s\n",__DATE__,VER);
//    nvs_flash_init();
    USB_Uinit();
    DelayMs(50);
#if (USB_HS_MODE)
        /* Initialize USBHS interface to communicate with the host  */
    USBHS_Device_Init(ENABLE);
#else
     USB_Init();
#endif
    process_main( );
}

/******************************** endfile @ main ******************************/
