/*----------------------------------------------------------------------------
 *     					 KeyCode Setting 
 *----------------------------------------------------------------------------
 * Name:    KB_KeyCode.h
 * Purpose: Keyboard Usage table
 * Version: 
 * Date:	2016/05
 *------------------------------------------------------------------------------*/
#ifndef ___KB_KETCODE_H__
#define ___KB_KETCODE_H__
#include 	"key_code.h"   
#include "CH58x_common.h"

//=============================================================================
//; Standard USB usage codes.
//;=============================================================================


#define KEY_REC	 		        0x00
#define KEY_RESERVED	 		0x00
#define KEY_ERRORROLLOVER		0x01
#define KEY_POSTFAIL			0x02
#define KEY_ERRORUNDEFINED		0x03
#define KEY_A			0x04
#define KEY_B   		0x05
#define KEY_C   		0x06
#define KEY_D   		0x07
#define KEY_E   		0x08	
#define KEY_F   		0x09
#define KEY_G   		0x0a
#define KEY_H  			0x0b
#define KEY_I  			0x0c
#define KEY_J  			0x0d
#define KEY_K   		0x0e
#define KEY_L   		0x0f
#define KEY_M   		0x10
#define KEY_N   		0x11
#define KEY_O 			0x12
#define KEY_P   		0x13	
#define KEY_Q   		0x14
#define KEY_R   		0x15
#define KEY_S   		0x16
#define KEY_T   		0x17
#define KEY_U  			0x18
#define KEY_V   		0x19
#define KEY_W   		0x1a
#define KEY_X  			0x1b
#define KEY_Y   		0x1c
#define KEY_Z   		0x1d
#define KEY_1  			0x1e
#define KEY_2  			0x1f
#define KEY_3  			0x20
#define KEY_4  			0x21
#define KEY_5  			0x22
#define KEY_6   		0x23
#define KEY_7  			0x24
#define KEY_8   		0x25
#define KEY_9  			0x26
#define KEY_0  			0x27	
#define KEY_ENTER  		0x28	
#define KEY_ESCAPE 		0x29
#define KEY_BACKSPACE	0x2a	
#define KEY_TAB     	0x2b
#define KEY_SPACEBAR	0x2c
#define KEY_MIS         0x2d	//; - and _
#define KEY_EQU         0x2e	//; = and +
#define KEY_OQO         0x2f	//; [ and {
#define KEY_EQO        	0x30	//; ] and }
#define KEY_BSL        	0x31	//; \ and |
#define KEY_NUP         0x32	//; Non-US # and ~
#define KEY_COL         0x33	//; ; and :
#define KEY_CC         	0x34	//; ' and "
#define KEY_GAT        	0x35	//; ` and ~
#define KEY_CMA       	0x36	//; , and <
#define KEY_DOT        	0x37	//; . and >
#define KEY_SL         	0x38	//; / and ?
#define KEY_CAPLOCK     0x39
#define KEY_F1          0x3a
#define KEY_F2          0x3b
#define KEY_F3          0x3c	
#define KEY_F4          0x3d
#define KEY_F5          0x3e	
#define KEY_F6          0x3f	
#define KEY_F7         	0x40	
#define KEY_F8          0x41	
#define KEY_F9          0x42	
#define KEY_F10         0x43
#define KEY_F11         0x44
#define KEY_F12        	0x45	
#define KEY_PRINT			 	0x46	
#define KEY_SCROLL		  0x47	
#define KEY_PAUSE       0x48
#define KEY_INSERT      0x49	
#define KEY_HOME       	0x4a
#define KEY_PAGEUP      0x4b
#define KEY_DELETE      0x4c
#define KEY_END        	0x4d	
#define KEY_PAGEDOWN   	0x4e
#define KEY_RIGHT      	0x4f
#define KEY_LEFT       	0x50
#define KEY_DOWN        0x51
#define KEY_UP         	0x52	
#define KEY_NUMLOCK  		0x53
#define KEY_PADNSL      0x54	// keypad /
#define KEY_PADNMU     	0x55	// keypad *
#define KEY_PADNMI     	0x56	//; keypad -
#define KEY_PADNPL     	0x57	//; keypad +
#define KEY_PADENTER    0x58
#define KEY_PAD1       	0x59
#define KEY_PAD2       	0x5a
#define KEY_PAD3        0x5b	
#define KEY_PAD4       	0x5c
#define KEY_PAD5        0x5d	
#define KEY_PAD6        0x5e	
#define KEY_PAD7        0x5f
#define KEY_PAD8       	0x60
#define KEY_PAD9        0x61
#define KEY_PAD0        0x62	
#define KEY_PADDEL      0x63
#define KEY_NBS        	0x64	//; non-US \ AND |
#define KEY_APPLICATION 0x65	
#define KEY_WHEELL      0x66
//;=============================================================================
//; Standard USB usage codes for different languages 
//;=============================================================================
#define KEY_K29			0x31	//;K29
#define KEY_K42			0x32	//;K42
#define KEY_K45			0x64	//;K45
#define KEY_K56			0x87	//;K56
#define KEY_K133		0x88	//;K133
#define KEY_K14			0x89	//;K14
#define KEY_K132		0x8A	//;K132
#define KEY_K131		0x8B	//;K131
#define KEY_K150		0x91	//;K150
#define KEY_K151		0x90	//;K151
#define KEY_K107		0x85	//;K107

