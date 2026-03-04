/********************************** (C) COPYRIGHT *******************************
 * File Name          : OTA.C
 * Author             : WCH
 * Version            : V1.0
 * Date               : 2018/12/10
 * Description        :
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*********************************************************************
 * INCLUDES
 */

#include "CH58x_common.h"
#include "ota.h"
#include <ch585_usbhs_device.h>
#include <usb.h>
#include "access.h"

/*********************************************************************
 * MACROS
 */
#define DEBUG_OTA   1
/*********************************************************************
 * CONSTANTS
 */

/*********************************************************************
 * TYPEDEFS
 */

/*********************************************************************
 * GLOBAL VARIABLES
 */
const uint8_t hand_shake_string[] = "WCH@HFD";
const uint32_t hex_num = 1;
/* 用于APP判断文件有效性 */
__attribute__((aligned(4))) uint32_t Image_Flag_585 __attribute__((section(".ImageFlag"))) = IAP_SAFE_FLAG_585;
__attribute__((aligned(4))) uint32_t save_Flag __attribute__((section(".ImageFlag"))) = IAP_SAFE_FLAG;

/*********************************************************************
 * EXTERNAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */
uint8_t ota_taskID;

// OTA IAP VARIABLES
/* OTA通讯的帧 */
OTA_IAP_CMD_t iap_rec_data;

/* OTA解析结果 */
uint32_t OpParaDataLen = 0;
uint32_t OpAdd = 0;

/* flash的数据临时存储 */
__attribute__((aligned(8))) uint8_t block_buf[16];

/* Image跳转函数地址定义 */
typedef int (*pImageTaskFn)(void);
pImageTaskFn user_image_tasks;

/* Flash 擦除过程 */
uint32_t EraseAdd = 0;      //擦除地址
uint32_t EraseBlockNum = 0; //需要擦除的块数
uint32_t EraseBlockCnt = 0; //擦除的块计数

/* FLASH 校验过程 */
uint8_t VerifyStatus = 0;

#define MAX_FLASH_BUFF_LEN      256
__attribute__((aligned(4))) uint8_t flash_buf[MAX_FLASH_BUFF_LEN];
uint8_t flash_buf_uesd_len = 0;
uint8_t flash_verify_flag = 0;
extern uint16_t OTA_event;
uint32_t iap_ok=0;
/*********************************************************************
 * LOCAL FUNCTIONS
 */
uint16_t OTA_ProcessEvent(uint16_t events);
void        OTA_IAPReadDataComplete(unsigned char index);
void        OTA_IAPWriteData(unsigned char paramID, unsigned char *p_data, unsigned char w_len);
void        Rec_OTA_IAP_DataDeal(void);
void        OTA_IAP_SendCMDDealSta(uint8_t deal_status);
void DisableAllIRQ(void);
void SwitchImageFlag(uint8_t new_flag);
void OTA_IAP_PROM(void);
void OTA_IAP_VERIFY(void);
/*********************************************************************
 * PROFILE CALLBACKS
 */


#if(MODE_BLE)
// Simple GATT Profile Callbacks
static OTAProfileCBs_t OTA_IAPProfileCBs = {
    OTA_IAPReadDataComplete, // Charactersitic value change callback
    OTA_IAPWriteData
};
#endif
/*********************************************************************
 * PUBLIC FUNCTIONS
 */


/*********************************************************************
 * @fn      OTA_ProcessEvent
 *
 * @brief   OTA_ProcessEvent
 *
 * @param   task_id  - The TMOS assigned task ID.
 * @param   events - events to process.  This is a bit map and can
 *                   contain more than one event.
 *
 * @return  events not processed
 */
