/********************************** (C) COPYRIGHT *******************************
 * File Name          : rf.c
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
#include "hal.h"
#include <rf.h>
#include <app.h>
#include "ota.h"
#include "nvs_flash.h"
#include "access.h"
#include "keyboard.h"
#include "keyscan.h"
#include "IC5283.h"
#include "ch58x_drv_ledc.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
#define  ALIGNED4(x)       ((x+3)/4*4)

#define  RF_RXBUFNB        16
#define  RF_TXBUFNB        32

#define  RF_RX_BUF_SZE     64
#define  RF_TX_BUF_SZE     64

RF_DMADESCTypeDef DMARxDscrTab[RF_RXBUFNB];
RF_DMADESCTypeDef DMATxDscrTab[RF_TXBUFNB];

#if MODE_4K
#define RF_send_data rf_send_data
#endif
#define RF_REPORT_DISCONNECT_DELAY      (160*10)//延迟上报断开，防止睡眠唤醒的短暂断连影响状态上报

__attribute__((__aligned__(4)))  uint8_t RFRxBuf[RF_RXBUFNB][ALIGNED4( RF_RX_BUF_SZE+PKT_HEAD_LEN+4 )];
__attribute__((__aligned__(4)))  uint8_t RFTxBuf[RF_TXBUFNB][ALIGNED4( RF_TX_BUF_SZE+PKT_HEAD_LEN+8 )];

RF_con_status_t RF_state;
uint8_t deep_sleep_noled;
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
rfRoleParam_t gParm;
rfRoleConfig_t conf;
rfipTx_t ipTx;

uint32_t gErrContinue = 0;
uint32_t gErrCount = 0;
uint32_t gTxCount = 0;
uint32_t gTTXCount = 0;
uint32_t gRxCount = 0;
uint8_t gTestCount = 0;
uint8_t gTestData = 0;

uint32_t RFMode;
#define  RF_MODE_RX  0
#define  RF_MODE_TX  1

RF_DMADESCTypeDef *pDMARxGet;
RF_DMADESCTypeDef *pDMATxGet;

int8_t rssi = 0;
int32_t rssi_sum = 0;
int32_t rssi_cnt = 0;
tmosTaskID rfTaskID;
uint8_t gDeviceId = 0xFF;
uint32_t samping_rate_recover=0;
uint8_t enter_idel_flag=0;

uint8_t self_mac[6] = {0};

volatile uint8_t gRetry = TRUE;
// static volatile uint8_t idel_sleep_flag=0; // 一档睡眠
// static volatile uint8_t deep_sleep_flag=0; // 二档睡眠

uint32_t sys_power_cfg=0;
uint8_t poll_time=10;

extern uint8_t power_save_mode;

RV_STATIC_INLINE uint32_t RTC_A_ADD_B(uint32_t a, uint32_t b)
{
    uint64_t temp;
    temp = (uint64_t)a + b;
    if(temp>RTC_MAX_COUNT)   temp-=RTC_MAX_COUNT;
    return(temp);
}

/*********************************************************************
 * @fn      RF_check_con_status
 *
 * @brief   检查当前连接状态
 *
 * @return  none
 */
__HIGH_CODE
uint8_t RF_check_con_status(RF_con_status_t status)
{
    if(RF_state==status)
        return (TRUE) ;
    else
        return (FALSE) ;
}

/*********************************************************************
 * @fn      RF_set_con_status
 *
 * @brief   设置当前连接状态
 *
 * @return  none
 */
__HIGH_CODE
void RF_set_con_status(RF_con_status_t status)
{
    RF_state=status;
}

/*******************************************************************************
 * @fn      rf_get_txbuf_num
 *
 * @brief   RF 获取当前发送缓冲中的包个数
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
uint8_t rf_get_txbuf_num( void )
{
    int num;
    uint8_t count=0;
    for( num = 0; num < RF_TXBUFNB; num++ )
    {
        if(DMATxDscrTab[num].Status & STA_DMA_ENABLE)
        {
            count++;
        }
    }
    return count;
}

/*******************************************************************************
 * @fn      rfDMADescInit
 *
 * @brief   RF 收发DMA初始化
 *
 * @param   None.
 *
 * @return  None.
 */
