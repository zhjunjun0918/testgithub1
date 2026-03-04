/********************************** (C) COPYRIGHT *******************************
 * File Name          : keydefine.c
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
#include "hal.h"
#include "manu.h"
#include "app.h"
#include "usb.h"
#include "rf.h"
#include "access.h"
#include "keyboard.h"
#include "keydefine.h"
#include <keyscan.h>
#include "usb_desc.h"
#include "IC5283.h"
#include "Oled_display.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
uint8_t keydefine_taskID;
uint8_t mouse_click_time;
uint16_t mouse_click_delay;

uint8_t macro_list[MACRO_PARALLEL_NUM]={0xFF};
uint8_t macro_mode[MACRO_PARALLEL_NUM];
uint8_t macro_cnt[MACRO_PARALLEL_NUM];

uint16_t macro_num[MACRO_PARALLEL_NUM];
uint16_t macro_idx[MACRO_PARALLEL_NUM];

uint8_t macro_mouse_data[MACRO_PARALLEL_NUM][4+1]={0};
uint8_t macro_key_bit_buf[MACRO_PARALLEL_NUM][15+1];
uint8_t macro_key_byte_buf[MACRO_PARALLEL_NUM][8+1];
uint8_t macro_key_data_bit[15+1];
uint8_t macro_key_data_byte[8+1];
uint8_t macro_key_data_bit_flag = 0;
uint8_t macro_key_data_byte_flag = 0;

/*********************************************************************
 * GLOBAL TYPEDEFS
 */
uint16_t keydefine_process_event(uint8_t task_id, uint16_t events);

/*********************************************************************
 * @fn      keydefine_init
 *
 * @brief   keydefine_init
 *
 * @return  null
 */
void keydefine_init()
{
    keydefine_taskID = TMOS_ProcessEventRegister(keydefine_process_event);
    LED_Init();
    OLED_Init();
    tmos_start_reload_task(keydefine_taskID, KEYDEFINE_RESET_EVENT, 1600/250);
}

/*********************************************************************
 * @fn      keydefine_process_event
 *
 * @brief   keyboard 事件处理
 *
 * @param   task_id - 任务ID
 * @param   events  - 事件标志
 *
 * @return  未完成事件
 */
uint16_t keydefine_process_event(uint8_t task_id, uint16_t events)
{
    if(events & KEYDEFINE_RESET_EVENT)
    {
        LED_Display();
        OLED_Display() ;
        BLED_Display();
        return events ^ KEYDEFINE_RESET_EVENT;
    }

    // if(events & KEYDEFINE_MOUSE_CLICK_EVENT)
    // {
    //     uint8_t mouse_data[4+1]={0};

    //     mouse_click_time--;
    //     mouse_data[0] = CMD_MOUSE;
    //     mouse_data[1] = (mouse_click_time%2)?0x01:0x00;
    //     trans_send_data(mouse_data,4+1);
    //     if(mouse_click_time)
    //     {
    //         tmos_start_task(keydefine_taskID, KEYDEFINE_MOUSE_CLICK_EVENT, mouse_click_delay*16);
    //     }
    //     return events ^ KEYDEFINE_MOUSE_CLICK_EVENT;
    // }

    // for(uint8_t idx=0; idx<MACRO_PARALLEL_NUM; idx++)
    // {
    //     if(events & KEYDEFINE_MACRO_LIST_EVENT(idx))
    //     {
    //         uint32_t addr;
    //         uint8_t macro_type;
    //         uint8_t macro_key;
    //         uint16_t macro_delay;
    //         addr = BUILD_UINT32(macro[macro_list[idx]*4],macro[macro_list[idx]*4+1],macro[macro_list[idx]*4+2],macro[macro_list[idx]*4+3]);
    //         macro_idx[idx]++;
    //         macro_type = macro[macro_idx[idx]*4+3+addr];
    //         macro_key = macro[macro_idx[idx]*4+2+addr];
    //         macro_delay = macro[macro_idx[idx]*4+addr]|(macro[macro_idx[idx]*4+1+addr]<<8);
    //         PRINT("%d/%d T %x K %x DELAY %d\n",macro_idx[idx],macro_num[idx],macro_type,macro_key,macro_delay);
    //         keydefine_macro_process(idx, macro_type, macro_key);
    //         if(macro_idx[idx]<macro_num[idx])
    //         {
    //             tmos_start_task(keydefine_taskID, KEYDEFINE_MACRO_LIST_EVENT(idx), macro_delay);
    //         }
    //         else
    //         {
    //             if(macro_mode[idx] == KEYDEFINE_MACRO_MODE_TIME)
    //             {
    //                 macro_cnt[idx]--;
    //                 if(macro_cnt[idx])
    //                 {
    //                     macro_idx[idx] = 0;
    //                     tmos_set_event(keydefine_taskID, KEYDEFINE_MACRO_LIST_EVENT(idx));
    //                     return events ^ KEYDEFINE_MACRO_LIST_EVENT(idx);
    //                 }
    //             }
    //             else if(macro_mode[idx] == KEYDEFINE_MACRO_MODE_CYCLE)
    //             {
    //                 macro_idx[idx] = 0;
    //                 tmos_set_event(keydefine_taskID, KEYDEFINE_MACRO_LIST_EVENT(idx));
    //                 return events ^ KEYDEFINE_MACRO_LIST_EVENT(idx);
    //             }
    //             keydefine_macro_end(idx);
    //         }
    //         return events ^ KEYDEFINE_MACRO_LIST_EVENT(idx);
    //     }
    // }

    return 0;
}

