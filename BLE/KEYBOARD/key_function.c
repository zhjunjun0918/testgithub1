
#include <keyscan.h>
#include "CH58x_common.h"
#include "nvs_flash.h"
#include "keyboard.h"
#include "EC10.h"
#include "IC5283.h"
#include "ch58x_drv_ledc.h"
#include "access.h"
#include "app.h"
#include "keydefine.h"
#include "RF.h"
#include 	"key_code.h"
#include <keyscan.h>
#include "keyboard.h"
#include "usb.h"
#include "Led_code.h"
#include "Led_display.h"
#include "BLED.h"
#include "manu.h"
#include "key_function.h"
#include "HAL.h"
void rf_send(void);
static uint8_t CNT =0;
uint32_t rHoldKey_Status;
uint8_t f_Param_Save;
uint8_t f_Bat_Check;
uint8_t bufKB_SocdBuf[128];				//SOCD功能,开启后最多只能存在一个按键
uint8_t KB_CB_CodeBuf[3];
uint16_t KB_CB_ReleaseCnt;
uint8_t	KB_CB_MakeCnt;
uint8_t f_KB_CBMake;
uint8_t MT_ENTER;
uint8_t win_lock;
uint8_t rLED_userTemp   = LED_USER_ROLL;
uint8_t rLED_colourTemp = LED_MulColour_MODE;
#define KB_BREAK_BUFSIZE	128
uint16_t bufKB_MTDelay[128];								//每个按键的MT计时
uint8_t bufKB_MTBreakBuf[KB_BREAK_BUFSIZE] = {0};								//需要松开的按键
uint8_t * p_KB_MTRelease = bufKB_MTBreakBuf;							//指针释放MT按键
uint8_t key_temp[4];
uint8_t f_SaveParam;
uint8_t SYS_flag = 1;
uint8_t SYS_WIN_FLAG,SYS_MAC_FLAG,SYS_ARDN_FLAG;
uint8_t KB_marcoApiIndex;
// uint8_t   led_onoff;
__HIGH_CODE
void KB_MakeFunction(void)
{
    uint8_t Key_ApiCode = keyboard_api_pos_tab[key_index];
    
    uintptr_t api_ptr;  // 通用指针存储变量
    uint32_t FnCode;
    static uint8_t s_KBFNChangeBuf[20] = {0};            
	static uint8_t s_KBTopChangeBuf[20] = {0}; 
	          
    if((bmFnMakeFlag || (s_KBFNChangeBuf[col_index]&Mask_Table[row_index]) != 0) && (s_KBTopChangeBuf[col_index]&Mask_Table[row_index]) == 0 )
    {
        // if(rOS_mode == OS_WIN)
        {
            api_ptr = MANU_FLASH_FN_LAYER_ADDRESS; //API_FN_KEY_TAB[Key_ApiCode];
        }    
		if(bmKBMakeFlag)
        {
            s_KBFNChangeBuf[col_index] |= Mask_Table[row_index];
        }
        else
        {
            s_KBFNChangeBuf[col_index] &= ~Mask_Table[row_index];
        }
    }
    else
    {
        // if(rOS_mode == OS_WIN)
        {
            api_ptr = MANU_FLASH_KEY_DEFINE_1_ADDRESS; 
        }
		if(bmKBMakeFlag)
        {
            s_KBTopChangeBuf[col_index] |= Mask_Table[row_index];
        }
        else
        {
            s_KBTopChangeBuf[col_index] &= ~Mask_Table[row_index];
        }

    }

    EEPROM_READ(api_ptr+ (Key_ApiCode << 2), key_temp, sizeof(key_temp));
	if(Key_ApiCode >= KEY_API_F1 && Key_ApiCode<= KEY_API_F12)
	{
		if(nvs_flash_info.rOS_mode == SYS_WIN && api_ptr == MANU_FLASH_FN_LAYER_ADDRESS)
		{
			nKB_CR_Code = 0;
			memcpy(key_temp,&WinFn_Buf[Key_ApiCode - KEY_API_F1],4);
		}
		else if(nvs_flash_info.rOS_mode == SYS_MAC && api_ptr == MANU_FLASH_KEY_DEFINE_1_ADDRESS)
		{
			nKB_CR_Code = 0;
			memcpy(key_temp,&MacFn_Buf[Key_ApiCode - KEY_API_F1],4);
		}
		else if(nvs_flash_info.rOS_mode == SYS_ANDR && api_ptr == MANU_FLASH_FN_LAYER_ADDRESS)
		{
			nKB_CR_Code = 0;
			memcpy(key_temp,&AndFn_Buf[Key_ApiCode - KEY_API_F1],4);
		}
	}

	switch(key_temp[0])
	{
		case 1:
			bmSendMouseFlag = 1;
	 		if(key_temp[1] == 0x01)
	 		{
	 			key_temp[2] &= 0x1F;
	 			if(bmKBMakeFlag)
	 				bufKB_Mouse[1] |= key_temp[2];
	 			else
	 				bufKB_Mouse[1] &= ~key_temp[2];
	 		}
	 		else if(key_temp[1] == 0x03)
	 		{
	 			if(bmKBMakeFlag)
	 				bufKB_Mouse[4] = key_temp[2];
	 			else    
	 				bufKB_Mouse[4] &= ~key_temp[2];
	 		}
	 		nKB_CR_Code = 0;
			break;
        case 2:
			if(key_temp[2] == 0)
			{
				if(key_temp[1] == 0x01)
					nKB_CR_Code = KEY_LEFTCTRL;
				else if(key_temp[1] == 0x02)
					nKB_CR_Code = KEY_LEFTSHIFT;
				else if(key_temp[1] == 0x04)
					nKB_CR_Code = KEY_LEFTALT;
				else if(key_temp[1] == 0x08)
					nKB_CR_Code = KEY_LEFTGUI;
				else if(key_temp[1] == 0x10)
					nKB_CR_Code = KEY_RIGHTCTRL;
				else if(key_temp[1] == 0x20)
					nKB_CR_Code = KEY_RIGHTSHIFT;
				else if(key_temp[1] == 0x40)
					nKB_CR_Code = KEY_RIGHTALT;
				else if(key_temp[1] == 0x80)
					nKB_CR_Code = KEY_RIGHTGUI;
			}
			else
			{
				// bufKB_Usage[0] |= key_temp[1];	
				nKB_CR_Code = key_temp[2];							
			}
			break;
        case 3:
			if(f_RecordLED)
				break;
			bufKB_Consumer[1] = 0;
			bufKB_Consumer[2] = 0;	
			if(bmKBMakeFlag)
			{
				bufKB_Consumer[1] = key_temp[1];
				bufKB_Consumer[2] = key_temp[2];			
			}
            trans_send_data(bufKB_Consumer, 3);
			nKB_CR_Code = 0;
			break;
        case 6:
			nKB_CR_Code = 0;	
			if(bmKBMakeFlag)	
			{
				if(f_MacroPlay != 0)
				{
					KB_API_MacroRelease();
					if(rMacro_mode == 2)
					{
						/*再次按下停止播放*/	
						f_MacroPlay = 0;
						return;
					}
				}
				rMacro_NO = key_temp[1];
				rMacro_mode = key_temp[2];
				rMacro_RepeatTime[0] = 0;
				rMacro_RepeatTime[1] = key_temp[3];
				rMacro_AddrIndex = 0;
				rMacor_StartAddr = BUILD_UINT32(macro[rMacro_NO*4],macro[rMacro_NO*4+1],macro[rMacro_NO*4+2],macro[rMacro_NO*4+3]);
				KB_marcoApiIndex = Key_ApiCode;
				f_MacroPlay = 1;
				rMacro_DelayCnt[0] = 0;
				rMacro_DelayCnt[1] = 1;
				rMacro_num[0] = 0;
				rMacro_num[1] = (macro[rMacor_StartAddr]|(macro[rMacor_StartAddr+1]<<8))/2 ;
			}
			break;
		/*******Multi-Key Tap***********************************************/
		case 7:
			nKB_CR_Code = 0;
			if(bmKBMakeFlag)
			{
					if(KB_CB_CodeBuf[0] != 0 && KB_CB_CodeBuf[0] != key_temp[1] && KB_CB_CodeBuf[0] != key_temp[2])
					{
							nKB_CR_Code = KB_CB_CodeBuf[0];
							bmKBMakeFlag = 0;
							Update_UsageBuf();
					}
					if(KB_CB_CodeBuf[1] != 0  && KB_CB_CodeBuf[1] != key_temp[1] && KB_CB_CodeBuf[1] != key_temp[2])
					{
							nKB_CR_Code = KB_CB_CodeBuf[1];
							bmKBMakeFlag = 0;
							Update_UsageBuf();
					}
					KB_CB_CodeBuf[0] = key_temp[1];
					KB_CB_CodeBuf[1] = key_temp[2];
					KB_CB_CodeBuf[2] = key_temp[3];
					f_KB_CBMake = 1;
					KB_CB_ReleaseCnt = 0;
					KB_CB_MakeCnt = DEF_CB_MAKECNT;
			}
			else
			{
					nKB_CR_Code =  key_temp[3];
					bmKBMakeFlag = 0;
					f_KB_CBMake = 0;
					Update_UsageBuf();
					KB_CB_SetRelease();
			}
			
			break;
		case 9:
			nKB_CR_Code = 0;
			KB_MT_Check(Key_ApiCode,key_temp);
			break;
		case 10:
			nKB_CR_Code = 0;
			KB_TGL_Check(Key_ApiCode,key_temp);
			break;
        case 11:
			KB_SOCD_Check(key_temp);
			nKB_CR_Code = 0;
			break;
        case 0x0D:
            nKB_CR_Code = 0;
            FnCode = key_temp[3]+(key_temp[2]<<8)+(key_temp[1]<<16);
            KB_FnFunction(FnCode);
            break;
        case 0:
            nKB_CR_Code = keyboard_usage_tab[key_index];            //空白按键
		default:
			break;
		
	}
    if(nKB_CR_Code != 0)
    {
		
		if(nKB_CR_Code == KEY_WHELL)
		{
			if(bmKBMakeFlag)
			{
				rLKey_Cnt = LKEY_RESET_CNT;
				rHoldKey_Status |= 0x02;
			}	
			else if(rLKey_Cnt != 0)	
			{
				rLKey_Cnt = 0;
				// rHoldKey_Status &= ~0x02;
				// if(nKB_CR_Code == KEY_WHELL)
				// {	
					if((led_mode != LED_PWR_MODE)&&(led_mode != LED_RESET_MODE))
					{
						if(nvs_flash_info.WHELL_Mode == 1)
						{
							nKB_CR_Code = 0;	
							nvs_flash_info.led_user_mode ++;	
							if(led_mode == LED_GIF_MODE)
							{
								nvs_flash_info.led_user_mode = rLED_userTemp;
								nvs_flash_info.led_color_mode = rLED_colourTemp;
							}			
							nvs_flash_info.led_light = USER_LIGHT_DEF;
							nvs_flash_info.led_speed = USER_SPEED_DEF;
							LED_Light_Update();
							f_LED_speed_update = 1;
							if(nvs_flash_info.led_user_mode > LED_USER_NUM)
								nvs_flash_info.led_user_mode = 0;
							LED_colour_init_switch();
							LED_user_mode_switch();
							nvs_flash_store();		
						}
						else
						{
							bmSendConsumerFlag = 1;
							bufKB_Consumer[1] = CSMKEY_MUTE&0xFF;
							bufKB_Consumer[2] = (CSMKEY_MUTE>>8)&0xFF;			
						}
					}
					else
					{
						if(nvs_flash_info.WHELL_Mode == 0)
						{
							bmSendConsumerFlag = 1;
							bufKB_Consumer[1] = 0x00;
							bufKB_Consumer[2] = 0x00;				
						}
					}
						
				// }
			}		
			else
			{
				rLKey_Cnt = 0;		
				rHoldKey_Status &= ~0x02;	
			}
		}
		// if(nKB_CR_Code == KEY_WHELL)
		// 	{	
		// 		if(bmKBMakeFlag &&(led_mode != LED_PWR_MODE)&&(led_mode != LED_RESET_MODE))
		// 		{
		// 			if(nvs_flash_info.WHELL_Mode == 1)
		// 			{
		// 				nKB_CR_Code = 0;	
		// 				nvs_flash_info.led_user_mode ++;	
		// 				if(led_mode == LED_GIF_MODE)
		// 				{
		// 					nvs_flash_info.led_user_mode = rLED_userTemp;
		// 					nvs_flash_info.led_color_mode = rLED_colourTemp;
		// 				}			
		// 				nvs_flash_info.led_light = USER_LIGHT_DEF;
		// 				nvs_flash_info.led_speed = USER_SPEED_DEF;
        // 				LED_Light_Update();
		// 				f_LED_speed_update = 1;
		// 				if(nvs_flash_info.led_user_mode > LED_USER_NUM)
		// 					nvs_flash_info.led_user_mode = 0;
		// 				LED_colour_init_switch();
		// 				LED_user_mode_switch();
		// 				nvs_flash_store();		
		// 			}
		// 			else
		// 			{
		// 				bmSendConsumerFlag = 1;
		// 				bufKB_Consumer[1] = CSMKEY_MUTE&0xFF;
		// 				bufKB_Consumer[2] = (CSMKEY_MUTE>>8)&0xFF;			
		// 			}
		// 		}
		// 		else
		// 		{
		// 			if(nvs_flash_info.WHELL_Mode == 0)
		// 			{
		// 				bmSendConsumerFlag = 1;
		// 				bufKB_Consumer[1] = 0x00;
		// 				bufKB_Consumer[2] = 0x00;				
		// 			}
		// 		}
				
		// 	}
		KB_SpecialKey();
		if(nKB_CR_Code != 0)
        	Update_UsageBuf();
    }
   
}
__HIGH_CODE
void KB_FnFunction(uint32_t FnCode)
{
    switch(FnCode)
    {
        case KB_RESET:          KEY_RESET_FUNC(); break;   
        case KB_BT_DEV1:        KEY_BTDEV1_FUNC(); break;         
        case KB_BT_DEV2:        KEY_BTDEV2_FUNC();break;
        case KB_BT_DEV3:        KEY_BTDEV3_FUNC();break;
        case KB_RF_DEV:         KEY_RFMODE_FUNC();break;
        case KB_BAT_CHECK:      KEY_Bat_Check();break;
        case KB_WIN_SWITCH:     KEY_WinSwitch_FUNC();break;
        case KB_MAC_SWITCH:     KEY_MacSwitch_FUNC(); break;
	    case KB_ANDROID_SWITCH: KEY_AndroidSwitch_FUNC(); break;				
        case KB_LED_SWITCH:     KEY_LedSwitch_FUNC();break;
        case KB_LED_COLOUR:     KEY_LedColou_FUNC();break;
        case KB_LED_BRIGHT:     KEY_LedBright_FUNC();break;
        case KB_LED_DARK:       KEY_LedDark_FUNC(); break;
        case KB_LED_QUICK:      KEY_LedQuick_FUNC(); break;
        case KB_LED_SLOW:       KEY_LedSlow_FUNC(); break;
        case KB_LED_OFF:        KEY_LedOff_FUNC();break;
        case KB_WIN_E:          KEY_WinE_FUNC();break;
        case KB_WIN_TAB:        KEY_WinTab_FUNC();break;
        case KB_WIN_H:          KEY_WinH_FUNC();break;
        case KB_WIN_LOCK:       KEY_WinLock_FUNC();break;
		case KEY_ALEDSWITCH:	KEY_OledSwitch_FUNC(); break;		
    	case KEY_ALEDCOLOUR:    KEY_OledColor_FUNC();break;
		case KB_LEDBOXSWITCH:	KEY_OledSwitch_FUNC(); break;	
       	case KEY_LEDDIR:        KEY_LedDir_FUNC();break;
		case KB_LED_GIF:        KEY_LedGif_FUNC();break;
		case KB_BLEDOFF:		KEY_LOGO_OFF();break;
		case KEY_ALEDBRIGHT:    KEY_OLedBright_FUNC();break;    //侧灯亮度
    	case KEY_ALEDSPEED:	   KEY_OLedQuick_FUNC(); break;    //侧灯速度
		case KEY_OLEDSWITCH:	KEY_BledSwitch_FUNC(); break;		
    	case KEY_OLEDCOLOUR:    KEY_BledColor_FUNC();break;
		case KEY_OLEDSPEED:	KEY_BledSpeed_FUNC(); break;		
    	case KB_OLEDBRIGHT:    KEY_BledBright_FUNC();break;
		case KB_ALEDdir:KEY_OLeddir_FUNC();break;
		case KEY_CTRLUP:KEY_CTRLUP_FUNC();break;
		case KB_LEDREC1:		KEY_RECMODESWITCH_FUNC(1);break;                          //自定义灯光3
		case KB_LEDREC2:		KEY_RECMODESWITCH_FUNC(2);break;                          //自定义灯光3
		case KB_LEDREC3:		KEY_RECMODESWITCH_FUNC(3);break;                          //自定义灯光3
		case KB_LEDREC:			KEY_LEDREC();break;      
		// case KB_LEDBOXOFF:    KEY_OLEDOFF_FUNC();break;
		case KEY_WHEELMODE:     KEY_WHEELMODE_FUNC();break;
        default:break;
    }
}