uint16_t OTA_ProcessEvent(uint16_t events)
{
    //OTA_FLASH_ERASE_EVT
    if(events & OTA_FLASH_ERASE_EVT)
    {
        uint8_t status;

        /* 擦除结束 */
        if(EraseBlockCnt >= EraseBlockNum)
        {
#if(DEBUG_OTA)
            PRINT("ERASE Complete\r\n");
#endif
            OTA_IAP_SendCMDDealSta(status);
            return (events ^ OTA_FLASH_ERASE_EVT);
        }
//        PRINT("ERASE:%05x num:%d\r\n", (int)(EraseAdd + EraseBlockCnt * FLASH_BLOCK_SIZE), (int)EraseBlockCnt);
        status = FLASH_ROM_ERASE(EraseAdd + EraseBlockCnt * FLASH_BLOCK_SIZE, FLASH_BLOCK_SIZE);

        /* 擦除失败 */
        if(status != SUCCESS)
        {
            OTA_IAP_SendCMDDealSta(status);
            return (events ^ OTA_FLASH_ERASE_EVT);
        }

        EraseBlockCnt++;
        return (events);
    }

    if(events & OTA_IAP_END_EVT)
    {
        /* 当前的是ImageA */
        /* 关闭当前所有使用中断，或者方便一点直接全部关闭 */
        DisableAllIRQ();

        /* 修改DataFlash，切换至ImageA */
        SwitchImageFlag(IMAGE_A_FLAG);

        SYS_ResetExecute();
        return (events ^ OTA_IAP_END_EVT);
    }

    if(events & OTA_FLASH_PROM_EVT)
    {
        OTA_IAP_PROM();
        return (events ^ OTA_FLASH_PROM_EVT);
    }

    if(events & OTA_FLASH_VRIF_EVT)
    {
        OTA_IAP_VERIFY();
        return (events ^ OTA_FLASH_VRIF_EVT);
    }

    if(events & OTA_RESTART_EVT)
    {
        SYS_ResetExecute();
        return (events ^ OTA_RESTART_EVT);
    }

    // Discard unknown events
    return 0;
}

/*********************************************************************
 * @fn      OTA_get_checksum
 *
 * @brief   OTA_get_checksum
 *
 * @return  none
 */
uint8_t OTA_get_checksum( uint8_t *pData, uint8_t len )
{
    int i;
    uint8_t checksum = 0;
    for( i = 0; i < len; i++ )
    {
        checksum += pData[i];
    }
    return checksum;
}

/*********************************************************************
 * @fn      OTA_IAP_SendData
 *
 * @brief   OTA IAP发送数据，使用时限制20字节以内
 *
 * @param   p_send_data - 发送数据的指针
 * @param   send_len    - 发送数据的长度
 *
 * @return  none
 */
void OTA_IAP_SendData(uint8_t *p_send_data, uint8_t send_len)
{
#if(MODE_BLE)
    OTAProfile_SendData(OTAPROFILE_CHAR, p_send_data, send_len);
#endif
}

/*******************************************************************************
 * @fn      USB_IAP_report
 *
 * @brief   ota需要发送数据调用此函数发往USB
 *
 * @param   None.
 *
 * @return  None.
 */
void USB_IAP_report( uint8_t *pData, uint8_t len)
{
    uint8_t send_buf[DEF_USB_EP4_HS_SIZE];
    uint8_t state=SUCCESS;
    memcpy(send_buf, pData, len);
    if(usb_enum_success_flag)
    {
#if (USB_HS_MODE)
        USBHS_Endp_DataUp( DEF_UEP4, send_buf, DEF_USB_EP4_HS_SIZE, DEF_UEP_CPY_LOAD );
#else
        USB_FS_IAP_report(send_buf, DEF_USB_EP4_HS_SIZE);
#endif
    }
}

/*********************************************************************
 * @fn      OTA_IAP_SendCMDDealSta
 *
 * @brief   OTA IAP执行的状态返回
 *
 * @param   deal_status - 返回的状态
 *
 * @return  none
 */
__HIGH_CODE
void OTA_IAP_SendCMDDealSta(uint8_t deal_status)
{
    uint8_t send_buf[4];

    send_buf[0] = CMD_STATE_ACK;
    send_buf[1] = 0x01;
    send_buf[2] = deal_status;
    send_buf[3] = OTA_get_checksum(send_buf,3);

    USB_IAP_report(send_buf, 4);
}

/*********************************************************************
 * @fn      OTA_IAP_CMDErrDeal
 *
 * @brief   OTA IAP异常命令码处理
 *
 * @return  none
 */
void OTA_IAP_CMDErrDeal(void)
{
    OTA_IAP_SendCMDDealSta(0xfe);
}