void rfDMADescInit( void )
{
    int num;

    for( num = 0; num < RF_RXBUFNB; num++ )
    {
        DMARxDscrTab[num].Status = STA_DMA_ENABLE;
        DMARxDscrTab[num].BufferSize = RF_RX_BUF_SZE + PKT_HEAD_LEN;
        DMARxDscrTab[num].BufferAddr = (uint32_t) RFRxBuf[num];
        DMARxDscrTab[num].NextDescAddr = (uint32_t) &DMARxDscrTab[num + 1];
    }
    DMARxDscrTab[RF_RXBUFNB - 1].NextDescAddr = (uint32_t) &DMARxDscrTab[0];
    pDMARxGet = DMARxDscrTab;

    for( num = 0; num < RF_TXBUFNB; num++ )
    {
        DMATxDscrTab[num].Status = 0;
        DMATxDscrTab[num].BufferSize = RF_TX_BUF_SZE + PKT_HEAD_LEN;
        DMATxDscrTab[num].BufferAddr = (uint32_t) RFTxBuf[num];
        DMATxDscrTab[num].NextDescAddr = (uint32_t) &DMATxDscrTab[num + 1];
    }
    DMATxDscrTab[RF_TXBUFNB - 1].NextDescAddr = (uint32_t) &DMATxDscrTab[0];
    pDMATxGet = DMATxDscrTab;
}

/*******************************************************************************
 * @fn      rf_get_data
 *
 * @brief   获取一包RF接收DMA中的数据
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
uint8_t *rf_get_data( uint8_t *pLen)
{
    if(!(pDMARxGet->Status & STA_DMA_ENABLE))
    {
        *pLen = (pDMARxGet->Status & STA_LEN_MASK) - PKT_HEAD_LEN;
        return (uint8_t *)(pDMARxGet->BufferAddr + PKT_HEAD_LEN);
    }
    else {
        return 0;
    }
}

/*******************************************************************************
 * @fn      rf_delete_data
 *
 * @brief   删除一包RF接收DMA中的数据
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
void rf_delete_data()
{
    pDMARxGet->Status = STA_DMA_ENABLE;
    pDMARxGet = (RF_DMADESCTypeDef *) pDMARxGet->NextDescAddr;
}

/*******************************************************************************
 * @fn      rf_send_data
 *
 * @brief   向RF发送DMA中添加一包数据
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
uint8_t rf_send_data( uint8_t *pData, uint8_t len)
{
    uint32_t irqv;
    if( !(pDMATxGet->Status & STA_DMA_ENABLE) )
    {
        rfPackage_t *p = (rfPackage_t *) pDMATxGet->BufferAddr;
        uint8_t *pPdu;
//        SYS_DisableAllIrq( &irqv );
        p->type = gDeviceId;
        p->length = PKT_ACK_LEN + len;
        pPdu = (uint8_t *) (pDMATxGet->BufferAddr + PKT_HEAD_LEN);
        tmos_memcpy(pPdu, pData, len);
        pDMATxGet->BufferSize = len + PKT_HEAD_LEN;
        pDMATxGet->Status = STA_DMA_ENABLE;
        pDMATxGet = (RF_DMADESCTypeDef *) pDMATxGet->NextDescAddr;
//        SYS_RecoverIrq( irqv );
        RFRole_StartLpTx( );//仅在lp模式下有效，其他模式调用不生效
//        PRINT( "%x\n",pData[0]);
        if(samping_rate_recover)
        {
//            PRINT( "%x\n",pData[0]);
            if(RF_check_con_status(RF_CON_CONNECTED))
            {
                if((samping_rate_recover != samping_rate))
                {
                    app_switch_samping_rate(samping_rate_recover, RF_check_con_status(RF_CON_CONNECTED));
                }
                samping_rate_recover = 0;
            }
        }

        return 0;
    }
    return 0xFF;
}


/*******************************************************************************
 * @fn      RF_ProcessCallBack
 *
 * @brief   RF 状态回调，注意此函数为中断中调用
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
void RF_ProcessCallBack( rfRole_States_t sta,uint8_t id  )
{
    // 收到数据回调
    if( sta & RF_STATE_RX )
    {
//        PRINT( "R\n" );
        tmos_set_event( rfTaskID, RF_RECV_PROCESS_EVENT );
    }
    // 接收DMA满
    if( sta & RF_STATE_RBU )
    {
//        PRINT( "!rbu\n" );
    }
    if( sta & RF_STATE_TX_FINISH )
    {
        gErrContinue = 0;
    }
    if( sta & RF_STATE_TX_IDLE )
    {
    }
    if( sta & RF_STATE_RX_RETRY )
    {
//        heartbeat_complete = 1;
//        PRINT("RETRY\n");
//        gRetry = TRUE;
//        tmos_set_event( rfTaskID, RF_SLEEP_EVENT );
    }
}

/*******************************************************************************
 * @fn      rfRoleBoundProcess
 *
 * @brief   连接绑定状态回调
 *
 * @param   None.
 *
 * @return  None.
 */
