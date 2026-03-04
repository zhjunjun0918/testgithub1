
/********************************** (C) COPYRIGHT *******************************
* File Name          : keyscan.h
* Author             : Hikari
* Version            : V1.0
* Date               : 2024/01/18
* Description        : 
*******************************************************************************/

#ifndef __keyscan_H
#define __keyscan_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "CH58x_common.h"
// 5分钟一档睡眠，30分钟二档睡眠
#define IDEL_SLEEP_TIMEOUT              1600*5*60
//#define IDEL_SLEEP_TIMEOUT              1600*5
#define DEEP_SLEEP_TIMEOUT              1600*60*28

// 回连10s一档睡眠，1min二档睡眠
#define CONNECTING_IDEL_SLEEP_TIMEOUT              1600*10
#define CONNECTING_DEEP_SLEEP_TIMEOUT              1600*20*1

// 配对1min一档睡眠，5min二档睡眠 
#define PAIR_IDEL_SLEEP_TIMEOUT              1600*30*1
#define PAIR_DEEP_SLEEP_TIMEOUT              1600*60*5
#define CONNECTING_10S_LED_EVENT            1<<0
#define CONNECTING_10S_TIMEOUT_EVENT            1<<1
#define IDEL_SLEEP_EVENT            1<<8
#define DEEP_SLEEP_EVENT            1<<9
#define UPDATE_SLEEP_EVENT            1<<10
#define RF_DATA_EXIT_SLEEP          0x94

#define MODE_USB            0
#define MODE_BT             1
#define MODE_2_4G           2

#define SYS_WIN            0
#define SYS_MAC            1
#define	SYS_IOS			   2
#define	SYS_ANDR		   3

#define KEY_R_0              (GPIO_Pin_10)       //A
#define KEY_R_1              (GPIO_Pin_11)       //
#define KEY_R_2              (GPIO_Pin_12)       //
#define KEY_R_3              (GPIO_Pin_13)       //
#define KEY_R_4              (GPIO_Pin_14)       //
#define KEY_R_5              (GPIO_Pin_15)       //
#define KEY_R_6              (GPIO_Pin_3)       //


#define PIN_ADC              (GPIO_Pin_2)       //A

#define KEY_C_0              (GPIO_Pin_7)       //A
#define KEY_C_1              (GPIO_Pin_8)       //A
#define KEY_C_2              (GPIO_Pin_9)       //A
#define KEY_C_3              (GPIO_Pin_9)       //B
#define KEY_C_4              (GPIO_Pin_8)       //B
#define KEY_C_5              (GPIO_Pin_17)       //B
#define KEY_C_6              (GPIO_Pin_16)       //B
#define KEY_C_7              (GPIO_Pin_15)       //
#define KEY_C_8              (GPIO_Pin_14)       //
#define KEY_C_9              (GPIO_Pin_13)       //
#define KEY_C_10              (GPIO_Pin_12)       //
#define KEY_C_11              (GPIO_Pin_7)       //
#define KEY_C_12              (GPIO_Pin_6)       //
#define KEY_C_13              (GPIO_Pin_5)       //
#define KEY_C_14              (GPIO_Pin_4)       //
#define KEY_C_15              (GPIO_Pin_19)       //
#define KEY_C_16              (GPIO_Pin_18)       //

#define  KEY_BT         (1<<1)//A
#define  KEY_2_4G       (1<<5)//A
#define  KEY_CABLE      (1<<2)//B
#define  KEY_CHARGE     (1<<3)//B
#define  KEY_OSmode     (1<<23)//B