// //驱动设置按键时进行一次判断
// void KB_SetApiReset(uint8_t * ApiData)
// {
// 	uint8_t i;
// 	uint8_t length = ApiData[2];
// 	uint32_t addr_temp;
// 	if(ApiData[1] == 0x22)
// 	{
// 		addr_temp = API_KEY_RESET_ADDR + ApiData[3] + (ApiData[4]<<8);	
// 	}
// 	else if(ApiData [1] == 0x26)
// 	{
// 		addr_temp = API_FN_RESET_ADDR + ApiData[3] + (ApiData[4]<<8);	
// 	}


// 	for(i = 0;i<length;i+=4)
// 	{
// 		if(ApiData[i+8] == 0 && ApiData[i+8+1] == 0  && ApiData[i+8+2] == 0 && ApiData[i+8+3] == 0)
// 		{
// 			memcpy(&ApiData[i+8],(uint8_t *)(addr_temp+i),4);
// 		}
// 	}
// }
//特殊按键
__HIGH_CODE
void KB_SpecialKey(void)
{
	uint8_t Key_ApiCode = keyboard_api_pos_tab[key_index];
	static uint8_t f_KeyA,f_KeyB;
    if(nKB_CR_Code == KEY_FN)
    {
		bmFnMakeFlag = 0;
		if(bmKBMakeFlag == 1)
		{
			bmFnMakeFlag = 1;
		}
		else
		{
			f_Bat_Check = 0;
			AllKey_Release();			
		}
		nKB_CR_Code = 0;
    }
    if(nKB_CR_Code == KEY_WinLock)
	{
		nKB_CR_Code = 0;
		if((bmKBMakeFlag)&&(nvs_flash_info.rOS_mode == SYS_WIN))
		{
			if(win_lock)
				win_lock = 0;
			else
				win_lock = 1;	
			// nvs_flash_store();			
		}
		
	}
	else if(Key_ApiCode == KEY_API_RIGHTALT)					//WIN系统互换
	{
		if(nKB_CR_Code == KEY_RIGHTALT && ( nvs_flash_info.rOS_mode == SYS_MAC))
		{
			nKB_CR_Code = KEY_RIGHTGUI;
		}
	}
	else if(Key_ApiCode == KEY_API_RIGHTGUI)
	{
		if(nKB_CR_Code == KEY_RIGHTGUI && (nvs_flash_info.rOS_mode == SYS_MAC))
		{
			nKB_CR_Code = KEY_RIGHTALT;
		}
	}
	else if(Key_ApiCode == KEY_API_RIGHTCTRL)
	{
		if(nKB_CR_Code == KEY_RIGHTCTRL && (nvs_flash_info.rOS_mode == SYS_MAC))
		{
			nKB_CR_Code = KEY_RIGHTALT;
		}
	}
	else if(Key_ApiCode == KEY_API_LEFTALT)
	{
		if(nKB_CR_Code == KEY_LEFTALT && (nvs_flash_info.rOS_mode == SYS_MAC))
		{
			nKB_CR_Code = KEY_LEFTGUI;
		}
	}
	else if(Key_ApiCode == KEY_API_LEFTGUI)
	{
		if(nKB_CR_Code == KEY_LEFTGUI && (nvs_flash_info.rOS_mode == SYS_MAC))
		{
			nKB_CR_Code = KEY_LEFTALT;
		}
	}
	if((win_lock && rOS_mode == SYS_WIN)&&(nKB_CR_Code == KEY_LEFTGUI || nKB_CR_Code == KEY_RIGHTGUI || nKB_CR_Code == KEY_APPLICATION))
	{
		nKB_CR_Code = 0;
	}
}