#define KEY_WHELL		0x73	//;K107
//;=============================================================================
//; Consumer hot key's Index and its usge code
//;=============================================================================
#define CSMKEY_BASE				0xb0

#define CSMKEY_NTRACK_INDEX   	0xb0    //; (0c b5) scan next track
#define CSMKEY_NTRACK			0xb5
//;-----------------------------------------------------------------------------
#define CSMKEY_PTRACK_INDEX     0xb1    //; (0c b6) scan previous track
#define CSMKEY_PTRACK			0xb6
//;-----------------------------------------------------------------------------
#define CSMKEY_STOP_INDEX   	0xb2    //; (0c b7) stop
#define CSMKEY_STOP				0xb7
//;-----------------------------------------------------------------------------
#define CSMKEY_PLAYPAUSE_INDEX	0xb3   // ; (0c cd) play/pause
#define CSMKEY_PLAYPAUSE	0xcd
//;----------------------------------------------------------------------------
#define CSMKEY_VOLUME_INDEX		0xb4	//; (0c e0) Volume
#define CSMKEY_VOLUME			0xe0
//;-----------------------------------------------------------------------------
#define CSMKEY_MUTE_INDEX 	    0xb5    //; (0c e2) mute
#define CSMKEY_MUTE				0xe2
//;-----------------------------------------------------------------------------
#define CSMKEY_BASS_INDEX       0xb6    //; (0c e3) bass
#define CSMKEY_BASS				0xe3
//;-----------------------------------------------------------------------------
#define CSMKEY_TREBLE_INDEX     0xb7    //; (0c e4) treble
#define CSMKEY_TREBLE			0xe4
//;-----------------------------------------------------------------------------
#define CSMKEY_BASSBOOST_INDEX  0xb8    //; (0c e5) bass boost
#define CSMKEY_BASSBOOST		0xe5
//;-----------------------------------------------------------------------------
#define CSMKEY_VOLINC_INDEX  	0xb9    //; (0c e9) volume increment
#define CSMKEY_VOLINC			0xe9
//;-----------------------------------------------------------------------------
#define CSMKEY_VOLDEC_INDEX 	0xba    //; (0c ea) volume decrement
#define CSMKEY_VOLDEC			0xea
//;-----------------------------------------------------------------------------
#define CSMKEY_BASSINC_INDEX  0xbb    //; (0c 152) bass increment
#define CSMKEY_BASSINC		0x152
//;-----------------------------------------------------------------------------
#define CSMKEY_BASSDEC_INDEX  0xbc    //; (0c 153) bass decrement
#define CSMKEY_BASSDEC		0x153
//-----------------------------------------------------------------------------
#define CSMKEY_TREBLEINC_INDEX  0xbd    //; (0c 154) treble increment
#define CSMKEY_TREBLEINC		0x154
//-----------------------------------------------------------------------------
#define CSMKEY_TREBLEDEC_INDEX  0xbe    //; (0c 155) treble decrement
#define CSMKEY_TREBLEDEC		0x155
#define CSMKEY_MEDIA_INDEX  	0xbe    //; (0c 155) treble decrement
#define CSMKEY_MEDIA			0x183
//-----------------------------------------------------------------------------
#define CSMKEY_ALEMAIL_INDEX  	0xbf    //; (0c 18a) al email reader
#define CSMKEY_ALEMAIL			0x18a
//-----------------------------------------------------------------------------
#define CSMKEY_ACSEARCH_INDEX   0xc0    //; (0c 221) ac search
#define CSMKEY_ACSEARCH			0x221
//;-----------------------------------------------------------------------------
#define CSMKEY_ACHOME_INDEX     0xc1    //; (0c 223) ac home ()
#define CSMKEY_ACHOME			0x223
//;-----------------------------------------------------------------------------
#define CSMKEY_ACBACK_INDEX   	0xc2   // ; (0c 224) ac back
#define CSMKEY_ACBACK			0x224
//;-----------------------------------------------------------------------------
#define CSMKEY_ACFORWARD_INDEX	0xc3    //; (0c 225) ac forward
#define CSMKEY_ACFORWARD		0x225
//;-----------------------------------------------------------------------------
#define CSMKEY_ACSTOP_INDEX 	0xc4    //; (0c 226) ac stop
#define CSMKEY_ACSTOP			0x226
//;-----------------------------------------------------------------------------
#define CSMKEY_ACREFRESH_INDEX	0xc5    //; (0c 227) ac refresh
#define CSMKEY_ACREFRESH		0x227
//;-----------------------------------------------------------------------------
#define CSMKEY_ACBOOKMARK_INDEX 0xc6    //; (0c 22a) ac bookmarks (и?撼谭R)
#define CSMKEY_ACBOOKMARK		0x22a
//;-----------------------------------------------------------------------------
#define CSMKEY_ALCALCULATOR_INDEX	0xc7    //; (0c 192) al calculator 
#define CSMKEY_ALCALCULATOR		0x192
//;-----------------------------------------------------------------------------
#define CSMKEY_ALBROWSER_INDEX	    0xc8    //; (0c 194) al browser 
#define CSMKEY_ALBROWSER		0x194
//-----------------------------------------------------------------------------
#define CSMKEY_ALCONSUMER_INDEX 0xc9    //; (0c 183) al consumer control configuration 
#define CSMKEY_ALCONSUMER		0x183
//-----------------------------------------------------------------------------
#define			CSMKEY_ACOPEN_INDEX				0xca		// (0c 202) ac open
#define			CSMKEY_ACOPEN							0x2A0
/*--------------------------------------------------------------------------*/
#define			CSMKEY_ACCLOSE_INDEX			0xcb	  // (0c 203) ac close
#define			CSMKEY_ACCLOSE						0x203
/*--------------------------------------------------------------------------*/
#define			CSMKEY_ACSAVE_INDEX		  	0xcc	  // (0c 207) ac save
#define			CSMKEY_ACSAVE							0x2A0
/*--------------------------------------------------------------------------*/
#define			CSMKEY_POWER_INDEX		   	0xcd	  // (0c cf) power
#define			CSMKEY_POWER							0xcf
/*--------------------------------------------------------------------------*/
#define			CSMKEY_BRIGHT_INDEX				0xce	  // (0c 6f) screen bright
#define			CSMKEY_BRIGHT							0x6f
/*--------------------------------------------------------------------------*/
#define			CSMKEY_DARKEN_INDEX		  	0xcf	 	// (0c 70) screen darken
#define			CSMKEY_DARKEN		 					0x70