/*********************************************************************
 * @fn      keydefine_find
 *
 * @brief   keydefine_find
 *
 * @return  null
 */
__HIGH_CODE
uint8_t *keydefine_find(uint8_t idx)
{
    if(idx==0xFF)
        return 0;
    if(key_define[idx*4])
        return &(key_define[idx*4]);
    return 0;
}


/*********************************************************************
 * @fn      keydefine_execute
 *
 * @brief   keydefine_execute
 *
 * @return  null
 */
uint8_t keydefine_execute(uint8_t *pPage, uint8_t type, uint8_t *key_out, uint8_t *num_out)
{
    PRINT("K %x T %x\n",pPage[0],type);
    switch(pPage[0])
    {
        case KEYDEFINE_PAGE_MOUSE:
        {
            uint8_t mouse_data[4+1]={0};
            mouse_data[0] = CMD_MOUSE;
            if(type == KEYDEFINE_TYPE_PRESS)
            {
                if(pPage[1] == 0x01)//L/M/R/4/5 类
                {
                    mouse_data[1] = pPage[2];
                    return trans_send_data(mouse_data,4+1);
                }
                else if(pPage[1] == 0x03)//滚轮类
                {
                    mouse_data[4] = pPage[2];
                    return trans_send_data(mouse_data,4+1);
                }
                else if(pPage[1] == 0x05)//连击功能// (N) 连击次数(仅限连击功能)(左键)
                {
                    mouse_click_time = pPage[2]*2-1;
                    mouse_click_delay = pPage[3]/2;
                    tmos_start_task(keydefine_taskID, KEYDEFINE_MOUSE_CLICK_EVENT, mouse_click_delay*16);
                    mouse_data[1] = 0x01;
                    return trans_send_data(mouse_data,4+1);
                }
                else if(pPage[1] == 0x06)//光标// 0x01  X 方向移动 (0x02) Y 方向移动
                {
                    mouse_data[pPage[2]+1] = pPage[3];
                    return trans_send_data(mouse_data,4+1);
                }
            }
            else if(type == KEYDEFINE_TYPE_RELEASE)
            {
                if(pPage[1] == 0x01)//L/M/R/4/5 类
                {
                    return trans_send_data(mouse_data,4+1);
                }
                else if(pPage[1] == 0x05)//连击功能// (N) 连击次数(仅限连击功能)(哪个键？？？)
                {

                }
            }
            break;
        }

        case KEYDEFINE_PAGE_KEYBOARD:
        {
            key_out[0] = pPage[1];
            if(pPage[2])
            {
                key_out[1] = pPage[2];
                *num_out = 1;
            }
            break;
        }

        case KEYDEFINE_PAGE_CONSUMER:
        {
            uint8_t consumer_data[2+1]={0};
            consumer_data[0] = CMD_CONSUMER;
            if(type == KEYDEFINE_TYPE_PRESS)
            {
                consumer_data[1] = pPage[1];
                consumer_data[2] = pPage[2];
                return trans_send_data(consumer_data,2+1);
            }
            else if(type == KEYDEFINE_TYPE_RELEASE)
            {
                return trans_send_data(consumer_data,2+1);
            }
            break;
        }

        case KEYDEFINE_PAGE_SYSTEM:
        {
            uint8_t system_data[2+1]={0};
            system_data[0] = CMD_SYS_CTL;
            if(type == KEYDEFINE_TYPE_PRESS)
            {
                system_data[1] = pPage[1];
                system_data[2] = pPage[2];
                return trans_send_data(system_data,2+1);
            }
            else if(type == KEYDEFINE_TYPE_RELEASE)
            {
                return trans_send_data(system_data,2+1);
            }
            break;
        }

        case KEYDEFINE_PAGE_EXTRA:
        {
            break;
        }

        case KEYDEFINE_PAGE_MACRO:
        {
            uint8_t idx;
            uint32_t addr;
            idx = keydefine_find_vaild_macro_list(pPage[1]);//0x00~ 0x64 (支援100 组Macro Key)
            if(idx==0xFF)
            {
                PRINT("macro list full\n");
                return 0xFF;
            }
            if(type == KEYDEFINE_TYPE_PRESS)
            {
                if(macro_list[idx] != 0xFF)
                {
                    if(macro_mode[idx] == KEYDEFINE_MACRO_MODE_CYCLE)
                    {
                        tmos_stop_task(keydefine_taskID, KEYDEFINE_MACRO_LIST_EVENT(idx));
                        keydefine_macro_end(idx);
                        break;
                    }
                }
                macro_list[idx] = pPage[1];
                addr = BUILD_UINT32(macro[macro_list[idx]*4],macro[macro_list[idx]*4+1],macro[macro_list[idx]*4+2],macro[macro_list[idx]*4+3]);
                macro_num[idx] = (macro[addr]|(macro[addr+1]<<8))/2 ;
                macro_idx[idx] = 0;
                macro_mode[idx] = pPage[2];
                macro_cnt[idx] = pPage[3];
                PRINT("mlist %d addr 0x%4x num %d\n",macro_list[idx],addr,macro_num[idx]);
                if(macro_idx[idx]<macro_num[idx])
                {
                    tmos_set_event(keydefine_taskID, KEYDEFINE_MACRO_LIST_EVENT(idx));
                }

            }
            else if(type == KEYDEFINE_TYPE_RELEASE)
            {
                if(macro_mode[idx] == KEYDEFINE_MACRO_MODE_HOLD)
                {
                    tmos_stop_task(keydefine_taskID, KEYDEFINE_MACRO_LIST_EVENT(idx));
                    keydefine_macro_end(idx);
                }
                PRINT("macro RELEASE\n");
            }
            break;
        }

        case KEYDEFINE_PAGE_MULTI:
        {
            *num_out = 0;
            key_out[0] = 0;
            for(int i=0; i<3; i++)
            {
                if(pPage[1+i])
                {
                    key_out[1+i] = pPage[1+i];
                    num_out++;
                }
            }
            break;
        }

        case KEYDEFINE_PAGE_SOCD:
        {
            break;
        }
    }
    return 0;
}
/*********************************************************************
 * @fn      keydefine_find_vaild_macro_list
 *
 * @brief   keydefine_find_vaild_macro_list
 *
 * @return  null
 */