/*********************************************************************
 * @fn      SwitchImageFlag
 *
 * @brief   切换dataflash里的ImageFlag
 *
 * @param   new_flag    - 切换的ImageFlag
 *
 * @return  none
 */
void SwitchImageFlag(uint8_t new_flag)
{
    uint16_t i;
    uint32_t ver_flag;

    /* 读取第一块 */
    EEPROM_READ(OTA_DATAFLASH_ADD, (uint32_t *)&block_buf[0], 4);

    /* 擦除第一块 */
    EEPROM_ERASE(OTA_DATAFLASH_ADD, EEPROM_PAGE_SIZE);

    /* 更新Image信息 */
    block_buf[0] = new_flag;

    /* 编程DataFlash */
    EEPROM_WRITE(OTA_DATAFLASH_ADD, (uint32_t *)&block_buf[0], 4);
}

/*********************************************************************
 * @fn      DisableAllIRQ
 *
 * @brief   关闭所有的中断
 *
 * @return  none
 */
void DisableAllIRQ(void)
{
    SYS_DisableAllIrq(NULL);
}

/*********************************************************************
 * @fn      OTA_IAP_PROM
 *
 * @brief   OTA_IAP_PROM
 *
 * @return  none
 */
void OTA_IAP_PROM(void)
{
    uint8_t  status = 0;
    /* 当前是ImageA，直接编程 */
    status = FLASH_ROM_WRITE(OpAdd, flash_buf, flash_buf_uesd_len);
    if(status)
    {
#if(DEBUG_OTA)
        PRINT("IAP_PROM err \r\n");
#endif
        iap_ok = 0;
    }
    flash_buf_uesd_len = 0;
    OTA_IAP_SendCMDDealSta(status);
}

/*********************************************************************
 * @fn      OTA_IAP_VERIFY
 *
 * @brief   OTA_IAP_VERIFY
 *
 * @return  none
 */
void OTA_IAP_VERIFY(void)
{
    uint8_t  status = 0;
    /* 当前是ImageA，直接读取ImageB校验 */
    status = FLASH_ROM_VERIFY(OpAdd, flash_buf, flash_buf_uesd_len);
    if(status)
    {
#if(DEBUG_OTA)
        PRINT("IAP_VERIFY err \r\n");
#endif
        iap_ok = 0;
    }
    flash_buf_uesd_len = 0;
    VerifyStatus |= status;
    OTA_IAP_SendCMDDealSta(VerifyStatus);
}
uint8_t first_iap =1;
/*********************************************************************
 * @fn      Rec_OTA_IAP_DataDeal
 *
 * @brief   接收到OTA数据包处理
 *
 * @return  none
 */