#define  KEY_BT_ST         GPIOA_ReadPortPin(KEY_BT)
#define  KEY_2_4G_ST       GPIOA_ReadPortPin(KEY_2_4G)
#define  KEY_CABLE_ST      GPIOB_ReadPortPin(KEY_CABLE)
//#define  KEY_CABLE_ST      1    //打开此宏定义表示关闭自动切换到有线模式
#define  KEY_CHARGE_ST     GPIOB_ReadPortPin(KEY_CHARGE)
#define  KEY_OSmode_ST     GPIOB_ReadPortPin(KEY_OSmode)
#define LOG_ASSERT(EXPR)                                                       \
if (!(EXPR))                                                                  \
{                                                                             \
    PRINT("(%s) has assert failed at %s.\n", #EXPR, __FUNCTION__);         \
}
//    while (1);                                                                \

// 基本数据
#define CMD_CLASS_KEYBOARD      0xA1
#define CMD_ALL_KEYBOARD        0xA2
#define CMD_CONSUMER            0xA3
#define CMD_SYS_CTL             0xA4
#define CMD_FN_DATA             0xA5
#define CMD_CTL_TYPE            0xA6
#define CMD_BATT_INFO           0xA7
#define CMD_MOUSE               0xA8
#define CMD_BLE_DEVICE_INFO     0xA9
#define CMD_SMART_WHEEL         0xAA
#define CMD_RESERVED            0xAB
#define CMD_MANUFACTURER        0x91
#define CMD_ACK                 0x61

#define RF_DATA_LED                 CMD_CLASS_KEYBOARD
#define RF_DATA_IAP                 0x92
#define RF_DATA_MANUFACTURER        CMD_MANUFACTURER
#define RF_DATA_SLEEP               0x93

#define USB_DATA_LED                0xB1
#define USB_DATA_IAP                0xB2
#define USB_DATA_MANUFACTURER       0xB8

#define ENTER_SLEEP                 0x55
#define EXIT_SLEEP                  0xAA
#define			LKEY_RESET_CNT		30				//3sec/100ms
#define		LED_PAIR_CNT						10*60*1			//配对指示时间@100ms
#define		LKEY_PAIR_CNT						30					//长按配对时间@100ms
#define			LKEY_NORMAL_CNT		30				//
typedef struct
{
	uint8_t cnt;			//时间计数
	uint8_t flag;			//时间计时到标识
}SysTM;
#define KEY_EVENT_QUEUE_SIZE 168

typedef struct {
    uint8_t keyIndex;//索引
    uint8_t makeFlag;//是否按下
    uint8_t valid;//键值
} KeyEvent_t;
extern uint16_t KEY_SCAN_FREQ ;
extern SysTM	Sys1ms,Sys2ms,Sys100ms;
extern uint8_t keyscan_taskID;
extern uint8_t vbat_info;
extern volatile uint8_t key_scan_flag;
extern uint8_t work_mode;
extern uint8_t key_fn_flag;
extern uint8_t key_fn_B_flag; //Fn+B之前已被按下标志
extern uint8_t sys_data_byte[2+1];
extern volatile uint8_t idel_sleep_flag; // 一档睡眠
extern volatile uint8_t deep_sleep_flag; // 二档睡眠
extern uint8_t power_save_mode;
extern uint8_t rMacro_NO;
extern uint8_t rMacro_mode,rMacro_mode_Old;
extern uint8_t rMacro_RepeatTime[2];
extern uint32_t rMacro_addr;
extern uint16_t rMacro_num[2];
extern uint16_t rMacro_num[2];
extern uint8_t f_MacroPlay;
extern uint32_t rMacro_DelayCnt[2];
extern uint8_t f_API_MacroPlayTimer;
extern uint8_t f_MacroPlay_Break;
extern uint8_t f_MacroPlayMode4_Make;
extern uint8_t f_MacroPlayMode4_Break;
extern uint8_t bmDoubleClickPlay;
extern uint8_t KB_MacroPalyDelay;
extern uint8_t rMacro_AddrIndex;
extern uint32_t rMacor_StartAddr;
extern uint8_t bmSendKBFlag;
extern uint8_t bmSendConsumerFlag;
extern uint8_t bmSendSystemFlag;
extern uint8_t bmSendKB1KeyFlag;
extern uint8_t keyscan_taskID;
extern uint8_t vbat_info;
extern uint8_t work_mode;
extern uint8_t key_fn_B_flag; //Fn+B之前已被按下标志
extern uint8_t sys_data_byte[2+1];
extern uint8_t next_work_mode ;
extern uint8_t by_2ms ;
extern uint8_t frequency_save_mode;
extern uint8_t entern_power_save_mode ;
extern uint8_t f_Power_Charge;
extern uint8_t f_Power_Full;
extern uint8_t rLKey_Cnt;											//长按按键计时
extern uint8_t f_PairLED;
extern uint8_t f_ReLinkLED;
extern uint8_t col_index;
extern uint8_t row_index;
extern uint8_t bufKB_Usage[9] ;    //9
extern uint8_t bufKB_Consumer[3];
extern uint8_t bufKB_System[3];
extern uint8_t bufKB_bUsage[16];
extern uint32_t Sleep_Mode ;
extern uint8_t rKBDelayMode ;
extern uint8_t work_mode_cur ;
extern uint8_t bufKB_Mouse[6] ;
extern uint8_t bmSendMouseFlag;
extern uint8_t ledoff_save_mode;
extern uint8_t key_temp[4];
extern uint8_t rOS_mode ; 
extern const uint32_t pb_bit_values[];
extern const uint32_t bit_masks[];
void keyscan_init(void);
void keyscan_scan_freq_set(uint8_t div);
void keyscan_scan_process(void);
void keyscan_enter_sleep(void);
void keyscan_exit_sleep(void);
void Process_LED_Events(void);
void keyscan_sleep_update(void);
void KB_GPIO_SCAN(void);
void TimeBase_Func(void);
void KB_MacroPlay(void);
void KB_API_MacroPaly(void);
void AllKey_Release(void);
uint8_t KEY_APIChk_Func(void);
void keyscan_scan(void);
void All_Col_SetInput(void);
void keyscan_init(void);
void keyscan_scan_freq_set(uint8_t div);
void keyscan_scan_process(void);
void keyscan_enter_sleep(void);
void keyscan_exit_sleep(void);
void keyscan_sleep_update(void);
void KB_API_MacroRelease(void);
void KB_API_SetKeyBuf(uint8_t Code);
void fnKB_UsbSend(void);
void All_Row_Set_Low(void);
uint32_t KB_GetColStatus_Slow(void);
void All_Row_Set_HIGH(void);
void fnKB_OneRow_OutputHIGH(uint8_t index);
void fnKB_OneRow_OutputLOW(uint8_t index);

#ifdef __cplusplus
}
#endif

#endif
