/********************************** (C) COPYRIGHT *******************************
 * File Name          : rf.c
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
#include "CONFIG.h"
#include "HAL.h"
#include "RingMem.h"
#include "nvs_flash.h"
#include "access.h"
#include "app.h"
#include "RF.h"
#include "keyscan.h"

/*********************************************************************
 * GLOBAL TYPEDEFS
 */

#define RF_MAX_PACKET_LENGTH   60    // 收到包修改完下一个发送的包数据之后再等多少us后发送下一个包

uint8_t taskID;

uint8_t TX_DATA[1] = {0};
uint8_t RX_DATA[RF_MAX_PACKET_LENGTH] = {0};

#define RF_RX_TO_TX_WAIT   140    // 收到包修改完下一个发送的包数据之后再等多少us后发送下一个包

#define BIT_RE_TX      (1<<7)
#define BIT_C_FLAG      (1<<0)
#define BIT_S_FLAG      (1<<1)

#define PAIR_REQ_LEN        15
#define PAIR_ADV_LEN        10
#define PAIR_ADV_INTVAL      2   //  单位625us
#define PAIR_CH_NUM      3
const uint8_t PAIR_CH_LIST[PAIR_CH_NUM] = {8, 17, 26};
//uint8_t pair_device_mac[6] = {0};
uint8_t pair_adv[PAIR_ADV_LEN] = {0};
const uint32_t pair_access_address = 0x71764126;

#define CH_NUM      5
const uint8_t CH_LIST[CH_NUM] = {4, 13, 20, 28, 33};
//const uint8_t CH_LIST[CH_NUM] = {4, 4, 4, 4, 4};

RF_state_t RF_state={0};
uint32_t diff_count=0;

uint32_t RTC_count_diff(uint32_t last);
void RF_set_con_status(RF_con_status_t status);
uint8_t RF_check_con_status(RF_con_status_t status);
void RF_access_addr_config(uint32_t addr);
void RF_Wait_Tx_End(void);

#if CONFIG_RF_DEBUG_GPIO
uint16_t test_count;
#endif

uint16_t test_count;
#define RF_SEND_BUF_LEN      200   //  缓存5个包
typedef struct
{
    uint8_t re_send;
    uint8_t len;
    uint8_t pData[RF_MAX_PACKET_LENGTH];
}RF_send_buffer_t;
RF_send_buffer_t RF_send_buffer[RF_SEND_BUF_LEN]={0};
uint8_t RF_buf_out_idx=0;
uint8_t RF_buf_data_num=0;
// 表示上一个包被对方收到，此时能发新数据
uint8_t new_packet_flag=0;

pfnRFReceiveCB_t RF_receive_data = 0;

uint8_t con_send_report_flag=0;
uint8_t con_first_packet_flag=0;
int8_t rssi;
uint32_t irqv;
uint8_t diff_num;
// 上个连接间隔没收到包标志
uint8_t last_con_fail_flag=0;

volatile uint8_t tx_end_flag=0;

volatile uint8_t  gSleepFlag=0;
volatile uint8_t  wait_tx_flag=0;
/*********************************************************************
 * @fn      RF_receive_cb_register
 *
 * @brief   RF_receive_cb_register
 *
 * @return  none
 */
void RF_receive_cb_register(pfnRFReceiveCB_t cb)
{
    RF_receive_data = cb;
}

/*********************************************************************
 * @fn      RF_NEXT_BUF
 *
 * @brief   RF_NEXT_BUF
 *
 * @return  none
 */
__HIGH_CODE
void RF_NEXT_BUF(void)
{
    if(RF_send_buffer[RF_buf_out_idx].re_send)
    {
        RF_send_buffer[RF_buf_out_idx].re_send = 0;
        RF_buf_data_num--;
        (RF_buf_out_idx==(RF_SEND_BUF_LEN-1))?(RF_buf_out_idx=0):(RF_buf_out_idx++);
    }
}

/*********************************************************************
 * @fn      RF_TX_DATA
 *
 * @brief   RF_TX_DATA,
 *
 * @return  none
 */