void Rec_OTA_IAP_DataDeal(void)
{
//    PRINT("Rec_OTA_IAP_DataDeal \r\n");
    switch(iap_rec_data.other.buf[0])
    {
        /* 握手 */
        case CMD_HAND_SHAKE:
        {
            if( !memcmp(iap_rec_data.handshake.string, hand_shake_string, 7))
            {
                uint8_t send_buf[7];

#if(DEBUG_OTA)
                PRINT("CMD_HAND_SHAKE \r\n");
#endif
//
                send_buf[0] = CMD_HAND_SHAKE_ACK;
                send_buf[1] = 0x04;
                send_buf[2] = (uint8_t)(hex_num & 0xff);
                send_buf[3] = (uint8_t)((hex_num >> 8) & 0xff);
                send_buf[4] = (uint8_t)((hex_num >> 16) & 0xff);
                send_buf[5] = (uint8_t)((hex_num >> 24) & 0xff);

                send_buf[6] = OTA_get_checksum(send_buf,6);

                /* 发送信息 */
                USB_IAP_report(send_buf, 7);
            }
            else
            {
                OTA_IAP_SendCMDDealSta(IAP_STATE_FAILURE);
            }
            break;
        }
        /* 编程 */
        case CMD_IAP_PROM:
        {
            if(first_iap)
            {
                first_iap = 0;
                #define User_PRO_IS_APP_ADDR    0x7100
                EEPROM_ERASE(User_PRO_IS_APP_ADDR , EEPROM_PAGE_SIZE);
                uint8_t IAP_FLAG[4]={0x01};//0x01代表进入了boot下载过
                EEPROM_WRITE(User_PRO_IS_APP_ADDR,IAP_FLAG,4);
            }


            uint32_t i;
            uint8_t  status;

            OpParaDataLen = iap_rec_data.program.len;
            OpAdd = (uint32_t)(iap_rec_data.program.addr[0]);
            OpAdd |= ((uint32_t)(iap_rec_data.program.addr[1]) << 8);
            OpAdd = OpAdd * 16;
            if( OpAdd == 0x1000 )
            {
                if((iap_rec_data.program.buf[4]|(iap_rec_data.program.buf[5]<<8)|
                    (iap_rec_data.program.buf[6]<<16)|(iap_rec_data.program.buf[7]<<24)) != IAP_SAFE_FLAG)
                {
                    iap_ok = 0;
                    PRINT("IAP_SAFE_FLAG err \r\n", (iap_rec_data.program.buf[4]|(iap_rec_data.program.buf[5]<<8)|
                        (iap_rec_data.program.buf[6]<<16)|(iap_rec_data.program.buf[7]<<24)));
                    OTA_IAP_SendCMDDealSta(0xFF);
                    break;
                }
            }

            OpAdd += IMAGE_A_SIZE;
//            OpAdd += IMAGE_A_SIZE;

#if(DEBUG_OTA)
//                PRINT("IAP_PROM: %08x len:%d \r\n", (int)OpAdd, (int)OpParaDataLen);

#endif
            /* 当前是ImageA，直接编程 */
            status = FLASH_ROM_WRITE(OpAdd, iap_rec_data.program.buf, (uint16_t)OpParaDataLen);
            if(status)
            {
#if(DEBUG_OTA)
                PRINT("IAP_PROM err \r\n");
#endif
                iap_ok = 0;
            }
            OTA_IAP_SendCMDDealSta(status);
            break;
        }
        /* 擦除 -- 蓝牙擦除由主机控制 */
        case CMD_IAP_ERASE:
        {
            OpAdd = (uint32_t)(iap_rec_data.erase.addr[0]);
            OpAdd |= ((uint32_t)(iap_rec_data.erase.addr[1]) << 8);
            OpAdd = OpAdd * 16;
            OpAdd += IMAGE_A_SIZE;
            EraseBlockNum = (uint32_t)(iap_rec_data.erase.block_num[0]);
            EraseBlockNum |= ((uint32_t)(iap_rec_data.erase.block_num[1]) << 8);
            EraseAdd = OpAdd;
            EraseBlockCnt = 0;

            /* 检验就放在擦除里清0 */
            VerifyStatus = 0;

            iap_ok = 1;
#if(DEBUG_OTA)
            PRINT("IAP_ERASE start:%08x num:%d\r\n", (int)OpAdd, (int)EraseBlockNum);
#endif

            if(EraseAdd < IMAGE_B_START_ADD || (EraseAdd + (EraseBlockNum) * FLASH_BLOCK_SIZE) > IMAGE_USER_START_ADD)
            {
                OTA_IAP_SendCMDDealSta(0xFF);
            }
            else
            {
                /* 修改DataFlash，切换至ImageIAP */
                SwitchImageFlag(IMAGE_IAP_FLAG);
                OTA_event |= OTA_FLASH_ERASE_EVT;
            }
            break;
        }
        /* 校验 */
        case CMD_IAP_VERIFY:
        {
            uint32_t i;
            uint8_t  status = 0;

            OpParaDataLen = iap_rec_data.verify.len;

            OpAdd = (uint32_t)(iap_rec_data.verify.addr[0]);
            OpAdd |= ((uint32_t)(iap_rec_data.verify.addr[1]) << 8);
            OpAdd = OpAdd * 16;

            OpAdd += IMAGE_A_SIZE;
//            OpAdd += IMAGE_A_SIZE;
//                PRINT("IAP_VERIFY: %08x len:%d \r\n", (int)OpAdd, (int)OpParaDataLen);

            /* 当前是ImageA，直接读取ImageB校验 */
            status = FLASH_ROM_VERIFY(OpAdd, iap_rec_data.verify.buf, OpParaDataLen);
            if(status)
            {
#if(DEBUG_OTA)
                PRINT("IAP_VERIFY err \r\n");
#endif
                iap_ok = 0;
            }
            VerifyStatus |= status;
            OTA_IAP_SendCMDDealSta(VerifyStatus);
            break;
        }
        /* 编程结束 */
        case CMD_IAP_END:
        {
#if(DEBUG_OTA)
            PRINT("IAP_END \r\n");
#endif
            if(flash_buf_uesd_len)
            {
                uint8_t  status = 0;
                /* 当前是ImageA，直接读取ImageB校验 */
                status = FLASH_ROM_VERIFY(OpAdd, flash_buf, flash_buf_uesd_len);
                if(status)
                {
#if(DEBUG_OTA)
                    PRINT("IAP_VERIFY err \r\n");
#endif
                    iap_ok = 0;
                }
                flash_buf_uesd_len = 0;
                VerifyStatus |= status;
                OTA_IAP_SendCMDDealSta(VerifyStatus);
                if(VerifyStatus)
                {
                    break;
                }
            }
            else {
                OTA_IAP_SendCMDDealSta(IAP_STATE_SUCCESS);
            }
            if(iap_ok)
            {
                /* 延迟复位 */
                DelayMs(50);
                OTA_event |= OTA_IAP_END_EVT;
            }
            else {
#if(DEBUG_OTA)
                PRINT("IAP_end err \r\n");
#endif
            }
            break;
        }
        case CMD_IAP_INFO:
        {
#if(DEBUG_OTA)
            PRINT("IAP_INFO \r\n");
#endif

            uint8_t send_buf[11];

            send_buf[0] = CMD_IAP_INFO_ACK;
            send_buf[1] = 8;
            /* IMAGE_SIZE */
            send_buf[2] = (uint8_t)(IMAGE_A_SIZE & 0xff);
            send_buf[3] = (uint8_t)((IMAGE_A_SIZE >> 8) & 0xff);
            send_buf[4] = (uint8_t)((IMAGE_A_SIZE >> 16) & 0xff);
            send_buf[5] = (uint8_t)((IMAGE_A_SIZE >> 24) & 0xff);

            /* BLOCK SIZE */
            send_buf[6] = (uint8_t)(FLASH_BLOCK_SIZE & 0xff);
            send_buf[7] = (uint8_t)((FLASH_BLOCK_SIZE >> 8) & 0xff);

            send_buf[8] = ID_CH585&0xFF;
            send_buf[9] = (ID_CH585>>8)&0xFF;
            send_buf[10] = OTA_get_checksum(send_buf,10);

            /* 发送信息 */
            USB_IAP_report(send_buf, 11);

            break;
        }

        default:
        {
            PRINT("cmd err ! %x \r\n",iap_rec_data.other.buf[0]);

            OTA_IAP_CMDErrDeal();
            break;
        }
    }
}