#define			CSMKEY_BASE_END						0xcf // (0c b8) Eject
#define			CSMKEY_DARKEN		 					0x70

//;=============================================================================
//; Modifier key's usage key code.
//;=============================================================================
#define KEY_LEFTCTRL					0xe0	
#define KEY_LEFTSHIFT					0xe1	
#define KEY_LEFTALT						0xe2	
#define KEY_LEFTGUI						0xe3	
#define KEY_RIGHTCTRL					0xe4	
#define KEY_RIGHTSHIFT				0xe5	
#define KEY_RIGHTALT					0xe6	
#define KEY_RIGHTGUI					0xe7

//*******************************************************************
//**可以定义在0x92之后
//*******************************************************************
#define	KEY_LED_MODE6					0x92
#define	KEY_LED_CHAR_OFF					0x93
#define	KEY_LED_OFF						0x9B	
#define	KEY_LOGO_COLOUR_SWITCH	0x9D
#define	KEY_LED_REC1					0x9e

#define	KEY_BT_DEV1						0xa0
#define	KEY_BT_DEV2						0xa1
#define	KEY_BT_DEV3						0xa2
#define	KEY_RF_MODE						0xa3
#define	KEY_PAIR_START				0xa4

//**0xA5-0xCF Reserved
//;=============================================================================
//; System control's temp code. 
//;=============================================================================
#define SYSKEY_POWER	    		0xa8    //; system control POWER 
#define SYSKEY_SLEEP      		0xa9    //; system control SLEEP
#define SYSKEY_WAKEUP 	    	0xaa    //; system control WAKEUP