__HIGH_CODE
void rfRoleBoundProcess( staBound_t *pSta )
{
//    PRINT("bound cb:\n");
   // PRINT("status=%x\n",pSta->status);
//    PRINT("role=%x\n",pSta->role);
//    PRINT("id=%x\n",pSta->devId);
//    PRINT("type=%x\n",pSta->devType);
//    PRINT("hop=%x\n",pSta->hop);
    // PRINT("info:");
    // for( int i=0;i<6;i++ ){
    //     PRINT("%02x ",pSta->PeerInfo[i]);
    // }
    // PRINT("\n");
    if( !pSta->status )
    {
        RF_set_con_status(RF_CON_CONNECTED);
        gDeviceId = pSta->devId;
        // 判断当前RF角色
        if( !(pSta->role&1) )
        {
            // 当前为接收端（dongle）
//            tmos_start_reload_task( rfTaskID , RF_TEST_RX_EVENT , MS1_TO_SYSTEM_TIME(1000) );
        }
        else
        {
            // 当前为发送端（鼠标）
            if(!tmos_memcmp(nvs_flash_info.peer_mac, pSta->PeerInfo, 6))
            {
                tmos_memcpy(nvs_flash_info.peer_mac, pSta->PeerInfo, 6);
                nvs_flash_store();
            }
            if( nvs_flash_info.rf_device_id != last_device_id)
            {
                last_device_id = nvs_flash_info.rf_device_id;
                // nvs_flash_store();
            }
//            tmos_start_task( rfTaskID, RF_POWER_CHECK_EVENT, 1600 );
        }
        if(!tmos_get_task_timer(rfTaskID, RF_REPORT_DISCONNECT_EVENT))
        {
            PRINT("CONNECTED\n");
            peripheral_connected_cb();
        }
        tmos_stop_task(rfTaskID, RF_REPORT_DISCONNECT_EVENT);
        if(power_save_mode)
        {
            app_switch_samping_rate(125, RF_check_con_status(RF_CON_CONNECTED));
        }
        else {
            app_switch_samping_rate(KEY_SCAN_FREQ, RF_check_con_status(RF_CON_CONNECTED));
        }
    }
    else
    {
        if( !(pSta->role&1) )
        {
            // 当前为接收端（dongle）
        }
        else
        {
            // 当前为发送端（鼠标）
        }
        // RF自动回连超时失败
        if( pSta->status == FAILURE )
        {
//            RF_set_con_status(RF_CON_IDEL);
//            rfDMADescInit();
//            RFRole_FastInit( &conf );
            if(RF_check_con_status(RF_CON_CONNECTED))
            {
                tmos_start_task(rfTaskID, RF_REPORT_DISCONNECT_EVENT, RF_REPORT_DISCONNECT_DELAY);
            }
            RF_set_con_status(RF_CON_PAIRING);
            tmos_set_event( rfTaskID, RF_START_BOUND_EVENT );
        }

        // RF当前连接断开，自动启用回连
        else if( pSta->status == bleTimeout )
        {
            PRINT( "t o.\n" );
            tmos_start_task(rfTaskID, RF_REPORT_DISCONNECT_EVENT, RF_REPORT_DISCONNECT_DELAY);
        }
    }
}

