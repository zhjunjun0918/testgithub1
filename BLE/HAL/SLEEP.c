/********************************** (C) COPYRIGHT *******************************
 * File Name          : SLEEP.c
 * Author             : WCH
 * Version            : V1.2
 * Date               : 2022/01/18
 * Description        : 睡眠配置及其初始化
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/******************************************************************************/
/* 头文件包含 */
#include "HAL.h"
#include "access.h"
#include "app.h"
#include "IC5283.h"
#include <keyscan.h>


pfnLowPowerGapProcessCB_t LowPowerGapProcess;
/*******************************************************************************
 * @fn          CH58x_LowPower
 *
 * @brief       启动睡眠
 *
 * @param       time  - 唤醒的时间点（RTC绝对值）
 *
 * @return      state.
 */
__HIGH_CODE
uint32_t CH58x_LowPower(uint32_t time)
{
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
    volatile uint32_t i;
    uint32_t time_tign, time_sleep, time_curr;
    unsigned long irq_status;

    if(work_mode==MODE_BT)
    {
        if(!idel_sleep_flag)
        {
            if(!power_save_mode)
            return 3;
        }
    }
    else {
        if(!idel_sleep_flag)
            return 3;
    }
 
//    if(led_onoff)
    if((R32_PA_OUT&LED_POWER))
        return 3;
    if(work_mode==MODE_USB)
        return 3;

    // 提前唤醒
    if (time <= WAKE_UP_RTC_MAX_TIME) {
        time_tign = time + (RTC_MAX_COUNT - WAKE_UP_RTC_MAX_TIME);
    } else {
        time_tign = time - WAKE_UP_RTC_MAX_TIME;
    }

    SYS_DisableAllIrq(&irq_status);
    time_curr = RTC_GetCycle32k();
    // 检测睡眠时间
    if (time_tign < time_curr) {
        time_sleep = time_tign + (RTC_MAX_COUNT - time_curr);
    } else {
        time_sleep = time_tign - time_curr;
    }

    // 若睡眠时间小于最小睡眠时间或大于最大睡眠时间，则不睡眠
    if ((time_sleep < SLEEP_RTC_MIN_TIME) || 
        (time_sleep > SLEEP_RTC_MAX_TIME)) {
        SYS_RecoverIrq(irq_status);
        return 2;
    }
//    PRINT("%d\n     ",time_sleep);
    RTC_SetTignTime(time_tign);
//        peripheral_enter_sleep();
    if(work_mode!=MODE_USB)
    {
        GPIOB_SetBits(KEY_C_3|KEY_C_4|KEY_C_5|
            KEY_C_6|KEY_C_7|KEY_C_8|KEY_C_9|KEY_C_10|
            KEY_C_11|KEY_C_12|KEY_C_13|KEY_C_14|KEY_C_15|
            KEY_C_16);
        GPIOA_SetBits(KEY_C_0|KEY_C_1|KEY_C_2);

    }
#if(DEBUG == Debug_UART2) // 使用其他串口输出打印信息需要修改这行代码
    while((R8_UART2_LSR & RB_LSR_TX_ALL_EMP) == 0)
    {
        __nop();
    }
#endif
    // LOW POWER-sleep模式
    if(!(R8_RTC_FLAG_CTRL&RB_RTC_TRIG_FLAG))
    {
        uint8_t parm[8];
        RFEND_TXCtuneGet(parm);
        LowPower_Sleep(RB_PWR_RAM96K);
        if(!(R8_RTC_FLAG_CTRL&RB_RTC_TRIG_FLAG))
        {
            DelayUs(1600);
            RFEND_TXCtuneSet(parm);
            BLE_RegInit();
            HSECFG_Current(HSE_RCur_100); // 降为额定电流(低功耗函数中提升了HSE偏置电流)
            SYS_RecoverIrq(irq_status);
            return 0;
        }
        R8_RTC_FLAG_CTRL = (RB_RTC_TMR_CLR | RB_RTC_TRIG_CLR);
        if (time <= US_TO_RTC(370)) {
            time = time + (RTC_MAX_COUNT - US_TO_RTC(370));
        } else {
            time = time - US_TO_RTC(370);
        }

        time_curr = RTC_GetCycle32k();
        // 检测睡眠时间
        if (time < time_curr) {
            time_sleep = time + (RTC_MAX_COUNT - time_curr);
        } else {
            time_sleep = time - time_curr;
        }


        if ((time_sleep > 16) &&
            (time_sleep < SLEEP_RTC_MAX_TIME))
        {
            RTC_SetTignTime(time);
            sys_safe_access_enable();
            R8_HFCK_PWR_CTRL |= RB_CLK_XT32M_KEEP;
            sys_safe_access_disable();
            if(!(R8_RTC_FLAG_CTRL&RB_RTC_TRIG_FLAG))
            {
                LowPower_Halt();
            }
        }
        RFEND_TXCtuneSet(parm);
        BLE_RegInit();
        R8_RTC_FLAG_CTRL = (RB_RTC_TMR_CLR | RB_RTC_TRIG_CLR);
        HSECFG_Current(HSE_RCur_100); // 降为额定电流(低功耗函数中提升了HSE偏置电流)
        SYS_RecoverIrq(irq_status);

        return 0;
    }
#endif
    SYS_RecoverIrq(irq_status);
    return 3;
}

/*******************************************************************************
 * @fn      LowPowerGapProcess_Register
 *
 * @brief   注册低功耗唤醒间隙执行回调
 *
 * @param   None.
 *
 * @return  None.
 */
void LowPowerGapProcess_Register(pfnLowPowerGapProcessCB_t cb)
{
    if((uint32_t)cb & 0x20000000)
    {
        LowPowerGapProcess = cb;
    }
}

/*******************************************************************************
 * @fn      HAL_SleepInit
 *
 * @brief   配置睡眠唤醒的方式   - RTC唤醒，触发模式
 *
 * @param   None.
 *
 * @return  None.
 */
void HAL_SleepInit(void)
{
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
    sys_safe_access_enable();
    R8_SLP_WAKE_CTRL |= RB_SLP_RTC_WAKE; // RTC唤醒
    sys_safe_access_disable();
    sys_safe_access_enable();
    R8_RTC_MODE_CTRL |= RB_RTC_TRIG_EN;  // 触发模式
    sys_safe_access_disable();
    PFIC_EnableIRQ(RTC_IRQn);
#endif
}