#define  KEY_WIN_SWITCH     	0xab
#define  KEY_MAC_SWITCH     	0xac
#define	 KEY_ANDROID_SWITCH						0xdc
#define	  KEY_IOS_SWITCH							0xdd
#define	 KEY_BAT_CHK					0xad		//电量查询
//;=============================================================================
//; Special function's temp code.
//;=============================================================================
#define KEY_LOCK							0xAE	//; Win Key Lock 
#define KEY_FN								0xAF	//; Fn key

//=============================================================================
// User LED key's usage key code.
//=============================================================================	 
#define	KEY_LED_SWITCH				0xd0
#define	KEY_LED_BRIGHT				0xd1
#define	KEY_LED_DARK					0xd2
#define	KEY_LED_QUICK					0xd3
#define	KEY_LED_SLOW					0xd4
#define	KEY_LED_COLOUR_SWITCH	0xd5
#define	KEY_LOGO_SWITCH	      0xd6
#define			KEY_WIN_SCRSHOT	  0xd7
#define KEY_RATE              0xd8
#define			KEY_WIN_SPACEBAR					0xd9
#define    KEY_MAC_SCRSHOT    0xda
#define			KEY_SIRI									0xdb
//;=============================================================================
//; Modifier Other usage key code.
//;=============================================================================
#define	KEY_WinLock						0xe8
#define	KEY_RESET							0xe9
#define KEY_6KEY_MODE     		0xf5  //6键位
#define KEY_ALT_ESC         	0xea

#define KEY_8K_MOUSE					0xf0
#define	KEY_RECORD						0xf1
#define	KEY_LED_LEFT					0xf2
#define	KEY_LED_DIR						0xf3
#define	KEY_LED_RIGHT					0xf4
	
//#define	KEY_WASD						0xf7
//#define	KEY_W_UP						0xf8
//#define	KEY_A_LEFT						0xf9
//#define	KEY_S_DOWN						0xfa
//#define	KEY_D_RIGHT						0xfb
//#define	KEY_UP_W						0xfc
#define	KEY_LEFT_A						0xfd
#define KEY_BAT_CHECK     		0xfe
#define	KEY_RIGHT_D						0xff


