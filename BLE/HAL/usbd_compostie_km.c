/********************************** (C) COPYRIGHT *******************************
 * File Name          : usbd_composite_km.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2024/07/31
 * Description        : USB keyboard and mouse processing.
*********************************************************************************
* Copyright (c) 2024 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/

/*******************************************************************************/
/* Header Files */
#include <ch585_usbhs_device.h>
#include <usbd_composite_km.h>
#include <access.h>

/*******************************************************************************/
/* Variable Definition */

typedef enum
{
    NoREADY = 0,
    READY = !NoREADY
} ErrorStatus;

/*********************************************************************
 * @fn      MCU_Sleep_Wakeup_Operate
 *
 * @brief   Perform sleep operation
 *
 * @return  none
 */
void MCU_Sleep_Wakeup_Operate( void )
{
    PRINT( "Sleep\r\n" );
    if(!access_state.deep_sleep_flag)
    {
        PRINT( "access_enter_deep_sleep\r\n" );
        access_enter_deep_sleep();
    }
    else {

//        R16_PIN_CONFIG &= ~RB_UDP_PU_EN;         // USB上拉电阻
//        R8_UDEV_CTRL |= RB_UD_LOW_SPEED;
//        mDelaymS(8);
//        R8_UDEV_CTRL &= ~RB_UD_LOW_SPEED;
//        R16_PIN_CONFIG |= RB_UDP_PU_EN;         // USB上拉电阻
//        PRINT("Wakeup_Operate!!!\n");
    }
//    PFIC_DisableAllIRQ( );

//    R8_USB2_CTRL &= ~USBHS_UD_PHY_SUSPENDM;
//    GPIOA_ClearITFlagBit(GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11);
//    GPIOB_ClearITFlagBit(GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3);
//
//    __WFE( );
//
//    R8_USB2_CTRL |= PHY_SUSPENDM;
//
//    if( GPIOA_ReadITFlagBit( (GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11) ) != RESET )
//    {
//        GPIOA_ClearITFlagBit(GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11);
//        USBHS_Send_Resume( );
//    }
//    else if ( GPIOB_ReadITFlagBit( (GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3) ) != RESET )
//    {
//        GPIOB_ClearITFlagBit(GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3);
//        USBHS_Send_Resume( );
//    }
//
//    PFIC_EnableAllIRQ( );
//    PRINT( "Wake\r\n" );
}
