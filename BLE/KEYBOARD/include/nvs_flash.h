/********************************** (C) COPYRIGHT *******************************
* File Name          : nvs_flash.h
* Author             : tech7
* Version            : V1.0
* Date               : 2023/03/06
* Description        : 
            
*******************************************************************************/

/*********************************************************************
 * INCLUDES
 */

/*********************************************************************
 * CONSTANTS
 */

#ifndef NVS_FLASH_H
#define NVS_FLASH_H
#include "BLED.h"
#include "Led_display.h"
#include "Oled_display.h"
#ifndef SUCCESS
#define SUCCESS	0
#endif

#define LINK_NUM_MAX            2

/*********************************************************************
 * TYPEDEFS
 */

#define USB_VID     0x0C45
#define USB_PID     0xFEFA
#define USB_REV     0x0100

#define  RF_ROLE_ID_INVALD       (0x07)
#define      BLE_RESET               0
#define		USER_MODE_DEF					LED_USER_ROLL
#define		USER_COLOUR_DEF				0x08
#define		USER_GM_INDEX_DEF			0x01
#define		USER_LIGHT_DEF				0x05
#define		USER_SPEED_DEF				0x03
#define		USER_IND_LED_DEF			0x04
#define		OLED_USER_MODE_DEF		OLED_USER_SPECTRUM
#define		OLED_USER_COLOUR_INDEX	0x07
#define		OLED_USER_LIGHT_DEF		0x03
#define		OLED_USER_SPEED_DEF		0x02
#define		BLED_USER_MODE_DEF		BLED_SPECTRUM_MODE
#define		BLED_USER_COLOUR_INDEX	0x07
#define		BLED_USER_LIGHT_DEF		0x03
#define		BLED_USER_SPEED_DEF		0x02


typedef enum
{
    BLE_INDEX_IDEL = 0,
    BLE_INDEX_1,
    BLE_INDEX_2,
    BLE_INDEX_3,
    BLE_INDEX_4,
    BLE_INDEX_5,
    BLE_INDEX_MAX,
}access_ble_idx_t;

//#define MODE_USB            0
//#define MODE_2_4G           1
//#define MODE_BT             2
//
//#define SYS_WIN            0
//#define SYS_MAC            1

#define BLE_BOND_FLAG_1             (1<<0)
#define BLE_BOND_FLAG_2             (1<<1)
#define BLE_BOND_FLAG_3             (1<<2)
#define BLE_BOND_FLAG_4             (1<<3)
#define BLE_BOND_FLAG_5             (1<<4)

typedef struct __PACKED
{
    uint8_t   check_val_A;
    uint8_t   check_val_B;
    uint16_t    con_intval;        //  单位31.25us
    uint16_t    con_timeout;       //  单位31.25us
    uint8_t   led_onoff;
    uint8_t   led_user_mode;
    uint8_t   led_light;
    uint8_t   led_speed;
    uint8_t   led_color_mode;
    uint8_t   f_LEDMoveLeft ;
    uint8_t   rOLED_user_mode;
    uint8_t   rOLED_colour_mode;
    uint8_t   rOLED_LightMode;
    uint8_t   rOLED_SpeedMode;
    uint8_t   f_OLEDMoveLeft;
    uint8_t   BLED_mode;
    uint8_t   BLED_color;
    uint8_t   rBLED_LightMode;
    uint8_t   rBLED_SpeedMode;
    uint8_t   BLED_off;
    uint8_t   colour;
    uint8_t   rDuty;
    uint8_t   gDuty;
    uint8_t   bDuty;    
    uint8_t   f_OLEDStop;
    uint8_t   rOS_mode;
    uint8_t   WHELL_Mode;
    uint8_t   power_save_mode;
    uint8_t   profile;
    uint8_t   ble_idx;
    uint8_t   ble_bond_flag;
    uint8_t   ble_addr_type[5];
    uint8_t   ble_irk_flag[5];
    uint8_t   ble_name_len;
    uint8_t   ble_name_data[22];
    //uint8_t   mac_mode;
    uint8_t   caps_ctrl_mode;
    uint8_t   rf_device_id;
    uint8_t   access_addr[4];
    uint8_t   peer_mac[6];
    uint8_t   usb_vid_pid[4];
    uint8_t   usb_prod_info_len;
    uint8_t   usb_prod_info[31];
    uint8_t   capacitance;
    uint8_t   IAP_FLAG;
    uint8_t   check_sum;
}nvs_flash_info_t;


#define CHECK_VAL_A             0x5A
#define CHECK_VAL_B             0xA5

#define NVS_FLASH_INFO_ADDRESS  0x76000-FLASH_ROM_MAX_SIZE
#define NVS_DFU_FLASH_INFO_ADDRESS  0x75000-FLASH_ROM_MAX_SIZE
/*********************************************************************
 * Global Variables
 */
extern nvs_flash_info_t nvs_flash_info;

#ifndef  bStatus_t
typedef uint8_t                 bStatus_t;
#endif
#ifndef  tmosTaskID
typedef uint8_t                 tmosTaskID;
#endif
#ifndef  tmosEvents
typedef uint16_t                tmosEvents;
#endif
#ifndef  tmosTimer
typedef uint32_t                tmosTimer;
#endif
// Define function type that process event
typedef tmosEvents (*pTaskEventHandlerFn)( tmosTaskID taskID, tmosEvents event );

extern BOOL tmos_memcmp( const void *src1, const void *src2, uint32_t len ); // TRUE - same, FALSE - different
extern void tmos_memcpy( void *dst, const void *src, uint32_t len ); // Generic memory copy.
extern void tmos_memset( void * pDst, uint8_t Value, uint32_t len );
extern bStatus_t tmos_stop_task( tmosTaskID taskID, tmosEvents event );
extern bStatus_t tmos_start_reload_task( tmosTaskID taskID, tmosEvents event, tmosTimer time );
extern tmosTimer tmos_get_task_timer( tmosTaskID taskID, tmosEvents event );
extern BOOL tmos_start_task( tmosTaskID taskID, tmosEvents event, tmosTimer time );
extern bStatus_t tmos_set_event( tmosTaskID taskID, tmosEvents event );
extern tmosTaskID TMOS_ProcessEventRegister( pTaskEventHandlerFn eventCb );

/*********************************************************************
 * FUNCTIONS
 */
void nvs_flash_init(void);
uint32_t Calculate_Table_Checksum(const uint32_t* table, uint32_t size);
void nvs_flash_store(void);

/*********************************************************************
*********************************************************************/

#endif