#define     KEY_SHIFT_CTRL            0xe6
#define			KEY_MACRO_PLAY						0xe7
#define			KEY_COLOUR_CHANGE					0xe8
#define     KEY_WIN_H			         		0xf7
#define     KEY_CTRL_UP               0xea
#define     KEY_WIN_E                 0xeb
#define     KEY_WIN_Q				          0xec
#define    KEY_ALT_TAB  0xed
#define      KEY_WIN_TAB  0xee

#define			KEY_OLED_SWITCH							        0xf7
#define			KEY_OLED_COLOUR_SWITCH							0xf8
#define			KEY_OLED_BRIGHT_SWITCH							0xf9
#define			KEY_OLED_SPEED_SWITCH							0xfa
#define         KEY_BLED_SWITCH                                	0xfb
//row0
#define			KEY_API_REC					125
#define			KEY_API_ESCAPE			0
#define			KEY_API_F1					1
#define			KEY_API_F2					2
#define			KEY_API_F3					3
#define			KEY_API_F4					4
#define			KEY_API_F5					5
#define			KEY_API_F6					6
#define			KEY_API_F7					7
#define			KEY_API_F8					8
#define			KEY_API_F9					9
#define			KEY_API_F10					10
#define			KEY_API_F11					11
#define			KEY_API_F12					12
#define			KEY_API_VOLINC			13
#define			KEY_API_VOLDEC			14
#define			KEY_API_MUTE				15

//row1
#define			KEY_API_GAT					16		//`~
#define			KEY_API_1						17
#define			KEY_API_2						18
#define			KEY_API_3						19
#define			KEY_API_4						20
#define			KEY_API_5						21
#define			KEY_API_6						22
#define			KEY_API_7						23
#define			KEY_API_8						24
#define			KEY_API_9						25
#define			KEY_API_0						26
#define			KEY_API_MIS					27
#define			KEY_API_EQU					28
#define			KEY_API_NUMLOCK			29
#define			KEY_API_PADNSL			30
#define			KEY_API_PADNMU			31
//row2
#define			KEY_API_TAB					32
#define			KEY_API_Q						33
#define			KEY_API_W						34
#define			KEY_API_E						35
#define			KEY_API_R						36
#define			KEY_API_T						37
#define			KEY_API_Y						38
#define			KEY_API_U						39
#define			KEY_API_I						40
#define			KEY_API_O						41
#define			KEY_API_P						42
#define			KEY_API_OQO					43
#define			KEY_API_EQO					44
#define			KEY_API_PAD7				45
#define			KEY_API_PAD8				46
#define			KEY_API_PAD9				47
//row3
#define			KEY_API_CAPLOCK			48
#define			KEY_API_A						49
#define			KEY_API_S						50
#define			KEY_API_D						51
#define			KEY_API_F						52
#define			KEY_API_G						53
#define			KEY_API_H						54
#define			KEY_API_J						55
#define			KEY_API_K						56
#define			KEY_API_L						57
#define			KEY_API_COL					58
#define			KEY_API_CC					59
#define			KEY_API_BSL					60
#define			KEY_API_PAD4				61
#define			KEY_API_PAD5				62
#define			KEY_API_PAD6				63
//row4
#define			KEY_API_LEFTSHIFT		64
#define			KEY_API_Z						65
#define			KEY_API_X						66
#define			KEY_API_C						67
#define			KEY_API_V						68
#define			KEY_API_B						69
#define			KEY_API_N						70
#define			KEY_API_M						71
#define			KEY_API_CMA					72
#define			KEY_API_DOT					73
#define			KEY_API_SL					74
#define			KEY_API_RIGHTSHIFT	75
#define			KEY_API_ENTER				76
#define			KEY_API_PAD1				77
#define			KEY_API_PAD2				78
#define			KEY_API_PAD3				79
//row5
#define			KEY_API_LEFTCTRL		80
#define			KEY_API_LEFTGUI			81
#define			KEY_API_LEFTALT			82
#define			KEY_API_SPACEBAR		83
#define			KEY_API_RIGHTALT		84
#define			KEY_API_FN					85
#define			KEY_API_APPLICATION	86
#define			KEY_API_RIGHTCTRL		87
#define			KEY_API_LEFT				88
#define			KEY_API_DOWN				89
#define			KEY_API_UP					90
#define			KEY_API_RIGHT				91
#define			KEY_API_BACKSPACE		92
#define			KEY_API_PAD0				93
#define			KEY_API_PADDEL			94
#define			KEY_API_PADENTER		95
//row6
#define			KEY_API_CAL					96
#define			KEY_API_K42					97			
#define			KEY_API_K45					98		
#define			KEY_API_PRINT				99
#define			KEY_API_SCROLL			100
#define			KEY_API_RIGHTGUI		101
#define			KEY_API_PAUSE				102
#define			KEY_API_INSERT			103
#define			KEY_API_HOME				104
#define			KEY_API_PAGEUP			105
#define			KEY_API_DELETE			106
#define			KEY_API_END					107
#define			KEY_API_PAGEDOWN		108
#define			KEY_API_PADNMI			109
#define			KEY_API_PADNPL			110