void KEY_RESET_FUNC(void)
{
	if(bmKBMakeFlag)
	{
		rLKey_Cnt = LKEY_RESET_CNT;
		rHoldKey_Status |= 0x01;
	}				
	else
	{
		rLKey_Cnt = 0;		
		rHoldKey_Status &= ~0x01;	
	}
	
}

void KEY_BTDEV1_FUNC(void)
{
	if(work_mode == MODE_BLE)
	{
		if(bmKBMakeFlag)
		{		
			rLKey_Cnt = LKEY_PAIR_CNT;
			if(nvs_flash_info.led_onoff && work_mode == MODE_BT && power_save_mode )
			{
				if(access_state.ble_idx != BLE_INDEX_1)
					peripheral_exit_power_save();
			}
			if(access_state.ble_idx != BLE_INDEX_1)
				access_ctl_process(CTL_MODE_BLE_1);
			rHoldKey_Status |= 0x08;
		}			
		else
		{
			rHoldKey_Status &= ~0x08;
			rLKey_Cnt = 0;
		}
	}
}

void KEY_BTDEV2_FUNC(void)
{
	if(work_mode == MODE_BLE)
	{
		if(bmKBMakeFlag)
		{		
			rLKey_Cnt = LKEY_PAIR_CNT;
			if(nvs_flash_info.led_onoff && work_mode == MODE_BT&& power_save_mode)
			{
				if(access_state.ble_idx != BLE_INDEX_2)
					peripheral_exit_power_save();
			}
			if(access_state.ble_idx != BLE_INDEX_2)
				access_ctl_process(CTL_MODE_BLE_2);
			rHoldKey_Status |= 0x10;
		}			
		else
		{
			rHoldKey_Status &= ~0x10;
			rLKey_Cnt = 0;
		}	
	}
}

void KEY_BTDEV3_FUNC(void)
{
	if(work_mode == MODE_BLE)
	{
		if(bmKBMakeFlag)
		{
			rLKey_Cnt = LKEY_PAIR_CNT;
			if(nvs_flash_info.led_onoff && work_mode == MODE_BT&& power_save_mode)
			{
				if(access_state.ble_idx != BLE_INDEX_3)
					peripheral_exit_power_save();
			}
			if(access_state.ble_idx != BLE_INDEX_3)
				access_ctl_process(CTL_MODE_BLE_3);
			rHoldKey_Status |= 0x20;
		}			
		else
		{
			rHoldKey_Status &= ~0x20;
			rLKey_Cnt = 0;
		}	
	}
}

void KEY_RFMODE_FUNC(void)
{
    if(work_mode == MODE_2_4G)
	{
		if(bmKBMakeFlag)
		{
			rLKey_Cnt = LKEY_PAIR_CNT;   
			rHoldKey_Status |= 0x40;
		}			
		else
		{
			rHoldKey_Status &= ~0x40;
			rLKey_Cnt = 0;
		}	
	}
}


