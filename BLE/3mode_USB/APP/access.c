/********************************** (C) COPYRIGHT *******************************
 * File Name          : access.c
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
#include "CH58x_common.h"
#include "access.h"
#include "nvs_flash.h"
#include "ota.h"
#include <ch585_usbhs_device.h>
#include "usb.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */

/*******************************************************************************
 * @fn      access_recv_usb_data_process
 *
 * @brief   usb模式收到数据
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
void access_recv_usb_data_process( )
{
    if(USBFS_EP5_RX_len)
    {
        // 用户自定义数据
        PRINT( "USBFS_EP5_RX \n" );
        USBFS_EP5_RX_len = 0;
        R8_UEP5_CTRL ^= RB_UEP_R_TOG;       //IN事务的DATA切换一下。设定将要发送的包的PID。
    }
    if(USBFS_EP6_RX_len)
    {
//        PRINT( "USBFS_EP6_RX_len \n" );
        OTA_USB_IAPWriteData(pEP6_OUT_DataBuf, USBFS_EP6_RX_len);
        USBFS_EP6_RX_len = 0;
        R8_UEP6_CTRL ^= RB_UEP_R_TOG;       //IN事务的DATA切换一下。设定将要发送的包的PID。
    }
}

/******************************** endfile  ******************************/