#define			KEY_API_K107				112			//K107
#define			KEY_API_K56					113			//K56	
#define			KEY_API_K14					114			//K14	
#define			KEY_API_K133				115			//K133
#define			KEY_API_K132				116			//K132
#define			KEY_API_K131				117			//K131
#define			KEY_API_K151				118			//K151
#define			KEY_API_K150				119			//K150

/****************************************************************************
; Standard USB usage codes for different languages 
****************************************************************************/
#define			KEY_API_K29				KEY_API_BSL			//K29
/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
;++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

#define		COL0_STATUS			(GPIOA_ReadPortPin(KEY_C_0))  
#define		COL1_STATUS			(GPIOA_ReadPortPin(KEY_C_1))
#define		COL2_STATUS			(GPIOA_ReadPortPin(KEY_C_2))
#define		COL3_STATUS			(GPIOB_ReadPortPin(KEY_C_3))
#define		COL4_STATUS			(GPIOB_ReadPortPin(KEY_C_4))
#define		COL5_STATUS			(GPIOB_ReadPortPin(KEY_C_5))
#define		COL6_STATUS			(GPIOB_ReadPortPin(KEY_C_6))
#define		COL7_STATUS			(GPIOB_ReadPortPin(KEY_C_7))
#define		COL8_STATUS			(GPIOB_ReadPortPin(KEY_C_8))
#define		COL9_STATUS			(GPIOB_ReadPortPin(KEY_C_9))
#define		COL10_STATUS		    (GPIOB_ReadPortPin(KEY_C_10))
#define		COL11_STATUS		    (GPIOB_ReadPortPin(KEY_C_11))
#define		COL12_STATUS		    (GPIOB_ReadPortPin(KEY_C_12))
#define		COL13_STATUS		    (GPIOB_ReadPortPin(KEY_C_13))
#define		COL14_STATUS		    (GPIOB_ReadPortPin(KEY_C_14))
#define		COL15_STATUS		    (GPIOB_ReadPortPin(KEY_C_15))
#define		COL16_STATUS		    (GPIOB_ReadPortPin(KEY_C_16))

#define  ROW0_OUT_HIGH      (GPIOA_SetBits(KEY_R_0))  
#define  ROW1_OUT_HIGH      (GPIOA_SetBits(KEY_R_1))
#define  ROW2_OUT_HIGH      (GPIOA_SetBits(KEY_R_2)) 
#define  ROW3_OUT_HIGH      (GPIOA_SetBits(KEY_R_3)) 
#define  ROW4_OUT_HIGH     	(GPIOA_SetBits(KEY_R_4))  
#define  ROW5_OUT_HIGH      (GPIOA_SetBits(KEY_R_5)) 
#define  ROW6_OUT_HIGH      (GPIOA_SetBits(KEY_R_6)) 

