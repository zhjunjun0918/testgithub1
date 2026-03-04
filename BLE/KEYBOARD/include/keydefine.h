/********************************** (C) COPYRIGHT *******************************
* File Name          : keydefine.h
* Author             : Hikari
* Version            : V1.0
* Date               : 2024/01/18
* Description        : 
*******************************************************************************/

#ifndef __keydefine_H
#define __keydefine_H

#ifdef __cplusplus
extern "C"
{
#endif

#define MACRO_PARALLEL_NUM      8

#define KEYDEFINE_RESET_EVENT               (1<<0)
#define KEYDEFINE_MOUSE_CLICK_EVENT         (1<<1)
#define KEYDEFINE_MACRO_LIST_START_EVENT    (1<<2)
#define KEYDEFINE_MACRO_LIST_END_EVENT      (KEYDEFINE_MACRO_LIST_START_EVENT<<MACRO_PARALLEL_NUM)
#define KEYDEFINE_MACRO_LIST_EVENT(a)      (KEYDEFINE_MACRO_LIST_START_EVENT<<a)


#define KEYDEFINE_PAGE_DFU              (0x00)
#define KEYDEFINE_PAGE_MOUSE            (0x01)
#define KEYDEFINE_PAGE_KEYBOARD            (0x02)
#define KEYDEFINE_PAGE_CONSUMER            (0x03)
#define KEYDEFINE_PAGE_SYSTEM            (0x04)
#define KEYDEFINE_PAGE_EXTRA            (0x05)
#define KEYDEFINE_PAGE_MACRO            (0x06)
#define KEYDEFINE_PAGE_MULTI            (0x07)
#define KEYDEFINE_PAGE_SOCD            (0x0B)

#define KEYDEFINE_MACRO_MODE_ONCE            (0x00)
#define KEYDEFINE_MACRO_MODE_TIME            (0x01)
#define KEYDEFINE_MACRO_MODE_CYCLE           (0x02)
#define KEYDEFINE_MACRO_MODE_HOLD            (0x03)
#define KEYDEFINE_MACRO_MODE_TICK            (0x04)

#define KEYDEFINE_MACRO_TYPE_MS_KEY          (0x01)
#define KEYDEFINE_MACRO_TYPE_MS_EC           (0x02)
#define KEYDEFINE_MACRO_TYPE_KB_KEY          (0x03)

void keydefine_init(void);
void keydefine_receive(uint8_t *pData, uint8_t len);
uint8_t *keydefine_find(uint8_t idx);

#define KEYDEFINE_TYPE_HOLD             (0x00)
#define KEYDEFINE_TYPE_PRESS            (0x01)
#define KEYDEFINE_TYPE_RELEASE          (0x02)

extern uint8_t macro_key_data_bit[15+1];
extern uint8_t macro_key_data_byte[8+1];
extern uint8_t macro_key_data_bit_flag;
extern uint8_t macro_key_data_byte_flag;
extern void keydefine_macro_end(uint8_t idx);
extern uint8_t keydefine_taskID;
uint8_t keydefine_macro_process(uint8_t idx, uint8_t type, uint8_t key);
uint8_t keydefine_find_vaild_macro_list(uint8_t idx);
uint8_t keydefine_execute(uint8_t *pPage, uint8_t type, uint8_t *key_out, uint8_t *num_out);
#ifdef __cplusplus
}
#endif

#endif