/*******************************************************************************
 * @fn          RF_LowPower
 *
 * @brief       启动睡眠
 *
 * @param       time  -  睡眠的时间
 *
 * @return      none.
 */
void RF_LowPower(uint32_t time)
{
#if(defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
    uint32_t  time_curr,time_set;
    unsigned long irq_status;

    sys_safe_access_enable();
    R8_RTC_MODE_CTRL &= ~RB_RTC_TRIG_EN;  // 触发模式
    sys_safe_access_disable();              //
    SYS_DisableAllIrq(&irq_status);

    time_curr = RTC_GetCycle32k();
    if( time >= RTC_MAX_COUNT - time_curr )
    {
        time_set = time - (RTC_MAX_COUNT - time_curr);
    }
    else
    {
        time_set = time + time_curr;
    }
    RTC_SetTignTime(time_set);
    SYS_RecoverIrq(irq_status);
    sys_safe_access_enable();
    R8_RTC_MODE_CTRL |= RB_RTC_TRIG_EN;  // 触发模式
    sys_safe_access_disable();              //

    // LOW POWER-SLEEP模式
    // LowPower_Sleep(RB_PWR_RAM32K | RB_PWR_RAM96K | RB_PWR_EXTEND |RB_XT_PRE_EN );
        LowPower_Sleep(RB_PWR_RAM96K );
    HSECFG_Current(HSE_RCur_100); // 降为额定电流(低功耗函数中提升了HSE偏置电流)
#endif
}

/*******************************************************************************
 * @fn      RF_ProcessEvent
 *
 * @brief   RF层系统任务处理
 *
 * @param   None.
 *
 * @return  None.
 */