void KEY_WinSwitch_FUNC(void)
{
	    nKB_CR_Code = 0;
    if(bmKBMakeFlag)		
    {
		if(nvs_flash_info.rOS_mode != SYS_WIN)
		{
			// rLKey_Cnt = LKEY_NORMAL_CNT;	
		// rHoldKey_Status |= 0x02;
			nvs_flash_info.rOS_mode = SYS_WIN;
			f_SaveParam = 1;
			
		}			
	}		
	SYS_WIN_FLAG = 1;
	SYS_ARDN_FLAG  =0;
	SYS_MAC_FLAG  =0;
	sys_MAC_cnt = 0;
	sys_ARDN_cnt = 0;
	sys_WIN_cnt = 0;
	SYS_flag = 0;
	// IC5283_set_flash_key(LED_W);
	// IC5283_cfg_flash(3,0,128,0);	
	// else
	// {
	// 	// rHoldKey_Status &= ~0x02;
	// 	// rLKey_Cnt = 0;
	// }

}

void KEY_MacSwitch_FUNC(void)
{
	    nKB_CR_Code = 0;
    if(bmKBMakeFlag)		
    {
		if(nvs_flash_info.rOS_mode != SYS_MAC)
		{
			// rLKey_Cnt = LKEY_NORMAL_CNT;	
		// rHoldKey_Status |= 0x02;
			nvs_flash_info.rOS_mode = SYS_MAC;
			win_lock = 0;
			f_SaveParam = 1;	
				  
		}
		SYS_MAC_FLAG = 1;
		SYS_WIN_FLAG  =0;
		SYS_ARDN_FLAG  =0;
		sys_MAC_cnt = 0;
        sys_ARDN_cnt = 0;
        sys_WIN_cnt = 0;
		SYS_flag = 0;
		// IC5283_set_flash_key(LED_E);
		// IC5283_cfg_flash(3,0,128,0);	
	}			
	// else
	// {
	// 	// rHoldKey_Status &= ~0x02;
	// 	// rLKey_Cnt = 0;
	// }


	// if(bmKBMakeFlag)	
    // {	
	// 	rLKey_Cnt = LKEY_NORMAL_CNT;	
	// 	rHoldKey_Status |= 0x04;
	// }			
	// else
	// {
	// 	rHoldKey_Status &= ~0x04;
	// 	rLKey_Cnt = 0;
	// }	
}

void KEY_AndroidSwitch_FUNC(void)
{
	nKB_CR_Code = 0;
    if(bmKBMakeFlag)		
    {
		if(nvs_flash_info.rOS_mode != SYS_ANDR)
		{
			// rLKey_Cnt = LKEY_NORMAL_CNT;	
		// rHoldKey_Status |= 0x02;
			nvs_flash_info.rOS_mode = SYS_ANDR;
			win_lock = 0;
			f_SaveParam = 1;
					  
		}
		SYS_ARDN_FLAG  =1 ;
		SYS_WIN_FLAG  =0;
		SYS_MAC_FLAG  =0;
		sys_MAC_cnt = 0;
        sys_ARDN_cnt = 0;
        sys_WIN_cnt = 0;
		SYS_flag = 0;
		// IC5283_set_flash_key(LED_Q);
		// IC5283_cfg_flash(3,0,128,0);	
	}			
	// else
	// {
	// 	// rHoldKey_Status &= ~0x02;
	// 	// rLKey_Cnt = 0;
	// }


	// if(bmKBMakeFlag)	
    // {	
	// 	rLKey_Cnt = LKEY_NORMAL_CNT;	
	// 	rHoldKey_Status |= 0x04;
	// }			
	// else
	// {
	// 	rHoldKey_Status &= ~0x04;
	// 	rLKey_Cnt = 0;
	// }	
}


void KEY_LedSwitch_FUNC(void)
{
    nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
	if(led_mode == LED_RESET_MODE ||led_mode == LED_PWR_MODE)
		return;		
    if((bmKBMakeFlag)&&(rAPI_OnLineCnt == 0)&&led_mode != LED_RESET_MODE)
	{
		nvs_flash_info.led_user_mode ++;
		if(led_mode == LED_GIF_MODE)
		{
			nvs_flash_info.led_user_mode = rLED_userTemp;
			nvs_flash_info.led_color_mode = rLED_colourTemp;
		}
		//led_onoff = 0;
        nvs_flash_info.led_light = USER_LIGHT_DEF;
		nvs_flash_info.led_speed = USER_SPEED_DEF;
        LED_Light_Update();
        f_LED_speed_update = 1;
        if(nvs_flash_info.led_user_mode > LED_USER_NUM)
            nvs_flash_info.led_user_mode = 0;
		
        LED_colour_init_switch();
        LED_user_mode_switch();
         f_SaveParam = 1;
	}
}

void KEY_LedDir_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
	nKB_CR_Code = 0;
	if(bmKBMakeFlag)
	{
		if(nvs_flash_info.f_LEDMoveLeft != 0)
			nvs_flash_info.f_LEDMoveLeft = 0;
		else
			nvs_flash_info.f_LEDMoveLeft = 1;	

		f_SaveParam = 1;	
	}
}
void KEY_LedColou_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
    if((bmKBMakeFlag)&&led_mode != LED_RESET_MODE && led_mode != LED_PWR_MODE)
    {
		//led_onoff = 0;
		if(led_mode == LED_FLOWER_MODE || led_mode == LED_SPECTRUM_MODE || led_mode == LED_PINWHELL_MODE )
		return;
		if(nvs_flash_info.led_color_mode == API_COLOUR_SET)
		{
			nvs_flash_info.led_color_mode = 0;
			LED_colour_init_switch();
		}
        nvs_flash_info.led_color_mode++;
        if(nvs_flash_info.led_color_mode > rLED_colour_mode_max)
            nvs_flash_info.led_color_mode = 0;
         f_SaveParam = 1;		
		LED_user_mode_switch();	
    }
}

void KEY_LedBright_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
		if(led_mode == LED_RESET_MODE ||led_mode == LED_PWR_MODE)
		return;			
    if((bmKBMakeFlag))//&&(rAPI_OnLineCnt == 0)
    {				
		//led_onoff = 0;
        if(nvs_flash_info.led_light < LIGHT_MODE_MAX)		
        {
            nvs_flash_info.led_light ++;	
            LED_Light_Update();
		f_SaveParam = 1;
            if(nvs_flash_info.led_light == LIGHT_MODE_MAX)
            {
                IC5283_cfg_flash(3,0,255,0);
            }
        }		
        else
        {
            IC5283_cfg_flash(3,0,255,0);
        }					
			
    }
}

void KEY_LedDark_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
		if(led_mode == LED_RESET_MODE ||led_mode == LED_PWR_MODE)
		return;			
    if((bmKBMakeFlag))//&&(rAPI_OnLineCnt == 0)
	{
		//led_onoff = 0;
        if(nvs_flash_info.led_light > 1)
        {
            nvs_flash_info.led_light --;	
            LED_Light_Update();
		f_SaveParam = 1;
            if(nvs_flash_info.led_light == 1)
            {
                IC5283_cfg_flash(3,0,255,0);
            }
        }
        else
        {
            IC5283_cfg_flash(3,0,255,0);
        }	
        
	}
}


void KEY_LedQuick_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
		if(led_mode == LED_RESET_MODE ||led_mode == LED_PWR_MODE)
		return;			
    if((bmKBMakeFlag)&&(rAPI_OnLineCnt == 0))
	{	
        //led_onoff = 0;
        if(nvs_flash_info.led_speed < SPEED_MODE_MAX)
        {
            nvs_flash_info.led_speed ++;
            f_LED_speed_update = 1;
		f_SaveParam = 1;
            if(nvs_flash_info.led_speed == SPEED_MODE_MAX)
            {
                IC5283_cfg_flash(3,0,255,0);
            }
        }
        else
        {
            IC5283_cfg_flash(3,0,255,0);
        }
	}
}

void KEY_LedSlow_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
		if(led_mode == LED_RESET_MODE ||led_mode == LED_PWR_MODE)
		return;			
   // led_onoff  = 0;
    if((bmKBMakeFlag)&&(rAPI_OnLineCnt == 0))
	{
        if(nvs_flash_info.led_speed > 1)
        {
            nvs_flash_info.led_speed --;
            f_LED_speed_update = 1;
		f_SaveParam = 1;
            if(nvs_flash_info.led_speed == 1)
            {
                IC5283_cfg_flash(3,0,255,0);
            }
        }
        else 
        {
            IC5283_cfg_flash(3,0,255,0);
        }
	}
}