uint8_t keydefine_find_vaild_macro_list(uint8_t idx)
{
    for(uint8_t i=0; i<MACRO_PARALLEL_NUM; i++)
    {
        if(macro_list[i] == idx)
        {
            return i;
        }
    }
    for(uint8_t i=0; i<MACRO_PARALLEL_NUM; i++)
    {
        if(macro_list[i] == 0xFF)
        {
            return i;
        }
    }
    return 0xFF;
}

/*********************************************************************
 * @fn      keydefine_macro_process
 *
 * @brief   keydefine_macro_process
 *
 * @return  null
 */
uint8_t keydefine_macro_process(uint8_t idx, uint8_t type, uint8_t key)
{
    macro_mouse_data[idx][0] = CMD_MOUSE;
    if(type & 0x80) //按下
    {
        if(((type>>4)&0x07) == KEYDEFINE_MACRO_TYPE_MS_KEY)
        {
            macro_mouse_data[idx][1] |= key;
            return trans_send_data(macro_mouse_data[idx],4+1);
        }
        else if(((type>>4)&0x07) == KEYDEFINE_MACRO_TYPE_MS_EC)
        {
            macro_mouse_data[idx][4] = key;
            // TODO 滚轮保持还是清空？
            return trans_send_data(macro_mouse_data[idx],4+1);
        }
        else if(((type>>4)&0x07) == KEYDEFINE_MACRO_TYPE_KB_KEY)
        {

            if(key<0xE0)
            {
                //新按下的按键，添加到按键列表
                macro_key_bit_buf[idx][(key)/8+1] |= 1<<((key)%8);
                macro_key_data_bit[(key)/8+1] |= 1<<((key)%8);
                macro_key_data_bit_flag = 1;
            }
            else
            {
                macro_key_byte_buf[idx][1] |= 1<<(key&0x0F);
                macro_key_data_byte[1]|= 1<<(key&0x0F);
                macro_key_data_byte_flag = 1;
            }
        }
    }
    else        //弹起)
    {
        if(((type>>4)&0x07) == KEYDEFINE_MACRO_TYPE_MS_KEY)
        {
            macro_mouse_data[idx][1] &= ~key;
            return trans_send_data(macro_mouse_data[idx],4+1);
        }
        else if(((type>>4)&0x07) == KEYDEFINE_MACRO_TYPE_MS_EC)
        {
            macro_mouse_data[idx][4] = 0;
        }
        else if(((type>>4)&0x07) == KEYDEFINE_MACRO_TYPE_KB_KEY)
        {
            if(key<0xE0)
            {
                //抬起的按键，取消掉
                macro_key_bit_buf[idx][(key)/8+1] &= ~(1<<((key)%8));
                macro_key_data_bit[(key)/8+1] &= ~(1<<((key)%8));
                macro_key_data_bit_flag = 1;
            }
            else
            {
                macro_key_byte_buf[idx][1] &= ~(1<<(key&0x0F));
                macro_key_data_byte[1] &= ~(1<<(key&0x0F));
                macro_key_data_byte_flag = 1;
            }
        }
    }
    return 0;
}

/*********************************************************************
 * @fn      keydefine_macro_end
 *
 * @brief   keydefine_macro_end
 *
 * @return  null
 */
void keydefine_macro_end(uint8_t idx)
{
    macro_list[idx] = 0xFF;
    macro_mode[idx] = 0;
    macro_cnt[idx] = 0;
    for(int i=0; i<15; i++)
    {
        if(macro_key_bit_buf[idx][i+1])
        {
            macro_key_data_bit_flag = 1;
            macro_key_data_bit[i+1] &= ~macro_key_bit_buf[idx][i+1];
        }
    }
    if(macro_key_byte_buf[idx][1])
    {
        macro_key_data_byte_flag = 1;
        macro_key_data_byte[1] &= ~macro_key_byte_buf[idx][1];
    }
    if(macro_mouse_data[idx][1])
    {
        macro_mouse_data[idx][1] = 0;
        macro_mouse_data[idx][4] = 0;
        trans_send_data(macro_mouse_data[idx],4+1);
    }
}
/******************************** endfile @rf ******************************/