__HIGH_CODE
void RF_TX_DATA(void)
{
    uint8_t state=0;
    tx_end_flag = FALSE;
    if(new_packet_flag)
    {
        if(RF_buf_data_num)
        {
            RF_send_buffer[RF_buf_out_idx].re_send = 1;
            RF_send_buffer[RF_buf_out_idx].pData[0] = TX_DATA[0];
            state = RF_Tx(RF_send_buffer[RF_buf_out_idx].pData, RF_send_buffer[RF_buf_out_idx].len, 0xFF, 0xFF);
        }
        else {
            state = RF_Tx(TX_DATA, 1, 0xFF, 0xFF);
        }
    }
    else
    {
        if(RF_buf_data_num && (RF_send_buffer[RF_buf_out_idx].re_send == 1))
        {
            RF_send_buffer[RF_buf_out_idx].re_send = 1;
            RF_send_buffer[RF_buf_out_idx].pData[0] = TX_DATA[0];
            state = RF_Tx(RF_send_buffer[RF_buf_out_idx].pData, RF_send_buffer[RF_buf_out_idx].len, 0xFF, 0xFF);
        }
        else {
            state = RF_Tx(TX_DATA, 1, 0xFF, 0xFF);
        }
    }
    if(!state)
    {
        RF_Wait_Tx_End();
    }
    // 如果有收到包，需要调用回调处理。此时发送已经完成，应用层可以处理数据
    if(RF_state.rx_falg && RF_receive_data)
    {
        RF_state.rx_falg = FALSE;
        RF_receive_data(&RX_DATA[3],RX_DATA[1]-1);
    }
//    PRINT("  %d %d\n",RF_state.last_voild_count%10000,rssi);
//    PRINT("%d\n",rssi);
}

/*********************************************************************
 * @fn      RF_send_data
 *
 * @brief   RF_send_data
 *
 * @return  none
 */
__HIGH_CODE
uint8_t RF_send_data(uint8_t *pData, uint8_t len)
{
    uint8_t input_idx;
    SYS_DisableAllIrq( &irqv );
    if((!RF_check_con_status(RF_CON_CONNECTED))&&
        (tmos_get_task_timer(taskID, SBP_RF_CLEAR_BUF_EVT)==0)&&
        ((tmos_get_event(taskID)&SBP_RF_CLEAR_BUF_EVT)==0))
    {
        tmos_start_task(taskID, SBP_RF_CLEAR_BUF_EVT, 160*5);
    }
    if(RF_buf_data_num==RF_SEND_BUF_LEN)
    {
//        PRINT("err rf max\n");
        SYS_RecoverIrq( irqv );
        return 0xFE;
    }
    input_idx = (RF_buf_out_idx+RF_buf_data_num)%RF_SEND_BUF_LEN;
    RF_send_buffer[input_idx].len = len+1;
    tmos_memcpy(&(RF_send_buffer[input_idx].pData[1]), pData, len);
    RF_buf_data_num++;
    SYS_RecoverIrq( irqv );
    return 0;
}

/*********************************************************************
 * @fn      RF_set_con_param
 *
 * @brief   RF_set_con_param
 *
 * @return  none
 */
uint8_t RF_set_con_param(uint16_t intval, uint16_t timeout)
{
    if(RF_check_con_status(RF_CON_CONNECTED))
    {
        return 0xFF;
    }
    RF_state.con_timeout = timeout;
    RF_state.con_intval = intval;
    return 0;
}

/*********************************************************************
 * @fn      RF_start_pair
 *
 * @brief   RF_start_pair
 *
 * @return  none
 */