void KEY_WinTab_FUNC(void)
{
    nKB_CR_Code = KEY_TAB;
	if(bmKBMakeFlag)
		bufKB_Usage[1] |= 0x08;
	else
		bufKB_Usage[1] &= 0xF7;		
}

void KEY_WinH_FUNC(void)
{
    nKB_CR_Code = KEY_H;
	if(bmKBMakeFlag)
		bufKB_Usage[1] |= 0x08;
	else
	{
		bufKB_Usage[1] &= ~0x08;
	}
}

void KEY_CTRLUP_FUNC(void)
{
	nKB_CR_Code = KEY_UP;
	if(bmKBMakeFlag)
	{
		bufKB_Usage[1] |= 0x01;
	}
	else
	{
		bufKB_Usage[1] &= ~0x01;
	}
}

void KEY_WinLock_FUNC(void)
{	
	nKB_CR_Code = 0;
	uint8_t Key_Code = keyboard_usage_tab[key_index];
    if((bmKBMakeFlag)&&((nvs_flash_info.rOS_mode == SYS_WIN)))
	{
        if(win_lock)
            win_lock = 0;
        else
            win_lock = 1;			
	}
	else if(nvs_flash_info.rOS_mode != SYS_WIN)
	{
		nKB_CR_Code = Key_Code;
	}
}

void KEY_OledSwitch_FUNC(void)
{
    nKB_CR_Code = 0;
    if(bmKBMakeFlag)
    {
		nvs_flash_info.rOLED_LightMode = OLED_USER_LIGHT_DEF;
		nvs_flash_info.rOLED_SpeedMode = OLED_USER_SPEED_DEF;
		nvs_flash_info.f_OLEDMoveLeft = 0;
        nvs_flash_info.rOLED_user_mode++;
        if(nvs_flash_info.rOLED_user_mode > OLED_USER_NUM)
        {
            nvs_flash_info.rOLED_user_mode = 0;
        }
        OLED_colour_mode_switch();
        OLED_user_mode_switch();
		f_SaveParam = 1;
    }	
}


void KEY_OledColor_FUNC(void)
{
    nKB_CR_Code = 0;
    if(bmKBMakeFlag)
    {
		if(nvs_flash_info.rOLED_user_mode == OLED_USER_ROLL || nvs_flash_info.rOLED_user_mode == OLED_USER_SPECTRUM)
			return;
        nvs_flash_info.rOLED_colour_mode++;
        if(nvs_flash_info.rOLED_colour_mode > rOLED_colour_mode_max )
            nvs_flash_info.rOLED_colour_mode = 0;
		OLED_user_mode_switch();
		f_SaveParam = 1;
    }	
}

void KEY_OLedBright_FUNC(void)
{
    if(bmKBMakeFlag)
    {			
		nvs_flash_info.rOLED_LightMode ++;
        if(nvs_flash_info.rOLED_LightMode > OLED_LIGHT_MODE_MAX)		
        {
            nvs_flash_info.rOLED_LightMode = 1;	
		} 
        OLED_Light_Update();
		f_SaveParam = 1;
			
    }

}

void KEY_OLedQuick_FUNC(void)
{
    if(bmKBMakeFlag)
    {			
		nvs_flash_info.rOLED_SpeedMode ++;
        if(nvs_flash_info.rOLED_SpeedMode > OLED_SPEED_MODE_MAX)		
        {
            nvs_flash_info.rOLED_SpeedMode = 1;	
		}
        OLED_Speed_Update();
		f_SaveParam = 1;
			
    }
}

void KEY_BledSwitch_FUNC(void)
{
    nKB_CR_Code = 0;
    if(bmKBMakeFlag &&(led_mode != LED_RESET_MODE ))
    {
		nvs_flash_info.rBLED_LightMode = BLED_USER_LIGHT_DEF;
		nvs_flash_info.rBLED_SpeedMode = BLED_USER_SPEED_DEF;

		nvs_flash_info.BLED_mode++;
		if(nvs_flash_info.BLED_mode > BLED_MODE_NUM)
			nvs_flash_info.BLED_mode = 0;
		BLED_colour_mode_switch();
		LED_BLED_SWITCH();
        nvs_flash_store();
		// f_saveflash = 1;
		// if (bmFnMakeFlag == 0) {
		// 	f_saveflash = 0;
		// 	gif_saveflash = 1;
		// }
    }	
}

void KEY_BledBright_FUNC(void)
{
    if(bmKBMakeFlag)
    {			
		nvs_flash_info.rBLED_LightMode ++;
        if(nvs_flash_info.rBLED_LightMode > OLED_LIGHT_MODE_MAX)		
        {
            nvs_flash_info.rBLED_LightMode = 1;	
		} 
        BLED_Light_Update();
		// f_SaveParam = 1;
		 nvs_flash_store();	
		
    }

}

void KEY_BledSpeed_FUNC(void)
{
    if(bmKBMakeFlag)
    {			
		nvs_flash_info.rBLED_SpeedMode ++;
        if(nvs_flash_info.rBLED_SpeedMode > 3)		
        {
            nvs_flash_info.rBLED_SpeedMode = 1;	
		}
        BLED_Speed_Update();
		// f_SaveParam = 1;
		nvs_flash_store();	
    }
}

void KEY_BledColor_FUNC(void)
{
    nKB_CR_Code = 0;
    if(bmKBMakeFlag && (led_mode != LED_RESET_MODE ))
    {
		if(nvs_flash_info.BLED_mode == BLED_ROLL_MODE || nvs_flash_info.BLED_mode == BLED_SPECTRUM_MODE)
			return;
		nvs_flash_info.BLED_color++;
		if(nvs_flash_info.BLED_color >= 7)
			nvs_flash_info.BLED_color = 0;
			
		LED_BLED_SWITCH();
        nvs_flash_store();
		// f_saveflash = 1;
		// if (bmFnMakeFlag == 0) {
		// 	f_saveflash = 0;
		// 	gif_saveflash = 1;
		// }
    }	
}



void KEY_OLeddir_FUNC(void)
{
	nKB_CR_Code = 0;
	if(bmKBMakeFlag)
	{
		if(nvs_flash_info.f_OLEDMoveLeft != 0)
			nvs_flash_info.f_OLEDMoveLeft = 0;
		else
			nvs_flash_info.f_OLEDMoveLeft = 1;		
		f_SaveParam = 1;
	}
}
void KEY_ALTTAB_FUNC(void)
{
    nKB_CR_Code = KEY_TAB;
    if(bmKBMakeFlag)
		bufKB_Usage[1] |= 0x04;
	else
		bufKB_Usage[1] &= ~0x04;
}

void KEY_ALTESC_FUNC(void)
{
    nKB_CR_Code = KEY_ESCAPE;
    if(bmKBMakeFlag)
		bufKB_Usage[1] |= 0x04;
	else
		bufKB_Usage[1] &= ~0x04;
}

void KEY_WinD_FUNC(void)
{
    nKB_CR_Code = KEY_D;
	if(bmKBMakeFlag)
		bufKB_Usage[1] |= 0x08;
	else
		bufKB_Usage[1] &= ~0x08;
}

void KEY_WinE_FUNC(void)
{
    nKB_CR_Code = KEY_E;
	if(bmKBMakeFlag)
		bufKB_Usage[1] |= 0x08;
	else
		bufKB_Usage[1] &= ~0x08;
}