#define  ROW0_OUT_LOW      (GPIOA_ResetBits(KEY_R_0))  
#define  ROW1_OUT_LOW      (GPIOA_ResetBits(KEY_R_1))
#define  ROW2_OUT_LOW      (GPIOA_ResetBits(KEY_R_2)) 
#define  ROW3_OUT_LOW      (GPIOA_ResetBits(KEY_R_3)) 
#define  ROW4_OUT_LOW     	(GPIOA_ResetBits(KEY_R_4))  
#define  ROW5_OUT_LOW      (GPIOA_ResetBits(KEY_R_5)) 
#define  ROW6_OUT_LOW      (GPIOA_ResetBits(KEY_R_6)) 

enum EPn_RETURN_VALUE
{
	EPn_RETURN_ACK_OK = 0,
	EPn_RETURN_ACK_BUSY = 1,
	EPn_RETURN_DISABLE = 2,
	EPn_RETURN_STALL = 3,
	EPn_RETURN_NOT_SUPPORT = 4,
	EPn_RETURN_OVER_MAX_SIZE = 5
};
extern uint8_t rKeyCol_NO;
#define CONSUMER_TABLELENGTH	32
#define		KB_TABLE_COLUMN_SIZE		17
#define		KB_TABLE_ROW_SIZE				7
#define			KEY_DEBOUNCE				3
extern uint8_t bmKeyScanTimer;
extern uint32_t bufKB_InMap[KB_TABLE_COLUMN_SIZE];
void KB_ConvertUsage(void);
void KB_Scan(void);
void All_Col_SetOutput(void);
void All_Col_Set_Low(void);
void All_Col_Set_High(void);
void fnKB_OneCol_OutHigh(void);
uint32_t KB_GetColStatus(void);
void fnKB_BufferUsbKey(void);
void Update_UsageBuf(void);
void process_key_events(uint8_t *key_data_scan_new, uint8_t *key_data_scan_old) ;
extern const uint8_t Mask_Table[8];
extern const uint16_t Keyboard_USB_Consumer_Table[CONSUMER_TABLELENGTH];
extern const uint8_t Keyboard_USB_ANDR_Custom_Table1[][2];
extern const uint8_t keyboard_api_pos_tab[168] ;
extern const uint8_t Keyboard_USB_MAC_Custom_Table1[][2];
extern const uint8_t Keyboard_USB_WIN_Custom_Table1[][2];
extern const uint8_t keyboard_usage_tab[168]; 
extern uint8_t bmKBMakeFlag;
extern uint8_t key_index;
extern uint8_t bmFnMakeFlag; 
extern uint8_t nKB_CR_Code;
extern const uint8_t key_api_tab[][2] ;
extern const uint16_t key_api_table_size;
extern const uint16_t Keyboard_USB_COMB_TableSize;
extern const uint32_t API_KEY1_TAB[128]; //512 Bytes 8 Pages
extern const uint32_t API_KEY_RESET_TAB[128] ;//576 Bytes 9 Pages
extern const uint32_t API_FN_KEY_TAB[128] ;//576 Bytes 9 Pages
extern const uint32_t API_FN_RESET_TAB[128] ; //576 Bytes 9 Pages
extern const uint8_t API_GM1_RESET_TAB[64] ;
extern const uint8_t USER_GM1_ROM_TAB_RESET[0x100];
extern const uint8_t USER_GM2_ROM_TAB_RESET[0x100];
extern const uint8_t USER_GM3_ROM_TAB_RESET[0x100];
//win系统下 F区多媒体
extern const uint32_t WinFn_Buf[12] ; 
//Mac系统下 F区多媒体
extern const uint32_t MacFn_Buf[12] ; 
//安卓系统系统下 F区多媒体
extern const uint32_t AndFn_Buf[12] ;
//IOS系统下 F区多媒体
extern const uint32_t IosFn_Buf[12]  ;

#endif