__HIGH_CODE
uint8_t RF_start_pair(uint8_t send_report, uint8_t is_prv_access)
{
    wait_tx_flag = 0;
    if(!RF_check_con_status(RF_CON_IDEL))
    {
        return 0xFF;
    }
    RF_set_con_status(RF_CON_PAIRING);
    RF_state.adv_ch_idx = 0;
    if(tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
    {
        RF_state.adv_intval = PAIR_ADV_INTVAL*8;
    }
    else {
        RF_state.adv_intval = PAIR_ADV_INTVAL;
    }
    TX_DATA[0] &= ~BIT_S_FLAG;
    TX_DATA[0] |= BIT_C_FLAG;

    pair_adv[6] = RF_state.con_intval&0xFF;
    pair_adv[7] = (RF_state.con_intval>>8)&0xFF;
    pair_adv[8] = RF_state.con_timeout&0xFF;
    pair_adv[9] = (RF_state.con_timeout>>8)&0xFF;

    con_send_report_flag = send_report;
    if(con_send_report_flag)
    {
        last_led_data = 0xFF;
        access_tran_report( REPORT_CMD_LED, 0 );
    }

    if(is_prv_access)
    {
//        PRINT("prv acc\n");
        RF_access_addr_config((nvs_flash_info.access_addr[0]<<24)|(nvs_flash_info.access_addr[1]<<16)|
            (nvs_flash_info.access_addr[2]<<8)|nvs_flash_info.access_addr[3]);
//        PRINT("%x \n",(nvs_flash_info.access_addr[0]<<24)|(nvs_flash_info.access_addr[1]<<16)|
//            (nvs_flash_info.access_addr[2]<<8)|nvs_flash_info.access_addr[3]);
    }
    else
    {
        PRINT("gen acc\n");
        RF_access_addr_config(pair_access_address);
    }
#if CONFIG_RF_DEBUG_GPIO
    tmos_start_reload_task( taskID , SBP_RF_TEST_EVT,1600 );
#endif

//    tmos_start_reload_task( taskID , SBP_RF_TEST_EVT,1600 );
    tmos_set_event(taskID, SBP_RF_PAIR_TX_EVT);
//    tmos_start_task(taskID, SBP_RF_PAIR_TX_EVT, RF_state.adv_intval);
    return 0;
}

/*********************************************************************
 * @fn      RF_stop_pair
 *
 * @brief   RF_stop_pair
 *
 * @return  none
 */
uint8_t RF_stop_pair()
{
    wait_tx_flag = 0;
    if(RF_check_con_status(RF_CON_IDEL))
    {
        return 0xFF;
    }
    RF_Shut();
    RF_set_con_status(RF_CON_IDEL);
    // 清空buff
    RF_buf_out_idx=0;
    RF_buf_data_num=0;
    tmos_stop_task(taskID, SBP_RF_PAIR_TX_EVT);
    return 0;
}

/*********************************************************************
 * @fn      RF_stop_connect
 *
 * @brief   RF_stop_connect
 *
 * @return  none
 */
uint8_t RF_stop_connect(uint8_t send_terminate)
{
    wait_tx_flag = 0;
    if(RF_check_con_status(RF_CON_IDEL))
    {
        return 0xFF;
    }
    RF_Shut();
#if CONFIG_RF_DEBUG_GPIO
    tmos_stop_task( taskID , SBP_RF_TEST_EVT );
#endif
    RF_state.last_rx_count = 0;

    // 清空buff
    RF_buf_out_idx=0;
    RF_buf_data_num=0;

    tmos_stop_task(taskID, SBP_RF_RF_TX_EVT);
    tmos_stop_task(taskID, SBP_RF_RF_RX_EVT);
    tmos_stop_task(taskID, SBP_RF_RF_TIMEOUT_EVT);
    tmos_stop_task(access_taskId, ACCESS_2_4_DIS_CON_EVT);

    // 上报蓝牙断开
    if(send_terminate && RF_check_con_status(RF_CON_CONNECTED))
    {
        access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
    }
    RF_set_con_status(RF_CON_IDEL);

    RF_state.adv_ch_idx = 0;
    return 0;
}

/*********************************************************************
 * @fn      RF_check_con_status
 *
 * @brief   RF_check_con_status
 *
 * @return  none
 */
void RF_ReStart( void )
{
    if(tmos_get_task_timer(taskID, SBP_RF_DISCONNECT_EVT))
    {
        RF_stop_connect(FALSE);
        access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
    }
    else
    {
        RF_stop_connect(TRUE);
    }
    if( !tmos_isbufset( nvs_flash_info.peer_mac, 0, 6 ) )
    {
        RF_start_pair(TRUE, TRUE);
        peripheral_connecting_cb();
    }
    else {
        RF_start_pair(TRUE, FALSE);
        peripheral_pairing_cb();
    }

}

/*********************************************************************
 * @fn      RF_check_con_status
 *
 * @brief   RF_check_con_status
 *
 * @return  none
 */
__HIGH_CODE
uint8_t RF_check_con_status(RF_con_status_t status)
{
    if(RF_state.RF_con_status==status)
        return (TRUE) ;
    else
        return (FALSE) ;
}

/*********************************************************************
 * @fn      RF_set_con_status
 *
 * @brief   RF_set_con_status
 *
 * @return  none
 */
__HIGH_CODE
void RF_set_con_status(RF_con_status_t status)
{
    RF_state.RF_con_status=status;
}

/*********************************************************************
 * @fn      RF_sync
 *
 * @brief   RF_sync
 *
 * @return  none
 */
__HIGH_CODE
void RF_sync()
{
    if(RF_state.RF_con_status==RF_CON_CONNECTED)
    {
      SYS_DisableAllIrq( &irqv );
//      PRINT("# %d\n",rtc_count_2-rtc_count_1);

        diff_count = RTC_count_diff(RF_state.last_voild_count);
//        if(diff_count%(RF_state.con_intval) == 0)
//        {
//#if CONFIG_RF_DEBUG_GPIO
//            GPIOA_ResetBits(GPIO_Pin_0);
//#endif
//            // 计算下个通道
//            RF_state.ch_idx = (RF_state.last_ch_idx + diff_count/(RF_state.con_intval))%CH_NUM;
//            RF_SetChannel(CH_LIST[RF_state.ch_idx]);
//            // 提前下一次的接收窗口，如果收到就刷新last_voild_count，没收到就提前接受点到dongle刚发完之后的位置。（dongle发1个包，最长300us）
//            if((diff_count/(RF_state.con_intval))==1)
//            {
//                if(RF_state.last_voild_count>=(RF_state.con_intval-10)/2)
//                {
//                    RF_state.last_voild_count-=((RF_state.con_intval-10)/2);
//                }
//                else {
//                    RF_state.last_voild_count=RF_state.last_voild_count+0xA8C00000-((RF_state.con_intval-10)/2);
//                }
//                PRINT("^\n");
//            }
//            else {
////                PRINT("$ %d\n",RF_state.last_voild_count%10000);
//                PRINT("$\n");
//            }
//            tmos_set_event(taskID, SBP_RF_RF_RX_EVT);
//        }
        diff_num = (diff_count)/(RF_state.con_intval);
//        if(diff_num>1)
//        {
//            RF_state.last_voild_count+=1;
//            if(RF_state.last_voild_count>=20)
//            {
//                RF_state.last_voild_count-=20;
//            }
//            else {
//                RF_state.last_voild_count=RF_state.last_voild_count+0xA8C00000-20;
//            }
//            while(diff_count < (RF_state.con_intval*(diff_num)))
//            {
//                diff_count = RTC_count_diff(RF_state.last_voild_count);
//            }
//        }
        if((diff_count)>=(RF_state.con_intval))
        {
//            PRINT("%d %d\n",diff_count,RF_state.con_intval);
#if CONFIG_RF_DEBUG_GPIO
            GPIOA_ResetBits(GPIO_Pin_0);
#endif
            RF_state.last_voild_count += diff_num*RF_state.con_intval;
            if(RF_state.last_voild_count>0xA8C00000)
              RF_state.last_voild_count -= 0xA8C00000;
            // 计算下个通道
            RF_state.ch_idx = (RF_state.last_ch_idx + diff_num)%CH_NUM;
            RF_state.last_ch_idx = RF_state.ch_idx;
            RF_SetChannel(CH_LIST[RF_state.ch_idx]);
            // 提前下一次的接收窗口，如果收到就刷新last_voild_count，没收到就提前接受点到dongle刚发完之后的位置。（dongle发1个包，最长300us）
            if((diff_num)==1)
            {
//                if(RF_state.last_voild_count>=(RF_state.con_intval-10)/2)
//                {
//                    RF_state.last_voild_count-=((RF_state.con_intval-10)/2);
//                }
//                else {
//                    RF_state.last_voild_count=RF_state.last_voild_count+0xA8C00000-((RF_state.con_intval-10)/2);
//                }

                if(last_con_fail_flag==1)
                {
                    if(RF_state.last_voild_count>=1)
                    {
                        RF_state.last_voild_count-=1;
                    }
                    else {
                        RF_state.last_voild_count=RF_state.last_voild_count+0xA8C00000-1;
                    }
                }
//                PRINT("^\n");
            }
            else {
//                PRINT("$ %d %d %d\n",diff_num,RF_state.last_voild_count%10000,rtc_count_2-rtc_count_1);
//                PRINT("$\n");
            }
            last_con_fail_flag ++;
            tmos_set_event(taskID, SBP_RF_RF_RX_EVT);
        }
        SYS_RecoverIrq( irqv );
    }
}

/*********************************************************************
 * @fn      RF_last_count_refresh
 *
 * @brief   RF_last_count_refresh
 *
 * @return  none
 */
__HIGH_CODE
void RF_last_count_refresh(uint32_t time)
{
    RF_state.last_voild_count = RTC_GetCycle32k();
    // 计算dongle发送包的时间点，对齐到32K计数值
//    time=time*4/125+2;
    if(RF_state.last_voild_count>time)
    {
        RF_state.last_voild_count-=time;
    }
    else {
        RF_state.last_voild_count=RF_state.last_voild_count+0xA8C00000-time;
    }

}

/*********************************************************************
 * @fn      RF_con_clk_refresh
 *
 * @brief   RF_con_clk_refresh
 *
 * @return  none
 */
__HIGH_CODE
void RF_con_clk_refresh(uint32_t time)
{
    uint32_t rtc_count = RTC_GetCycle32k();

//    RF_state.last_voild_count += RF_state.con_intval;
//    if(RF_state.last_voild_count>0xA8C00000)
//    {
//        RF_state.last_voild_count -= 0xA8C00000;
//    }
    if(rtc_count>time)
    {
        rtc_count-=time;
    }
    else {
        rtc_count+=(0xA8C00000-time);
    }
// 1  a8bffffff
    if(RF_state.last_voild_count>rtc_count)
    {
        if((RF_state.last_voild_count - rtc_count) <0x10000000)
        {
            if(RF_state.last_voild_count>1)
            {
                RF_state.last_voild_count-=1;
            }
            else {
                RF_state.last_voild_count=RF_state.last_voild_count+0xA8C00000-1;
            }
        }
        else {
            if(RF_state.last_voild_count<0xA8C00000)
            {
                RF_state.last_voild_count+=1;
            }
            else {
                RF_state.last_voild_count=RF_state.last_voild_count-0xA8C00000+1;
            }
        }
    }
    else {
        if((rtc_count - RF_state.last_voild_count) <0x10000000)
        {
            if(RF_state.last_voild_count<0xA8C00000)
            {
                RF_state.last_voild_count+=1;
            }
            else {
                RF_state.last_voild_count=RF_state.last_voild_count-0xA8C00000+1;
            }
        }
        else
        {
            if(RF_state.last_voild_count>1)
            {
                RF_state.last_voild_count-=1;
            }
            else {
                RF_state.last_voild_count=RF_state.last_voild_count+0xA8C00000-1;
            }
        }
    }

    // 计算dongle发送包的时间点，对齐到32K计数值
//    time=time*4/125+2;

}
/*********************************************************************
 * @fn      RTC_count_diff
 *
 * @brief   RTC_count_diff
 *
 * @return  none
 */
__HIGH_CODE
uint32_t RTC_count_diff(uint32_t last)
{
    uint32_t temp = RTC_GetCycle32k();
    if(last<=temp)
        return (temp - last) ;
    else
        return (temp+0xA8C00000 - last) ;
}

/*********************************************************************
 * @fn      RF_Wait_Tx_End
 *
 * @brief   手动模式等待发送完成，自动模式等待发送-接收完成，必须在RAM中等待，等待时可以执行用户代码，但需要注意执行的代码必须运行在RAM中，否则影响发送
 *
 * @return  none
 */
__HIGH_CODE
__attribute__((noinline))
void RF_Wait_Tx_End()
{
    uint32_t i=0;
    while(!tx_end_flag)
    {
        i++;
        __nop();
        __nop();
        // 约1ms超时
        if(i>(FREQ_SYS/1000/5))
        {
            tx_end_flag = TRUE;
        }
    }
}

/*********************************************************************
 * @fn      RF_2G4StatusCallBack
 *
 * @brief   RF 状态回调，此函数在中断中调用。注意：不可在此函数中直接调用RF接收或者发送API，需要使用事件的方式调用
 *          在此回调中直接使用或调用函数涉及到的变量需注意，此函数在中断中调用。
 *
 * @param   sta     - 状态类型
 * @param   crc     - crc校验结果
 * @param   rxBuf   - 数据buf指针
 *
 * @return  none
 */
__HIGH_CODE
void RF_2G4StatusCallBack(uint8_t sta, uint8_t crc, uint8_t *rxBuf)
{
    switch(sta)
    {
        case TX_MODE_TX_FINISH:
        {
            tx_end_flag = TRUE;
            if(RF_check_con_status(RF_CON_PAIRING))
            {
                tmos_set_event(taskID, SBP_RF_RF_RX_EVT);
            }
#if CONFIG_RF_DEBUG_GPIO
            GPIOA_ResetBits(GPIO_Pin_0);
#endif
            break;
        }
        case TX_MODE_TX_FAIL:
        {
            tx_end_flag = TRUE;
            break;
        }
        case TX_MODE_RX_DATA:
        {
            break;
        }
        case TX_MODE_RX_TIMEOUT: // Timeout is about 200us
        {
            break;
        }
        case RX_MODE_RX_DATA:   //发送时间等于 200us+8us+发送长度*4us  //收到包到运行完tim还有4us， 两次发送间隔10us
        {
            if (crc == 0)
            {
                if(RF_check_con_status(RF_CON_PAIRING))
                {
                    if((rxBuf[6]>=CH_NUM)||(rxBuf[1]!=PAIR_REQ_LEN))
                    {
                        break;
                    }
                    if(tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
                    {
                        PRINT( "n m\n" );
                        tmos_memcpy(nvs_flash_info.peer_mac, &(rxBuf[11]), 6);
                        tmos_memcpy(nvs_flash_info.access_addr, &rxBuf[2], 4);
                        RF_access_addr_config((nvs_flash_info.access_addr[0]<<24)|(nvs_flash_info.access_addr[1]<<16)|
                            (nvs_flash_info.access_addr[2]<<8)|nvs_flash_info.access_addr[3]);

                        nvs_flash_store();
                    }
                    else if(tmos_memcmp(nvs_flash_info.peer_mac, &(rxBuf[11]), 6))
                    {
                          uint32_t access_addr;
                          //简化算法
                          //提前一点打开接收
                          RF_last_count_refresh(rxBuf[1]/8+8+4);
                        GPIOA_ResetBits(GPIO_Pin_0);
                        rssi = (int8_t)rxBuf[0];
                        // 以dongle发送的连接应答为基准点
                        RF_set_con_status(RF_CON_CONNECTED);
                        access_addr = (rxBuf[2]<<24)|(rxBuf[3]<<16)|(rxBuf[4]<<8)|rxBuf[5];
                        RF_access_addr_config(access_addr);
                        // 更新通道
                        RF_state.last_ch_idx = rxBuf[6];
//                        RF_state.con_intval = rxBuf[7]|(rxBuf[8]<<8);
//                        RF_last_count_refresh(((rxBuf[1]*4+208)+4));
//                        RF_state.con_timeout = rxBuf[9]|(rxBuf[10]<<8);
//                        tmos_memcpy(pair_device_mac, &(rxBuf[11]), 6);
                        tmos_start_task( taskID , SBP_RF_RF_TIMEOUT_EVT,RF_state.con_timeout/20 );
                        tmos_stop_task(taskID, SBP_RF_DISCONNECT_EVT);
                        tmos_stop_task(taskID, SBP_RF_PAIR_TX_EVT);
                        tmos_stop_task(taskID, SBP_RF_CLEAR_BUF_EVT);
                        // 上报配对成功
                        con_first_packet_flag = TRUE;
                        if(!access_state.idel_sleep_flag)
                        {
                            if(con_send_report_flag)
                            {
                                PRINT("rs %d\n",rssi);
//                                PRINT("send con\n");
//                                tmos_start_task( taskID , SBP_RF_STORE_EVT, 16 );
                                access_tran_report(REPORT_CMD_STATE, STATE_CONNECTED);
//                              access_tran_report(REPORT_CMD_BATT_INFO, batt_val);
//                                access_report_batt_state();
                            }
                            else {
                                PRINT("c %d %d\n",RF_state.con_intval,RF_state.con_timeout);
                                tmos_stop_task(access_taskId, ACCESS_2_4_DIS_CON_EVT);
                            }
                        }
                        else {
                            PRINT("#r %d\n",rssi);
                            access_state.sleep_en = FALSE;
                        }
#if CONFIG_RF_DEBUG_GPIO
                        GPIOA_SetBits(GPIO_Pin_0);
//                        PRINT("C %d\n",RF_state.last_ch_idx);
                        GPIOA_ResetBits(GPIO_Pin_0);
#endif
                    }
                }
                else if(RF_check_con_status(RF_CON_CONNECTED))
                {
#if CONFIG_RF_DEBUG_GPIO
                    GPIOA_ResetBits(GPIO_Pin_0);
#endif
                    //如果收到包进这里之前被中断打断，延迟后才进这里，该包来不及应答，判断32K可知，误差超过5个计数值则丢掉当作没收到
//                    uint8_t temp;
//                    if(RF_state.last_rx_count)
//                    {
//                        temp = (RTC_count_diff(RF_state.last_rx_count)+1)%RF_state.con_intval;
//
//                        if((temp)>6)
//                        {
//#if CONFIG_RF_DEBUG_GPIO
//                            PRINT("t %d\n",temp);
//#endif
//                            return;
//                        }
//                    }
//                    RF_state.last_rx_count = RTC_GetCycle32k();
                    //简化算法
//                    RF_last_count_refresh(rxBuf[1]/8+8+2);
                    RF_con_clk_refresh(rxBuf[1]/8+8+4);
                    last_con_fail_flag = 0;
                    if((rxBuf[2]&BIT_C_FLAG) != (TX_DATA[0]&BIT_C_FLAG) )
                    {
//                        PRINT("t\n");
                        // 正确收到了包
                        TX_DATA[0] &= ~BIT_C_FLAG;
                        TX_DATA[0] |= (rxBuf[2]&BIT_C_FLAG);
                        TX_DATA[0] ^= BIT_S_FLAG;
                        if(con_first_packet_flag)
                        {
                            con_first_packet_flag = FALSE;
                        }
                        else
                        {
                            RF_NEXT_BUF();
                        }
                        new_packet_flag = 1;
                        if(rxBuf[1]>1)
                        {
                            if(rxBuf[1]>58)
                            {
//                                PRINT("len too long %d \n",rxBuf[1]);
//                                while(1);
                            }
                            else {
                                tmos_memcpy(RX_DATA, rxBuf, rxBuf[1]+2);
                                RF_state.rx_falg = TRUE;
                            }
                        }
                    }
//                    if(rxBuf[1]>1)
                    {
//                        wait_tx_flag = 1;
//                        tmos_memcpy(RX_DATA, rxBuf, rxBuf[1]+2);
//                        RF_state.rx_falg = TRUE;
                        TMR1_TimerInit(SYS2US( RF_RX_TO_TX_WAIT ));
//                        RF_last_count_refresh((rxBuf[1]*4+208)+4);
                    }
//                    else
//                    {
//                        TMR1_TimerInit(SYS2US(  RF_RX_TO_TX_WAIT ));
//                        RF_last_count_refresh((rxBuf[1]*4+208)+4);
                        //简化算法
//                        RF_last_count_refresh(rxBuf[1]/8+8);
//                    }
#if CONFIG_RF_DEBUG_GPIO

                    test_count++;
#endif
                    test_count++;
                    // 更新通道
                    RF_state.last_ch_idx = RF_state.ch_idx;
                    rssi = (int8_t)rxBuf[0];
                    tmos_start_task( taskID , SBP_RF_RF_TIMEOUT_EVT, RF_state.con_timeout/20 );
                }
            }

            break;
        }
        case RX_MODE_TX_FINISH:
        {
            break;
        }
        case RX_MODE_TX_FAIL:
        {
            break;
        }
    }
}

/*********************************************************************
 * @fn      RF_ProcessEvent
 *
 * @brief   RF 事件处理
 *
 * @param   task_id - 任务ID
 * @param   events  - 事件标志
 *
 * @return  未完成事件
 */
__HIGH_CODE
uint16_t RF_ProcessEvent(uint8_t task_id, uint16_t events)
{
    if(events & SYS_EVENT_MSG)
    {
        uint8_t *pMsg;

        if((pMsg = tmos_msg_receive(task_id)) != NULL)
        {
            // Release the TMOS message
            tmos_msg_deallocate(pMsg);
        }
        // return unprocessed events
        return (events ^ SYS_EVENT_MSG);
    }

    if(events & SBP_RF_TEST_EVT)
    {
#if CONFIG_RF_DEBUG_GPIO
        PRINT("RF T: %d %d\n", test_count, rssi);
        test_count=0;
#endif
        PRINT("RF T %d %d\n", test_count, rssi);
        test_count=0;
        return events ^ SBP_RF_TEST_EVT;
    }

    if(events & SBP_RF_RF_TIMEOUT_EVT)
    {
#if CONFIG_RF_DEBUG_GPIO
//        PRINT("con timeout\n");
#endif

        RF_state.last_rx_count = 0;
        RF_Shut();
        RF_set_con_status(RF_CON_IDEL);
        tmos_stop_task(taskID, SBP_RF_PAIR_TX_EVT);
        PRINT("tmot\n");

        tmos_start_task(taskID, SBP_RF_DISCONNECT_EVT, 1600*2);

        tmos_stop_task(taskID, SBP_RF_RF_TX_EVT);
        tmos_stop_task(taskID, SBP_RF_RF_RX_EVT);
        // 如果模式没变，则重新打开
        if(work_mode==MODE_2_4G)
        {
#if CONFIG_RF_DEBUG_GPIO
#endif
//            PRINT("pair\n");
            RF_start_pair(FALSE, TRUE);
        }
        return events ^ SBP_RF_RF_TIMEOUT_EVT;
    }

    if(events & SBP_RF_RF_TX_EVT)
    {
        RF_Shut();
        RF_TX_DATA();
        wait_tx_flag = 0;
        return events ^ SBP_RF_RF_TX_EVT;
    }

    if(events & SBP_RF_RF_RX_EVT)
    {
        RF_Shut();
#if CONFIG_RF_DEBUG_GPIO
        GPIOA_SetBits(GPIO_Pin_0);
#endif
        RF_Rx(TX_DATA, 10, 0xFF, 0xFF);
        return events ^ SBP_RF_RF_RX_EVT;
    }

    if(events & SBP_RF_PAIR_TX_EVT)
    {
        if(!RF_check_con_status(RF_CON_PAIRING))
        {
            return events ^ SBP_RF_PAIR_TX_EVT;
        }
        RF_Shut();
        RF_state.adv_ch_idx %= PAIR_CH_NUM;
        RF_SetChannel(PAIR_CH_LIST[RF_state.adv_ch_idx]);
#if CONFIG_RF_DEBUG_GPIO
        GPIOA_ResetBits(GPIO_Pin_0);
#endif
        RF_Tx(pair_adv, PAIR_ADV_LEN, 0xFF, 0xFF);
        RF_Wait_Tx_End();
//        PRINT("p\n");
        RF_state.adv_ch_idx++;
        tmos_start_task(taskID, SBP_RF_PAIR_TX_EVT, RF_state.adv_intval);
        return events ^ SBP_RF_PAIR_TX_EVT;
    }

    if(events & SBP_RF_CLEAR_BUF_EVT)
    {
        if(!RF_check_con_status(RF_CON_CONNECTED))
        {
            PRINT("CLEAR_BUF\n");
            // 清空buff
            RF_buf_out_idx=0;
            RF_buf_data_num=0;
        }
        return events ^ SBP_RF_CLEAR_BUF_EVT;
    }

    if(events & SBP_RF_STORE_EVT)
    {
//        if(need_store)
//        {
//            nvs_flash_1_store();
//            need_store = 0;
//        }
        return events ^ SBP_RF_STORE_EVT;
    }

    if(events & SBP_RF_DISCONNECT_EVT)
    {
        RF_state.last_rx_count = 0;
        RF_Shut();
        RF_set_con_status(RF_CON_IDEL);
        tmos_stop_task(taskID, SBP_RF_PAIR_TX_EVT);
         // 上报蓝牙断开
        access_tran_report(REPORT_CMD_STATE, STATE_CON_TERMINATE);
#if CONFIG_RF_DEBUG_GPIO
        PRINT("disconnect\n");
#endif
        // 如果模式没变，则重新打开(20250520 改为直接睡眠)
        PRINT("dis cnt\n");
        if(work_mode==MODE_2_4G)
        {
//            PRINT("pair\n");
//            RF_start_pair(TRUE, TRUE);
            tmos_set_event(keyscan_taskID, CONNECTING_10S_LED_EVENT);
//            access_enter_deep_sleep();
        }
        return events ^ SBP_RF_DISCONNECT_EVT;
    }

    if(events & SBP_RF_ENTER_SLEEP_EVT)
    {
        tmos_set_event(keyscan_taskID, CONNECTING_10S_LED_EVENT);
//        access_enter_deep_sleep();
        return events ^ SBP_RF_ENTER_SLEEP_EVT;
    }


    return 0;
}

void RF_enter_idel_sleep( void )
{
    access_enter_idel_sleep();
}

void RF_enter_deep_sleep( void )
{
    access_enter_deep_sleep();
}

/*********************************************************************
 * @fn      RF_access_addr_config
 *
 * @brief   配置接入地址
 *
 * @return  none
 */
__HIGH_CODE
void RF_access_addr_config(uint32_t addr)
{
    rfConfig_t rf_Config;
    tmos_memset(&rf_Config, 0, sizeof(rfConfig_t));
    rf_Config.accessAddress = addr; // 禁止使用0x55555555以及0xAAAAAAAA ( 建议不超过24次位反转，且不超过连续的6个0或1 )
    rf_Config.CRCInit = 0x555555;
    rf_Config.LLEMode = LLE_MODE_BASIC |LLE_MODE_PHY_2M; // 使能 LLE_MODE_EX_CHANNEL 表示 选择 rfConfig.Frequency 作为通信频点
    rf_Config.rfStatusCB = RF_2G4StatusCallBack;
    rf_Config.RxMaxlen = 70;
    RF_Shut();
    RF_Config(&rf_Config);
}

/*********************************************************************
 * @fn      RF_Init
 *
 * @brief   RF 初始化
 *
 * @return  none
 */
void RF_Init(void)
{
    taskID = TMOS_ProcessEventRegister(RF_ProcessEvent);

    PFIC_SetPriority(TMR1_IRQn, 0xf0);
    TMR1_ITCfg(ENABLE, TMR0_3_IT_CYC_END);
    PFIC_EnableIRQ(TMR1_IRQn);

    RF_state.ch_idx=0;
    RF_state.last_voild_count=0;
    RF_state.last_ch_idx=0;

    RF_state.con_intval = nvs_flash_info.con_intval;
    RF_state.con_timeout = nvs_flash_info.con_timeout;

    uint8_t MacAddr[6];
    GetMACAddress(MacAddr);
    tmos_memcpy(pair_adv, MacAddr, 6);

    RF_set_con_status(RF_CON_IDEL);
    sys_safe_access_enable();
    *(PUINT32V)(0x40001048) |= 0X1C0;
    sys_safe_access_disable();
//    *(PUINT32V)(0x4000D048) |= (15|(3<<8)|(1<<16)|(7<<24)|(7<<28));

}

/*********************************************************************
 * @fn      TMR1_IRQHandler
 *
 * @brief   TMR1_IRQHandler 发送时间等于 200us+8us+发送长度*4us
 *
 * @return  none
 */
__INTERRUPT
__HIGH_CODE
void TMR1_IRQHandler(void)
{
    int ret;
    if (TMR1_GetITFlag(TMR0_3_IT_CYC_END)) {
        TMR1_ClearITFlag(TMR0_3_IT_CYC_END);
        R8_TMR1_CTRL_MOD = RB_TMR_ALL_CLEAR;
        R8_TMR1_CTRL_MOD &= ~RB_TMR_COUNT_EN;
    }
    if(RF_check_con_status(RF_CON_CONNECTED))
    {
#if CONFIG_RF_DEBUG_GPIO
        GPIOA_SetBits(GPIO_Pin_0);
#endif
//        RF_Shut();
//        RF_TX_DATA();
//        wait_tx_flag = 0;
        tmos_set_event(taskID, SBP_RF_RF_TX_EVT);
    }
}
/******************************** endfile @ main ******************************/