void KEY_LedGif_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
	if((bmKBMakeFlag)&&(rAPI_OnLineCnt == 0)&&led_mode != LED_RESET_MODE && led_mode != LED_PWR_MODE)
	{
		if(led_mode == LED_GIF_MODE)
		{
			nvs_flash_info.led_light = USER_LIGHT_DEF;
			nvs_flash_info.led_speed = USER_SPEED_DEF;
			LED_Light_Update();
			nvs_flash_info.led_user_mode = rLED_userTemp;
			nvs_flash_info.led_color_mode = rLED_colourTemp;
			f_LED_speed_update = 1;
			bAPP_LED_Customize = 0;
			LED_user_mode_switch();
			nvs_flash_store();
		}
		else
		{
			nvs_flash_info.led_light = USER_LIGHT_DEF;
			nvs_flash_info.led_speed = USER_SPEED_DEF;
			LED_Light_Update();
			f_LED_speed_update = 1;
			rLED_userTemp = nvs_flash_info.led_user_mode;
			rLED_colourTemp = LED_SwitchMode_TAB[nvs_flash_info.led_user_mode][1];
			nvs_flash_info.led_user_mode = LED_USER_GIF;
			LED_user_mode_switch();
			nvs_flash_store();
		}
		f_SaveParam = 1;
	}
}
void KEY_LedOff_FUNC(void)
{
	nKB_CR_Code = 0;
	if(f_RecordLED)
		return;
    if(bmKBMakeFlag)
    {
		if((work_mode == MODE_2_4G && RF_check_con_status(RF_CON_CONNECTED)) || (work_mode == MODE_BLE && app_con_status == APP_CON_CONNECTED) || (work_mode == MODE_USB))
		{
			if(nvs_flash_info.led_onoff )
        	{
            	nvs_flash_info.led_onoff  = !nvs_flash_info.led_onoff ;
				if(work_mode != MODE_USB)
				peripheral_exit_power_save();

        	}
        	else
        	{
            	nvs_flash_info.led_onoff  = !nvs_flash_info.led_onoff ;
				if(work_mode != MODE_USB)
				peripheral_enter_power_save(); 
       		}
			//f_SaveParam = 1;
			nvs_flash_store();
		}

    }
}

void KEY_Bat_Check(void)
{
    nKB_CR_Code = 0;
	if((bmKBMakeFlag)&&(work_mode != MODE_USB)&& KEY_CABLE_ST)// 
	{
		f_Bat_Check = 1;
		
	}
	else
		f_Bat_Check = 0;
    
}

void KEY_LOGO_OFF(void)
{
	nKB_CR_Code = 0;
    if(bmKBMakeFlag)
    {
		if(nvs_flash_info.BLED_off)
		{
			nvs_flash_info.BLED_off = 0;
		}
		else
		{
			nvs_flash_info.BLED_off = 1;
		}
		f_SaveParam = 1;
    }	

}

//SOCD功能实现
void KB_SOCD_Check(uint8_t* key_temp)
{
	static uint8_t rKB_SOCDStatus[16];
	uint8_t i;				//用来寻找上一个标志位
	uint8_t socd_api,socd_api2;
	uint8_t KB_Code1,KB_Code2;
	uint16_t API_index;
	uint8_t RT_type,Fn_flag;
	uint8_t key_activity =0;
	uint8_t key1_State,key2_State;
	API_index = keyboard_api_pos_tab[key_index];
	nKB_CR_Code = keyboard_usage_tab[key_index];
	
	if(nKB_CR_Code == 0x00)
		return;
	KB_Code1 = key_temp[2];
	KB_Code2 = key_temp[3];
	socd_api = GetKeyAPICode(key_temp[2]);									//按键1的APIKEY用来存当前值
	socd_api2 = GetKeyAPICode(key_temp[3]);									//按键1的APIKEY用来存当前值

	if(bmKBMakeFlag)
	{
		if(key_temp[2] == nKB_CR_Code)
			bufKB_SocdBuf[socd_api] |= 0x04;
		if(key_temp[3] == nKB_CR_Code)
			bufKB_SocdBuf[socd_api] |= 0x08;
	}
	else
	{
		if(key_temp[2] == nKB_CR_Code)
			bufKB_SocdBuf[socd_api] &= ~0x04;
		if(key_temp[3] == nKB_CR_Code)
			bufKB_SocdBuf[socd_api] &= ~0x08;
	}
	/*===============================SOCD===============================*/
	if(key_temp[0] == 0x0B)
	{
		//模式一 后覆盖
		if(key_temp[1] == 0x03)
		{
			if(bmKBMakeFlag)
			{
				if(nKB_CR_Code == key_temp[2])
				{
					bufKB_SocdBuf[socd_api] |= 0x01;			//无论如何按键1强制按下
					bufKB_SocdBuf[socd_api] &= 0x0D;			//强制抬起按键2
				}
				else if(nKB_CR_Code == key_temp[3])
				{
					bufKB_SocdBuf[socd_api] |= 0x02;			//无论如何按键2强制按下
					bufKB_SocdBuf[socd_api] &= 0x0E;			//强制抬起按键1
				}
			}
			else
			{			//有问题这里
				if(nKB_CR_Code == key_temp[2])
				{
					if(bufKB_SocdBuf[socd_api]&0x08)			//如果按键2还处于按下状态
					{
						bufKB_SocdBuf[socd_api] |= 0x02;		//按回按键2
						bufKB_SocdBuf[socd_api] &= 0x0E;		//强制抬起按键1
					}							
					else
					{
						bufKB_SocdBuf[socd_api] &= 0x0C;				//全部抬起
					}			
				}
				else if(nKB_CR_Code == key_temp[3])
				{
					if(bufKB_SocdBuf[socd_api]&0x04)			//如果按键1还处于按下状态
					{
							bufKB_SocdBuf[socd_api] |= 0x01;			//无论如何按键1强制按下
							bufKB_SocdBuf[socd_api] &= 0x0D;			//强制抬起按键2
					}							
					else
					{
						bufKB_SocdBuf[socd_api] &= 0x0C;				//全部抬起
					}	
				}
			}
		}
		else if(key_temp[1] == 0x01)				//按键一优先
		{
			if(bmKBMakeFlag)
			{
				if(nKB_CR_Code == key_temp[2])	//如果按键一按下
				{
					bufKB_SocdBuf[socd_api] |= 0x01;			//无论如何按键1强制按下
					bufKB_SocdBuf[socd_api] &= 0x0D;			//强制抬起按键2
				}
				else if(nKB_CR_Code == key_temp[3])	//如果按键二按下
				{
					if(bufKB_SocdBuf[socd_api]&0x01)			//如果此时按键一按下
					{
																								//可以什么都不做
					}
					else
					{
						bufKB_SocdBuf[socd_api] |= 0x02;			
					}
				}
			}
			else
			{
				if(nKB_CR_Code == key_temp[2])	//如果按键一抬起
				{
					bufKB_SocdBuf[socd_api] &= 0x0E;		//强制抬起按键1
					if(bufKB_SocdBuf[socd_api]&0x08)		//按键二实际按下
					{
						bufKB_SocdBuf[socd_api] |= 0x02;		//按回按键2
					}
				}
				else if(nKB_CR_Code == key_temp[3])
				{
					bufKB_SocdBuf[socd_api] &= 0x0D;		//强制抬起按键二不用管一
				}
			}
		}
		else if(key_temp[1] == 0x02)
		{
			if(bmKBMakeFlag)
			{
				if(nKB_CR_Code == key_temp[3])	//如果按键二按下
				{
					bufKB_SocdBuf[socd_api] |= 0x02;			//无论如何按键2强制按下
					bufKB_SocdBuf[socd_api] &= 0x0E;			//强制抬起按键1
				}
				else if(nKB_CR_Code == key_temp[2])	//如果按键一按下
				{
					if(bufKB_SocdBuf[socd_api]&0x02)			//如果此时按键一按下
					{
																								//可以什么都不做
					}
					else
					{
						bufKB_SocdBuf[socd_api] |= 0x01;			
					}
				}
			}
			else
			{
				if(nKB_CR_Code == key_temp[3])	//如果按键二抬起
				{
					bufKB_SocdBuf[socd_api] &= 0x0D;		//强制抬起按键二
					if(bufKB_SocdBuf[socd_api]&0x04)		//按键一实际按下
					{
						bufKB_SocdBuf[socd_api] |= 0x01;		//按回按键1
					}
				}
				else if(nKB_CR_Code == key_temp[2])
				{
					bufKB_SocdBuf[socd_api] &= 0x0E;		//强制抬起按键二不用管一
				}
			}
		}
		else if(key_temp[1] == 0x04)			//抵消模式
		{
			if(bmKBMakeFlag)
			{
				if((bufKB_SocdBuf[socd_api]&0x04)&&(bufKB_SocdBuf[socd_api]&0x08))		//两个按键实际按下
					bufKB_SocdBuf[socd_api] &= 0x0C;		//强制抬起两个按键
				else if(nKB_CR_Code == key_temp[2])			//按下按键一
					bufKB_SocdBuf[socd_api] |= 0x01;		//按按键1
				else if(nKB_CR_Code == key_temp[3])			//按下按键一
					bufKB_SocdBuf[socd_api] |= 0x02;		//按按键2
			}
			else
			{
				if(nKB_CR_Code == key_temp[2])
				{
					bufKB_SocdBuf[socd_api] &= 0x0E;			//抬起按键1
					if(bufKB_SocdBuf[socd_api]&0x08)		//按键2实际按下
					{
						bufKB_SocdBuf[socd_api] |= 0x02;		//按回按键2
					}
				}
				else if(nKB_CR_Code == key_temp[3])
				{
					bufKB_SocdBuf[socd_api] &= 0x0D;			//抬起按键2
					if(bufKB_SocdBuf[socd_api]&0x04)		//按键1实际按下
					{
						bufKB_SocdBuf[socd_api] |= 0x01;		//按回按键2
					}
				}
			}
		}
		if((bufKB_SocdBuf[socd_api]&0x01)  == 1)
		{
			bmKBMakeFlag = 1;
			nKB_CR_Code = key_temp[2];
			if((win_lock && nvs_flash_info.rOS_mode == SYS_WIN)&&(nKB_CR_Code == KEY_LEFTGUI || nKB_CR_Code == KEY_RIGHTGUI || nKB_CR_Code == KEY_APPLICATION))
			{
				nKB_CR_Code = 0;
			}
			
			Update_UsageBuf();
			
		}
		else if((bufKB_SocdBuf[socd_api]&0x01) == 0)
		{
			bmKBMakeFlag = 0;
			nKB_CR_Code = key_temp[2];
			// if((win_lock && rOS_mode == SYS_WIN)&&(nKB_CR_Code == KEY_LEFTGUI || nKB_CR_Code == KEY_RIGHTGUI || nKB_CR_Code == KEY_APPLICATION))
			// {
			// 	nKB_CR_Code = 0;
			// }
			
			Update_UsageBuf();
		}
		if((bufKB_SocdBuf[socd_api]&0x02) == 2)
		{
			bmKBMakeFlag = 1;
			nKB_CR_Code = key_temp[3];
			
			Update_UsageBuf();
		}
		else if ((bufKB_SocdBuf[socd_api]&0x02) == 0)
		{
			bmKBMakeFlag = 0;
			nKB_CR_Code = key_temp[3];
			// if((win_lock && rOS_mode == SYS_WIN)&&(nKB_CR_Code == KEY_LEFTGUI || nKB_CR_Code == KEY_RIGHTGUI || nKB_CR_Code == KEY_APPLICATION))
			// {
			// 	nKB_CR_Code = 0;
			// }
			
			Update_UsageBuf();
		}
		// rKBbreak[socd_api]=0;
		// rKBbreak[socd_api2]=0;
	}
}