/*********************************************************************
 * @fn      OTA_IAPReadDataComplete
 *
 * @brief   OTA 数据读取完成处理
 *
 * @param   index   - OTA 通道序号
 *
 * @return  none
 */
void OTA_IAPReadDataComplete(unsigned char index)
{
#if(DEBUG_OTA)
    PRINT("OTA Send Comp \r\n");
#endif
}


/*********************************************************************
 * @fn      OTA_USB_IAPWriteData
 *
 * @brief   OTA 通道数据接收完成处理
 *
 * @param   index   - OTA 通道序号
 * @param   p_data  - 写入的数据
 * @param   w_len   - 写入的长度
 *
 * @return  none
 */
void OTA_USB_IAPWriteData(unsigned char *p_data, unsigned char w_len)
{
    if(p_data[p_data[1]+2] != OTA_get_checksum( p_data, p_data[1]+2 ))
    {
        OTA_IAP_SendCMDDealSta(IAP_STATE_RETRAN);
    }
    else
    {
        memcpy((unsigned char *)&iap_rec_data, p_data, p_data[1]+3);
        // 协议不一样，IAP协议的数据长度包含了地址两字节，手机OTA不包括
        iap_rec_data.program.len -= 2;
        Rec_OTA_IAP_DataDeal();
    }
}
/*********************************************************************
*********************************************************************/