tmosEvents RF_ProcessEvent( tmosTaskID task_id, tmosEvents events )
{
    if( events & SYS_EVENT_MSG )
    {
        uint8_t * msgPtr;

        msgPtr = tmos_msg_receive( task_id );
        if( msgPtr )
        {
            /* De-allocate */
            tmos_msg_deallocate( msgPtr );
        }
        return events ^ SYS_EVENT_MSG;
    }

    if( events & RF_START_BOUND_EVENT )
    {
        rfBoundDevice_t bound;

//        gRetry = 0;
        tmos_memset( &bound, 0, sizeof(rfBoundDevice_t) );
//        PRINT("start tx mode %x\n",self_mac[0]);
        bound.devType = DEVICE_MOUSE_TYPE;
        bound.deviceId = DEVICE_MOUSE; // RF_ROLE_ID_INVALD表示由dongle端决定ID号，也可指定ID号
//        bound.calVal = 21;
        self_mac[2] = nvs_flash_info.rf_device_id;
        tmos_memcpy(bound.OwnInfo, self_mac, 6);
        PRINT("self_mac ");
        for(uint8_t i = 0; i < 6; i++)
        {
            PRINT("%x ",bound.OwnInfo[i]);
        }
        PRINT("\n");
        tmos_memcpy(bound.PeerInfo, nvs_flash_info.peer_mac, 6);
        bound.rfBoundCB = rfRoleBoundProcess;
        bound.timeout = 150;

        PRINT("StartLpDevice \n");
        RFBound_StartLpDevice(&bound);

        RF_set_con_status(RF_CON_PAIRING);
        return events ^ RF_START_BOUND_EVENT;
    }


    if( events & RF_SLEEP_EVENT )
    {
        if(deep_sleep_flag)
        {
            PRINT("deep s\n");
            RFRole_Shut();
            peripheral_enter_sleep();
#define  KEY_CABLE      (1<<2)//B
#define  KEY_CABLE_ST      GPIOB_ReadPortPin(KEY_CABLE)

            if((!batt_val_percent)&&(KEY_CABLE_ST))
            {
                TMR0_Disable();
                R16_PA_INT_EN = 0;
                R16_PB_INT_EN = 0;
                R16_PB_INT_EN |= KEY_CABLE;
            }
            PWR_PeriphWakeUpCfg( DISABLE, RB_SLP_RTC_WAKE,  Long_Delay );
            // 如果使用sleep睡眠，需要注意时钟会被重新初始化，所有现存任务都将清除，需要重新start
            //LowPower_Sleep( RB_PWR_RAM96K | RB_PWR_EXTEND );
             LowPower_Sleep( RB_PWR_RAM96K  );
            ch58x_led_controller_init(CH58X_LED_OUT_MODE_SINGLE, 24);
            LED_DISABLE();
            PFIC_EnableIRQ(LED_IRQn);

//            LowPower_Shutdown(0);
            __SysTick_Config(0xFFFFFFFF);
            HAL_TimeInit();
            RFIP_WakeUpRegInit();
            rfDMADescInit();
            RFRole_FastInit( &conf );
            PWR_PeriphWakeUpCfg( ENABLE, RB_SLP_RTC_WAKE, Long_Delay );

            if(tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
            {
                if(!tmos_isbufset(last_peer_mac, 0, 6))
                {
                    nvs_flash_info.rf_device_id = last_device_id;
                    tmos_memcpy(nvs_flash_info.peer_mac, last_peer_mac, 6);
                    RF_set_con_status(RF_CON_IDEL);
                    peripheral_connecting_cb();
                }
                else {
                    RF_set_con_status(RF_CON_IDEL);
                    peripheral_connecting_cb();
                }
            }
            else {
                RF_set_con_status(RF_CON_IDEL);
                peripheral_connecting_cb();
            }
            if(samping_rate <= 500)
            {
                samping_rate_recover = 0;
                app_switch_samping_rate(samping_rate,TRUE);
            }
            tmos_set_event( rfTaskID, RF_START_BOUND_EVENT );
            deep_sleep_flag = 0;
        }
        else if(idel_sleep_flag)
        {
            PRINT("idel s\n");
            PWR_PeriphWakeUpCfg( ENABLE, RB_SLP_RTC_WAKE, Long_Delay );
            if(RF_check_con_status(RF_CON_CONNECTED))
            {

                    // 8K 以下上报率切换到125Hz维持低功耗连接，唤醒后切回对应上报率
                    if(!samping_rate_recover)
                    {
                        samping_rate_recover = samping_rate;
                    }
                    peripheral_enter_sleep();
                    if(samping_rate != 125)
                    {
                        app_switch_samping_rate(125, RF_check_con_status(RF_CON_CONNECTED));
                    }

            }
            else
            {
                //未连接直接进入深度睡眠
                RF_enter_deep_sleep();
            }
        }

        return events ^ RF_SLEEP_EVENT;
    }

    if( events & RF_RECV_PROCESS_EVENT )
    {
        uint8_t len;
        uint8_t *pData;
        pData = rf_get_data(&len);
        if(pData)
        {
            access_receive_cb( pData, len );
            rf_delete_data();
            tmos_set_event( rfTaskID, RF_RECV_PROCESS_EVENT );
            return events;
        }
        poll_time = 10;
        tmos_start_task( rfTaskID, RF_POLL_DATA_EVENT, 4 );
        return events ^ RF_RECV_PROCESS_EVENT;
    }
    if( events & RF_REPORT_DISCONNECT_EVENT )
    {
//        PRINT( "REPORT disconnect.\n" );
        RF_set_con_status(RF_CON_IDEL);
        peripheral_disconnected_cb();
        RF_ReStart();
        return events ^ RF_REPORT_DISCONNECT_EVENT;
    }

    if( events & RF_POLL_DATA_EVENT )
    {
        if(poll_time)
        {
            poll_time--;
            RFRole_StartLpTx( );//仅在lp模式下有效，其他模式调用不生效
            tmos_start_task( rfTaskID, RF_POLL_DATA_EVENT, 4 );
        }
        return events ^ RF_POLL_DATA_EVENT;
    }

    if( events & RF_TEST_TX_EVENT )
    {
        PRINT(" %d %d\n", gTxCount,rssi_sum/(int32_t)gTxCount );
        gErrCount = 0;
        gTxCount = 0;
        rssi_sum = 0;
        return events ^ RF_TEST_TX_EVENT;
    }

    // 跟据RSSI动态调整发射功率
    if( events & RF_POWER_CHECK_EVENT )
    {
//        if(RF_check_con_status(RF_CON_CONNECTED))
//        {
//            if(rssi_sum)
//            {
//                rssi = rssi_sum/rssi_cnt;
//                PRINT( "rssi %d\n",  rssi_sum/rssi_cnt );
//                if(rssi>-50)
//                {
//                    RFIP_SetTxPower(LL_TX_POWEER_MINUS_5_DBM);
//                    sys_safe_access_enable();
//                    *(PUINT32V)(0x40001048) = sys_power_cfg;//提高电压
//                    sys_safe_access_disable();
//                }
//                else if(rssi>-60)
//                {
//                    RFIP_SetTxPower(LL_TX_POWEER_2_DBM);
//                    sys_safe_access_enable();
//                    *(PUINT32V)(0x40001048) = sys_power_cfg;//提高电压
//                    sys_safe_access_disable();
//                }
//                else
//                {
//                    RFIP_SetTxPower(LL_TX_POWEER_4_DBM);
//                    sys_safe_access_enable();
//                    *(PUINT32V)(0x40001048) |= 0X1C0;//提高电压
//                    sys_safe_access_disable();
//                }
//            }
//            tmos_start_task( rfTaskID, RF_POWER_CHECK_EVENT, 1600 );
//        }
        rssi_cnt = 0;
        rssi_sum = 0;
        return events ^ RF_POWER_CHECK_EVENT;
    }

    return 0;
}

/*******************************************************************************
 * @fn      RF_ReStart
 *
 * @brief   RF重新初始化
 *
 * @param   None.
 *
 * @return  None.
 */
void RF_ReStart( void )
{
    RFRole_Shut();
    rfDMADescInit();
    RFRole_FastInit( &conf );
    peripheral_disconnected_cb();
    tmos_set_event( rfTaskID, RF_START_BOUND_EVENT );
    if(tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
    {
        RF_set_con_status(RF_CON_PAIRING);
        peripheral_pairing_cb();
    }
    else {
        RF_set_con_status(RF_CON_IDEL);
        peripheral_connecting_cb();
    }
}

/*******************************************************************************
 * @fn      RF_stop
 *
 * @brief   RF_stop
 *
 * @param   None.
 *
 * @return  None.
 */
void RF_stop( void )
{
    RFRole_Shut();
    RFRole_FastInit( &conf );
    rfDMADescInit();
    if(RF_check_con_status(RF_CON_CONNECTED))
    {
        tmos_stop_task(rfTaskID, RF_REPORT_DISCONNECT_EVENT);
        peripheral_disconnected_cb();
    }
    RF_set_con_status(RF_CON_IDEL);
}

void RF_enter_idel_sleep( void )
{
    uint8_t RF_temp[64];
    RF_temp[0] = 0x91;
    RF_temp[1] = 0x55;
    RF_temp[2] = 0xFC;
    RF_temp[3] = 0x04;
	RF_send_data(RF_temp,33);
    idel_sleep_flag = 1;
    tmos_set_event( rfTaskID, RF_SLEEP_EVENT );
}

void RF_enter_deep_sleep( void )
{
    deep_sleep_flag = 1;
    deep_sleep_noled = 1;
    tmos_set_event( rfTaskID, RF_SLEEP_EVENT );
}

void RF_weakup( void )
{
    tmos_stop_task( rfTaskID, RF_SLEEP_EVENT );
    PRINT( "RF_weakup\n" );
    if(deep_sleep_flag)
    {
        __SysTick_Config(0xFFFFFFFF);
        RFRole_Shut();
        rfDMADescInit();
        RFRole_FastInit( &conf );
        tmos_set_event( rfTaskID, RF_START_BOUND_EVENT );
    }
    else if(idel_sleep_flag){
        if(samping_rate_recover && (samping_rate_recover != samping_rate))
        {
            app_switch_samping_rate(samping_rate_recover, RF_check_con_status(RF_CON_CONNECTED));
        }
        samping_rate_recover = 0;
    }
    deep_sleep_flag = 0;
    idel_sleep_flag = 0;
}

/*******************************************************************************
 * @fn      RF_Init
 *
 * @brief   RF应用层初始化
 *
 * @param   None.
 *
 * @return  None.
 */
void RF_Init( void )
{
    rfTaskID = TMOS_ProcessEventRegister( RF_ProcessEvent );

    PRINT( "rf mode----------- Tx -----------\n" );
    GetMACAddress(self_mac);
    gErrContinue = 0;
    gErrCount = 0;
    gTxCount = 0;
    gRxCount = 0;
    gTestCount = 0;
    gTestData = 0;
    rfDMADescInit();
    {
        conf.TxPower = LL_TX_POWEER_4_DBM;
        conf.pTx = DMATxDscrTab;
        conf.pRx = DMARxDscrTab;
        conf.rfProcessCB = RF_ProcessCallBack;
        conf.processMask = RF_STATE_RX | RF_STATE_RBU |RF_STATE_TX_FINISH|RF_STATE_RX_RETRY| RF_STATE_TX_IDLE|RF_STATE_MAP_UPDATE ;
        RFRole_FastInit( &conf );

        // 初始RF参数，两端需配置相同才能连接
        gParm.accessAddress = 0x74215367;
        gParm.crcInit = 0x555555;
        gParm.frequency = 35;
        gParm.properties = PHY_MODE;
        gParm.rxMaxLen = RF_RX_BUF_SZE+PKT_ACK_LEN;
        RFRole_SetParam( &gParm);
    }
    sys_power_cfg = *(PUINT32V)(0x40001048);
    sys_safe_access_enable();
    *(PUINT32V)(0x40001048) |= 0X1C0;//提高电压
    sys_safe_access_disable();
    RF_set_con_status(RF_CON_IDEL);
//    DelayMs(100);
//    tmos_start_reload_task( rfTaskID, RF_TEST_TX_EVENT, 1600 );
    if(work_mode == MODE_2_4G)
    {
        RFRole_SwitchMode(2);
        if(tmos_isbufset(nvs_flash_info.peer_mac, 0, 6))
        {
            PRINT( "PAIR \n" );
            RF_set_con_status(RF_CON_PAIRING);
            tmos_set_event( rfTaskID, RF_START_BOUND_EVENT );
            peripheral_pairing_cb();
        }
        else {
            PRINT( "RE_CONNECTING \n" );
            RF_set_con_status(RF_CON_PAIRING);
            tmos_set_event( rfTaskID, RF_START_BOUND_EVENT );
            peripheral_connecting_cb();
        }
    }
    else
    {
        RFRole_SwitchMode(0);
    }
}


/******************************** endfile @rf ******************************/