//根据keycode返回API_KEY_CODE
uint8_t GetKeyAPICode(uint8_t CRcode)
{
	uint8_t i;
	for(i = 0;i<key_api_table_size;i++)
	{
		if(key_api_tab[i][1] == CRcode)
			return key_api_tab[i][0];
	}
	return 0;
}

uint16_t ReleaseWinCnt;
#define RELEASEWINCNT	1000
void KB_ReleaseWinSet(void)
{
	ReleaseWinCnt = RELEASEWINCNT;
}
//间隔一段时间释放Win键
void KB_ReleaseWin(void)
{
	if(ReleaseWinCnt!=0)
	{
		ReleaseWinCnt--;
		if(ReleaseWinCnt==0)
		{
			bufKB_Usage[0] &= ~0x08;
			bmSendKBFlag = 1;
		}
	}
}

void KB_CB_SetRelease(void)
{
	KB_CB_ReleaseCnt = DEF_CB_RELEASECNT;
}
__HIGH_CODE
void KB_CB_Release(void)
{
	if(KB_CB_ReleaseCnt != 0)
	{
		KB_CB_ReleaseCnt--;
		if(KB_CB_ReleaseCnt == 0)
		{
			nKB_CR_Code = KB_CB_CodeBuf[0];
			bmKBMakeFlag = 0;
			Update_UsageBuf();
			KB_CB_CodeBuf[0] = 0;
			if(KB_CB_CodeBuf[1] != 0)
			{
				nKB_CR_Code = KB_CB_CodeBuf[1];
				bmKBMakeFlag = 0;
				Update_UsageBuf();
				KB_CB_CodeBuf[1] = 0;
			}
		}
	}
}
__HIGH_CODE
void KB_CB_Make(void)
{
	static uint8_t s_CB_index = 0;
	
	if(f_KB_CBMake==1)
	{
		if(KB_CB_MakeCnt != 0)
		{
			KB_CB_MakeCnt--;
			if(KB_CB_MakeCnt==0)
			{
				if(KB_CB_CodeBuf[s_CB_index] != 0)
				{
					nKB_CR_Code = KB_CB_CodeBuf[s_CB_index];
					bmKBMakeFlag = 1;
					Update_UsageBuf();
				}
				s_CB_index++;
				KB_CB_MakeCnt = DEF_CB_MAKECNT;
				if(s_CB_index > 2)
				{
					s_CB_index = 0;
					f_KB_CBMake = 0;
					KB_CB_MakeCnt = 0;
				}

			}
		}
	}
	else
	{
		s_CB_index = 0;
	}
}

void KB_MT_Check(uint8_t api_keycode,uint8_t* key_temp)
{
	uint16_t MT_Delay;
	
	MT_Delay = key_temp[3]*10;

	if(bmKBMakeFlag == 1)
	{
		bufKB_MTDelay[api_keycode] = MT_Delay;
	}
	else
	{
		//提前松开按键
		if(bufKB_MTDelay[api_keycode] != 0)
		{
			bufKB_MTDelay[api_keycode] = 0;
			nKB_CR_Code = key_temp[2];
			bmKBMakeFlag = 1;
			if((win_lock && rOS_mode == SYS_WIN)&&(nKB_CR_Code == KEY_LEFTGUI || nKB_CR_Code == KEY_RIGHTGUI || nKB_CR_Code == KEY_APPLICATION))
			{
				nKB_CR_Code = 0;
			}
			Update_UsageBuf();
			KB_MT_SetRelease(nKB_CR_Code);
		}
		else if(bufKB_MTDelay[api_keycode] == 0)
		{
			nKB_CR_Code = key_temp[1];
			bmKBMakeFlag = 0;
			if((win_lock && rOS_mode == SYS_WIN)&&(nKB_CR_Code == KEY_LEFTGUI || nKB_CR_Code == KEY_RIGHTGUI || nKB_CR_Code == KEY_APPLICATION))
			{
				nKB_CR_Code = 0;
			}
			Update_UsageBuf();
		}
	}
}

void KB_MT_SetRelease(uint8_t key_code)
{
	*p_KB_MTRelease = key_code;
	p_KB_MTRelease++;
	if(p_KB_MTRelease > &bufKB_MTBreakBuf[KB_BREAK_BUFSIZE-1])
	{
		p_KB_MTRelease = bufKB_MTBreakBuf;
	}
}


void KB_TGL_Check(uint8_t api_keycode,uint8_t* key_temp)
{
	uint16_t TGL_Delay;
	static uint8_t bufKB_TGLBuf[17];					//MT TGL 按键判定

	TGL_Delay = 500;

	if(bmKBMakeFlag == 1)
	{
		if((bufKB_TGLBuf[col_index]&Mask_Table[row_index])!=0)		//开关模式
		{
			nKB_CR_Code = key_temp[1];
			bmKBMakeFlag = 0;
			bufKB_TGLBuf[col_index]&=~Mask_Table[row_index];
			Update_UsageBuf();
		}
		else
		{
			nKB_CR_Code = key_temp[1];
			bmKBMakeFlag = 1;
			Update_UsageBuf();
			bufKB_MTDelay[api_keycode] = TGL_Delay;
		}
	}
	else
	{
		//提前松开按键
		if(bufKB_MTDelay[api_keycode] != 0)
		{
			bufKB_MTDelay[api_keycode] = 0;
			bufKB_TGLBuf[col_index]|=Mask_Table[row_index];
		}
		else if(bufKB_MTDelay[api_keycode] == 0)
		{
			nKB_CR_Code = key_temp[1];
			bmKBMakeFlag = 0;
			Update_UsageBuf();
		}
	}
}

