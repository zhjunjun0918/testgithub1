/********************************** (C) COPYRIGHT *******************************
* File Name          : manu.h
* Author             : Hikari
* Version            : V1.0
* Date               : 2024/01/18
* Description        : 
*******************************************************************************/

#ifndef __manu_H
#define __manu_H

#ifdef __cplusplus
extern "C"
{
#endif

#define MANU_RESET_EVENT            (1<<0)
#define MANU_RECEIVE_TIMEOUT_EVENT  (1<<1)

#define MANU_LEN_MAX                56
#define MANU_TFT_LEN_MAX            4096

#define MANU_HEAD_INPUT             0x55
#define MANU_HEAD_OUTPUT            0xAA

#define MANU_CMD_START              0x01    // 通知键盘准备设定数据（预留）
#define MANU_CMD_END                0x02
#define MANU_CMD_RESET              0x0F

#define MANU_CMD_R_INFO             0x10
#define MANU_CMD_R_GAMEMODE         0x11
#define MANU_CMD_R_KEY_DEFINE       0x12
#define MANU_CMD_R_LED_EFFECT       0x13
#define MANU_CMD_R_LED_CUSTOM       0x14
#define MANU_CMD_R_MACRO            0x15
#define MANU_CMD_R_KEY_FN_COMBO     0x16
#define MANU_CMD_R_MAG_PRAM         0x17
#define MANU_CMD_R_MAG_DSK          0x18
#define MANU_CMD_R_FN               0x1C
#define MANU_CMD_R_KB_MATRIX_DEF    0x1F

#define MANU_CMD_W_GAMEMODE         0x21
#define MANU_CMD_W_KEY_DEFINE       0x22
#define MANU_CMD_W_LED_EFFECT       0x23
#define MANU_CMD_W_LED_CUSTOM       0x24
#define MANU_CMD_W_MACRO            0x25
#define MANU_CMD_W_KEY_FN_COMBO     0x26
#define MANU_CMD_W_MAG_PRAM         0x27
#define MANU_CMD_W_MAG_DSK          0x28

#define MANU_CMD_ENABLE_KB_CUSTOM   0x30
#define MANU_CMD_DISABLE_KB_CUSTOM  0x31
#define MANU_CMD_W_LED_LINKAGE      0x32
#define MANU_CMD_R_LED_RGB          0x33
#define MANU_CMD_W_TEMP             0x34
#define MANU_RFCMD_W_LED_LINKAGE    0x35
#define MANU_CMD_R_LED_RGB_RF       0x37
#define MANU_CMD_W_TFT_START        0x40
#define MANU_CMD_W_TFT_USER         0x41
#define MANU_CMD_W_TFT_SYNC         0x42
#define MANU_CMD_W_TFT_FLASH_1      0x48
#define MANU_CMD_W_TFT_FLASH_2      0x49
#define MANU_CMD_W_TFT_GIF          0x50

#define MANU_CMD_MAG_STATUS         0x60
#define MANU_CMD_MAG_CAL_START      0x64
#define MANU_CMD_MAG_CAL_END        0x65
#define MANU_CMD_MAG_TEST_START     0x66
#define MANU_CMD_MAG_TEST_END       0x67

#define MANU_CMD_DEVICE_NOTIFY      0xFA
#define MANU_CMD_MAG_CAL_DATA       0xFB


#define MANU_STA_ACK      0x01
#define MANU_STA_NACK     0xFF

typedef struct
{
    uint8_t header;
    uint8_t cmd;
    uint8_t len;
    uint8_t addr_L;
    uint8_t addr_H;
    uint8_t profile;
    uint8_t resv[2];
    uint8_t pData[MANU_LEN_MAX];
}manu_buffer_t;

typedef struct
{
    uint8_t header;
    uint8_t cmd;
    uint8_t status;
}manu_ack_t;


typedef struct
{
    uint8_t header;
    uint8_t cmd;
    uint8_t index_L;
    uint8_t index_H;
    uint8_t len_L;
    uint8_t len_H;
    uint8_t s_index_L;
    uint8_t s_index_H;
    uint8_t pData[MANU_TFT_LEN_MAX];
}manu_TFT_buffer_t;

#define MANU_FLASH_BASE_INFO_SPACE          0x100
#define MANU_FLASH_BASE_INFO_ADDRESS      (0x72000-FLASH_ROM_MAX_SIZE)
#define MANU_FLASH_BASE_INFO_SIZE         64

#define MANU_FLASH_GAME_MODE_SPACE          0x100
#define MANU_FLASH_GAME_MODE_1_ADDRESS      (0x72100-FLASH_ROM_MAX_SIZE)
#define MANU_FLASH_GAME_MODE_2_ADDRESS      (MANU_FLASH_GAME_MODE_1_ADDRESS+MANU_FLASH_GAME_MODE_SPACE)
#define MANU_FLASH_GAME_MODE_3_ADDRESS      (MANU_FLASH_GAME_MODE_2_ADDRESS+MANU_FLASH_GAME_MODE_SPACE)
#define MANU_FLASH_GAME_MODE_4_ADDRESS      (MANU_FLASH_GAME_MODE_3_ADDRESS+MANU_FLASH_GAME_MODE_SPACE)
#define MANU_FLASH_GAME_MODE_SIZE           64

#define MANU_FLASH_KEY_DEFINE_SPACE         0x200
#define MANU_FLASH_KEY_DEFINE_1_ADDRESS     (0x72800-FLASH_ROM_MAX_SIZE)
#define MANU_FLASH_KEY_DEFINE_2_ADDRESS     (MANU_FLASH_KEY_DEFINE_1_ADDRESS+MANU_FLASH_KEY_DEFINE_SPACE)
#define MANU_FLASH_KEY_DEFINE_3_ADDRESS     (MANU_FLASH_KEY_DEFINE_2_ADDRESS+MANU_FLASH_KEY_DEFINE_SPACE)
#define MANU_FLASH_KEY_DEFINE_4_ADDRESS     (MANU_FLASH_KEY_DEFINE_3_ADDRESS+MANU_FLASH_KEY_DEFINE_SPACE)
#define MANU_FLASH_KEY_DEFINE_SIZE          512

#define MANU_FLASH_LED_EFFECT_SPACE         0x100
#define MANU_FLASH_LED_EFFECT_1_ADDRESS     (0x73000-FLASH_ROM_MAX_SIZE)
#define MANU_FLASH_LED_EFFECT_2_ADDRESS     (MANU_FLASH_LED_EFFECT_1_ADDRESS+MANU_FLASH_LED_EFFECT_SPACE)
#define MANU_FLASH_LED_EFFECT_3_ADDRESS     (MANU_FLASH_LED_EFFECT_2_ADDRESS+MANU_FLASH_LED_EFFECT_SPACE)
#define MANU_FLASH_LED_EFFECT_4_ADDRESS     (MANU_FLASH_LED_EFFECT_3_ADDRESS+MANU_FLASH_LED_EFFECT_SPACE)
#define MANU_FLASH_LED_EFFECT_SIZE          16

#define MANU_FLASH_LED_CUSTOM_SPACE         0x200
#define MANU_FLASH_LED_CUSTOM_1_ADDRESS     (0x73800-FLASH_ROM_MAX_SIZE)
#define MANU_FLASH_LED_CUSTOM_2_ADDRESS     (MANU_FLASH_LED_CUSTOM_1_ADDRESS+MANU_FLASH_LED_CUSTOM_SPACE)
#define MANU_FLASH_LED_CUSTOM_3_ADDRESS     (MANU_FLASH_LED_CUSTOM_2_ADDRESS+MANU_FLASH_LED_CUSTOM_SPACE)
#define MANU_FLASH_LED_CUSTOM_4_ADDRESS     (MANU_FLASH_LED_CUSTOM_3_ADDRESS+MANU_FLASH_LED_CUSTOM_SPACE)
#define MANU_FLASH_LED_CUSTOM_SIZE          512

#define MANU_FLASH_MACRO_ADDRESS            (0x74000-FLASH_ROM_MAX_SIZE)
#define MANU_FLASH_MACRO_SIZE               4096

/* FN 层配置空间（总预留 0x1000 / 4096 字节，支持 4 组独立配置）*/
#define MANU_FLASH_FN_LAYER_ADDRESS     (0x71800-FLASH_ROM_MAX_SIZE)  // 起始地址
#define MANU_FLASH_FN_LAYER_SIZE          512         // 每组实际占用 256 字节

/* 灯光录制配置空间*/
#define MANU_FLASH_GM_SPACE         0x100
#define MANU_GM1_ADDRESS     (0x71000-FLASH_ROM_MAX_SIZE)  // 起始地址
#define MANU_GM2_ADDRESS     (MANU_GM1_ADDRESS + MANU_FLASH_GM_SPACE)  // 起始地址
#define MANU_GM3_ADDRESS     (MANU_GM2_ADDRESS + MANU_FLASH_GM_SPACE)  // 起始地址


extern uint8_t baseinfo[MANU_FLASH_BASE_INFO_SIZE];
extern uint8_t gamemode[MANU_FLASH_GAME_MODE_SIZE];
extern uint8_t key_define[MANU_FLASH_KEY_DEFINE_SIZE];
extern uint8_t led_music_data[512];
extern manu_buffer_t manu_buffer;
extern uint8_t RF_CMD;
#define LED_LIGHT_0             0
#define LED_LIGHT_1            1
#define LED_LIGHT_2            2
#define LED_LIGHT_3            3
#define LED_LIGHT_4           4
#define LED_LIGHT_5           5
#define LED_LIGHT_MAX           6

#define LED_SPEED_0            0
#define LED_SPEED_1            1
#define LED_SPEED_2            2
#define LED_SPEED_3            3
#define LED_SPEED_4            4
#define LED_SPEED_5            5
#define LED_SPEED_MAX          6


typedef struct
{
    uint8_t effect_mod;
    uint8_t percent_red;
    uint8_t percent_green;
    uint8_t percent_blue;
    uint8_t set_effect;
    uint8_t resv_5_7[3];
    uint8_t color;
    uint8_t light;
    uint8_t speed;
    uint8_t direction;
    uint8_t resv_12_13[2];
    uint8_t check_L;
    uint8_t check_H;
    uint8_t resv_16_63[48];
}led_effect_t;
extern uint8_t rAPI_OnLineCnt;
extern led_effect_t *led_effect_st;
extern uint8_t led_effect[64];
extern uint8_t led_custom[MANU_FLASH_LED_CUSTOM_SIZE];
extern uint8_t macro[MANU_FLASH_MACRO_SIZE];
extern uint8_t fn_combo[512];
extern uint8_t bAPP_LED_Customize;
extern uint8_t KB_RFLedData[256];
extern uint8_t set_led;

void manu_init(void);
void manu_receive(uint8_t *pData, uint8_t len);
void API_Param_Load(void);
void manu_falsh_write_gamemode(uint8_t *pData);
void manu_falsh_write_key_define(uint8_t *pData);
void manu_falsh_write_led_effect(uint8_t *pData);
void manu_falsh_write_led_custom(uint8_t *pData);
void manu_falsh_write_macro(uint8_t *pData);
void manu_falsh_read_fn_combo(uint8_t *pData);
void manu_falsh_write_fn_combo(uint8_t *pData);
void store_packet(uint8_t *packet_data,uint8_t *data) ;
void write_to_flash(void) ;
void manu_falsh_read_gamemode(uint8_t *pData);
void flush_remaining_data(void) ;
void manu_send(uint8_t *pData, uint16_t len);
void manu_wait_usb_ready(void);
#ifdef __cplusplus
}
#endif

#endif