__HIGH_CODE
void KB_MT_DelayCnt(void)
{
	uint8_t i;
	uint8_t f_MT;
	uintptr_t api_ptr;  // 通用指针存储变量
	uint8_t key_temp[2];
	api_ptr = MANU_FLASH_KEY_DEFINE_1_ADDRESS; 
	for(i = 0;i<128;i++)
	{
		if(bufKB_MTDelay[i] > 0)
		{
			bufKB_MTDelay[i]--;
			if(bufKB_MTDelay[i] == 0)
			{
				EEPROM_READ(api_ptr+ (i<<2), key_temp, sizeof(key_temp));
				f_MT = key_temp[0];
				if(f_MT == 0x09)
				{
					nKB_CR_Code = key_temp[1];
					bmKBMakeFlag = 1;
					if((win_lock && rOS_mode == SYS_WIN)&&(nKB_CR_Code == KEY_LEFTGUI || nKB_CR_Code == KEY_RIGHTGUI || nKB_CR_Code == KEY_APPLICATION))
					{
						nKB_CR_Code = 0;
					}
					Update_UsageBuf();
				}
			}
		}
	}
}
__HIGH_CODE
void KB_MT_Release(void)
{
	static uint8_t * p_KB_MTSend = bufKB_MTBreakBuf;
	//防止未发送就被清空按键
	if(bmSendKBFlag != 0)
	{
		return ;
	}
	while(p_KB_MTSend != p_KB_MTRelease)
	{
		if(*p_KB_MTSend != 0x00)
		{
			nKB_CR_Code = *p_KB_MTSend;
			*p_KB_MTSend = 0;
			bmKBMakeFlag = 0;
			Update_UsageBuf();
		}
		p_KB_MTSend++;
		if(p_KB_MTSend > &bufKB_MTBreakBuf[KB_BREAK_BUFSIZE-1])
		{
			p_KB_MTSend = bufKB_MTBreakBuf;
		}
	}
}


void rf_send(void)
{
	// tmos_stop_task(halTaskID,HAL_REG_INIT_EVENT);
	// RFIP_SingleChannel(0);//0-2402MHz，19-2440MHz，39-2480MHz
	// RFIP_SetTxPower(LL_TX_POWEER_4_DBM);
	// PRINT("111\n");
	// while(1);
}


void KEY_LEDREC(void)
{
	nKB_CR_Code = 0;
	if(bmKBMakeFlag)
	{
		if(led_mode == LED_GM_MODE)
		{
			if(f_RecordLED == 0)
			{
				f_RecordLED = 1; 
				IC5283_cfg_flash(3,255,255,255);
				for(uint8_t i=0;i<LED_NUM;i++)
					rLED_GM_colour[i] = 0xFF;
			}
			else
			{
				f_RecordLED = 0;
				set_flash_flag = 0;
				keyboard_pilot_led_receive(LED_MASK);
				if(nvs_flash_info.led_color_mode<LED_MulColour_MODE)					//只有混色才保存
					return;
				if(rLED_GM_Index == 1)
				{
					EEPROM_ERASE(MANU_GM1_ADDRESS, MANU_FLASH_GM_SPACE);
    				EEPROM_WRITE(MANU_GM1_ADDRESS, rLED_GM_colour, MANU_FLASH_GM_SPACE);
				}
				else if(rLED_GM_Index == 2)
				{
					EEPROM_ERASE(MANU_GM2_ADDRESS, MANU_FLASH_GM_SPACE);
    				EEPROM_WRITE(MANU_GM2_ADDRESS, rLED_GM_colour, MANU_FLASH_GM_SPACE);
				}
				else if(rLED_GM_Index == 3)
				{
					EEPROM_ERASE(MANU_GM3_ADDRESS, MANU_FLASH_GM_SPACE);
    				EEPROM_WRITE(MANU_GM3_ADDRESS, rLED_GM_colour, MANU_FLASH_GM_SPACE);
				}
			}
		}
	}
}

void KEY_RECMODESWITCH_FUNC(uint8_t GM_Index)
{
	nKB_CR_Code = 0;
	if(bmKBMakeFlag)
	{
		if((rLED_GM_Index != GM_Index)||(led_mode != LED_GM_MODE))
		{
			PRINT("GM_Index = %d\n",GM_Index);
			rLED_GM_Index = GM_Index;
			led_mode = 0;				//切换自定义模式，复位LED颜色
			nvs_flash_info.led_user_mode = LED_USER_GM;
//			LED_colour_init_switch();
			nvs_flash_info.led_color_mode =  LED_MulColour_MODE;
			rLED_colour_mode_max = LED_MulColour_MODE;
			LED_user_mode_switch();
		f_SaveParam = 1;
		}
	}
}


void KEY_OLEDOFF_FUNC(void)
{	
	nKB_CR_Code = 0;
	if(bmKBMakeFlag)
	{
		if( nvs_flash_info.f_OLEDStop)
		{	
			nvs_flash_info.f_OLEDStop = 0;
		}
		else 
		{
			nvs_flash_info.f_OLEDStop =1;
		}
		f_SaveParam = 1;
	}
}

void KEY_WHEELMODE_FUNC(void)
{
	// nKB_CR_Code = 0;
	if(bmKBMakeFlag)
	{
		rLKey_Cnt = LKEY_RESET_CNT;
		rHoldKey_Status |= 0x02;
	}	
	else if(rLKey_Cnt != 0)	
	{
		rLKey_Cnt = 0;
		rHoldKey_Status &= ~0x02;
		// if(nKB_CR_Code == KEY_WHELL)
		// {	
			if(bmKBMakeFlag &&(led_mode != LED_PWR_MODE)&&(led_mode != LED_RESET_MODE))
			{
				if(nvs_flash_info.WHELL_Mode == 1)
				{
					nKB_CR_Code = 0;	
					nvs_flash_info.led_user_mode ++;	
					if(led_mode == LED_GIF_MODE)
					{
						nvs_flash_info.led_user_mode = rLED_userTemp;
						nvs_flash_info.led_color_mode = rLED_colourTemp;
					}			
					nvs_flash_info.led_light = USER_LIGHT_DEF;
					nvs_flash_info.led_speed = USER_SPEED_DEF;
					LED_Light_Update();
					f_LED_speed_update = 1;
					if(nvs_flash_info.led_user_mode > LED_USER_NUM)
						nvs_flash_info.led_user_mode = 0;
					LED_colour_init_switch();
					LED_user_mode_switch();
					nvs_flash_store();		
				}
				else
				{
					bmSendConsumerFlag = 1;
					bufKB_Consumer[1] = CSMKEY_MUTE&0xFF;
					bufKB_Consumer[2] = (CSMKEY_MUTE>>8)&0xFF;			
				}
			}
			else
			{
				if(nvs_flash_info.WHELL_Mode == 0)
				{
					bmSendConsumerFlag = 1;
					bufKB_Consumer[1] = 0x00;
					bufKB_Consumer[2] = 0x00;				
				}
			}
				
		// }
	}		
	else
	{
		rLKey_Cnt = 0;		
		rHoldKey_Status &= ~0x02;	
	}
	
// 	if(bmKBMakeFlag)
// 	{
// 		if(nvs_flash_info.WHELL_Mode == 1)		
// 			nvs_flash_info.WHELL_Mode = 0;
// 		else
// 			nvs_flash_info.WHELL_Mode = 1;	
// 		nvs_flash_store();
// 		// LED_Alarm_Set(7);
// 		// f_SaveParam = 1;
//   }	
}

