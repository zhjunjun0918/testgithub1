/******************** (C) COPYRIGHT 2014 SONiX *******************************
* COMPANY:			SONiX
* DATE:					2014/01
* AUTHOR:				SA1
* IC:						SN32F240
* DESCRIPTION:	
*____________________________________________________________________________
* REVISION	Date				User		Description
*
*____________________________________________________________________________
* THE PRESENT SOFTWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
* WITH CODING INFORMATION REGARDING THEIR PRODUCTS TIME TO MARKET.
* SONiX SHALL NOT BE HELD LIABLE FOR ANY DIRECT, INDIRECT OR CONSEQUENTIAL 
* DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE CONTENT OF SUCH SOFTWARE
* AND/OR THE USE MADE BY CUSTOMERS OF THE CODING INFORMATION CONTAINED HEREIN 
* IN CONNECTION WITH THEIR PRODUCTS.
*****************************************************************************/

/*_____ I N C L U D E S ____________________________________________________*/
#include "hal.h"
#include "CONFIG.h"
#include <rf.h>
#include <keyscan.h>
#include "IC5283.h"
#include "nvs_flash.h"
#include "access.h"
#include "hidkbd.h"
#include "app.h"
#include "manu.h"
#include "LED_Code.h"
#include "Led_display.h"
#include "key_code.h"
#include "stdlib.h"
#include "time.h"
#include "keyboard.h"
#include "BLED.h"
#include "usb_desc.h"
#include "key_function.h"
#include "ota.h"
#include "OLED_display.h"
#include "usb.h"
#include "OLED_Code.h"
#include "RF.h"
/*_____ D E C L A R A T I O N S ____________________________________________*/
void LED_indicate_design(void);
void LED_Speed_Update(void);
void LED_const_design(void);
void LED_breath_design(void);
void LED_spectrum_design(void);
void LED_M_vertical_design(void);
void LED_M_spectrum_design(void);
void LED_flower_design(void);
void LED_star_design(void);
void LED_darken_design(void);
void LED_laser_design(void);
void LED_bright_design(void);
void LED_roll_design(void);
void LED_M_roll_design(void);
void LED_s_roll_design(void);
void LED_M_s_roll_design(void);
void LED_rotate_design(void);
void LED_M_rotate_design(void);
void LED_S_design(void);
void LED_spread_design(void);
void LED_rain_design(void);
void LED_snake_design(void);
void LED_spring_design(void);
void LED_M_spring_design(void);
void LED_vertical_design(void);
void LED_rippling_design(void);
void LED_shuttle_design(void);
void LED_wind_design(void);
void LED_6palace_design(void);
void LED_off_design(void);
void LED_reset_design(void);
void LED_River_design(void);
void LED_GM_design(void);
void LED_iPWMBuf_Update(void);
uint8_t MaskToIndex(uint8_t data);
void LED_BaseBuf_Update(uint8_t buf_index,uint8_t colour_index);
void LED_TestBaseBuf_Update(uint8_t buf_index,uint8_t colour_index);
void get_MLED_random_colour(uint8_t index);
LEDGlint AlarmGlint,Alarm_CHAR_Glint,Alarm_FULLCHAR_Glint,RecordGlint,BTGlint,LVDGlint,USB_AlarmGlint,Single_AlarmGlint,ESC_AlarmGlint,KEYGlint;					//闪烁指示

void MLED_PWMBuf_Update(void);

void LED_TestiPWMBuf_Update(void);
void LED_RGB_design(void);
void LED_KEY_design(void);
void LED_Alarm_design(void);
#if MODE_4K
#define RF_send_data rf_send_data
#endif
/*_____ D E F I N I T I O N S ______________________________________________*/
uint8_t led_mode;
uint8_t f_LED_update = 1;
uint8_t f_LED_speed_update;
uint16_t rLED_update_cnt_set;
uint16_t rLED_update_cnt;
uint16_t rLED_update_cnt_reload;
uint8_t rLED_darken_cnt;
uint8_t rLED_darken_cnt_reload;
uint8_t rLED_index;
int8_t  rLED_lineNO;
uint8_t rLED_interMode;
uint8_t f_LED_light;
uint8_t rLED_value;
uint8_t rLED_colour_mode_max;
uint8_t LED_DutyIndex[45];
uint8_t LED_LeftDutyIndex[LED_COL_NUM];			//for s_roll_mode
uint8_t rLED_buf[45],gLED_buf[45],bLED_buf[45];
uint8_t rLED_Leftbuf[LED_COL_NUM],gLED_Leftbuf[LED_COL_NUM],bLED_Leftbuf[LED_COL_NUM];
uint8_t rLED_roll_mode;
uint8_t rSpread_Area1[LED_COL_NUM],rSpread_Area2[LED_COL_NUM],rSpread_Area3[LED_COL_NUM],rSpread_Area4[LED_COL_NUM];
uint8_t f_down_move;
uint8_t LED_SpreadBuf[LED_COL_NUM];
uint8_t f_enable_darken;
uint8_t rLED_darken_num;
uint8_t rLED_GM_colour[LED_NUM];			//LED_NUM必须小于0x7F
uint8_t rLED_Specturm_index[LED_NUM];
uint8_t rLED_light_index[LED_NUM];
uint8_t f_RecordLED;
uint8_t rLED_LightParam;
uint8_t rLED_SpeedParam;
uint8_t rTab_StartAddr;
uint8_t rLED_colour_num;
uint8_t rLED_GM_Index;
uint8_t rIndex_R,rIndex_G,rIndex_B;
uint8_t f_darkenIrq;								//渐灭刷新标识
uint8_t rDarkenCnt;									//渐灭时间计数
uint8_t f_LEDStop;									//								//LED关闭
uint32_t rLED_Indic_Status;
uint8_t  rLED_Gif_data;
uint16_t rLED_GifFpsIndex;						//总帧数
uint16_t rLED_GifFps;						//当前帧数
uint16_t rLED_GifSpeed;							//播放速度
uint8_t ExtFlash_DataBuf[512];
uint8_t KB_RFLedData[256];

/*_____ M A C R O S ________________________________________________________*/


/*_____ F U N C T I O N S __________________________________________________*/
/*****************************************************************************
* Function		: LED_Init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_Init(void)
{
	LED_All_TurnOff();
	bAPP_LED_Customize = 0;
	f_Bat_Check = 0;
	rLED_darken_cnt = 0x08;
	rLED_darken_cnt_reload = 0x08;
	LED_PWR_init();
	bAPP_LED_Customize = 0;
	LED_Light_Update();
	f_LED_speed_update = 1;
	BLED_Init();
	win_lock = 0;
	// led_onoff  = 0;
}

/*****************************************************************************
* Function		: LED_All_darken
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
uint8_t LED_All_darken(void)
{
	uint8_t i,j = 0;
	if(f_enable_darken)
	{
		for(i=0;i<LED_NUM;i++)
		{
			if(rPWM_DutyBuf[i]>0)
			{
				rPWM_DutyBuf[i] --;
				j = 1;
			}
		}
	}
	return j;
}

/******************************************************************************
* Function		: LED_Display
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void  LED_Display(void)
{
	uint8_t f_update_pwmbuf,i;
/*============================================================*/
	if((f_darkenIrq)&&(f_LEDStop == 0))
	{
		f_darkenIrq = 0;
		if(LED_All_darken())                               			//亮度是否更新
		f_update_pwmbuf = 1; 
	}
// #if (__BLED_EN)
		
// 	rBLED_Cnt[0] += 1;
// 	if(rBLED_Cnt[0] > rBLED_Cnt[1])
// 	{
// 		rBLED_Cnt[0] = 0;
// 		BLED_Display();
// 	}
// #endif
/*============================================================*/
	if((f_LED_update)&&(f_LEDStop == 0))
	{
		f_LED_update = 0;
		switch(led_mode)
		{
			case LED_PWR_MODE:				LED_PWR_design();				break;					
			case LED_CONST_MODE:			LED_const_design();			break;						
			case LED_SNAKE_MODE:			LED_snake_design();			break;						
			case LED_BREATH_MODE:			LED_breath_design();		break;					
			case LED_ROLL_MODE:				LED_roll_design();			break;						
			case LED_S_MODE:				LED_S_design();					break;				
			case LED_SPREAD_MODE: 			LED_spread_design();		break;							
			case LED_DARKEN_MODE:			LED_darken_design();		break;									
			case LED_GM_MODE:				LED_GM_design();				break;			
			case LED_RAIN_MODE:				LED_rain_design();			break;				
			case LED_STAR_MODE:				LED_star_design();			break;				
			case LED_ROTATE_MODE:			LED_rotate_design();		break;					
			case LED_VERTICAL_MODE:			LED_vertical_design();	break;				
			case LED_LASER_MODE:			LED_laser_design();			break;						
			case LED_RIPPLING_MODE:			LED_rippling_design();	break;						
			case LED_SPECTRUM_MODE:			LED_spectrum_design();	break;							
			case LED_M_ROLL_MODE:			LED_M_roll_design();		break;						
			case LED_M_ROTATE_MODE:			LED_M_rotate_design();	break;							
			case LED_M_VERTICAL_MODE:		LED_M_vertical_design();	break;						
			case LED_FLOWER_MODE:			LED_flower_design();		break;					
			case LED_SPRING_MODE:			LED_spring_design();		break;						
			case LED_M_SPRING_MODE:			LED_M_spring_design();	break;						
			case LED_BRIGHT_MODE:			LED_bright_design();		break;					
			case LED_SHUTTLE_MODE:			LED_shuttle_design();		break;					
			case LED_WIND_MODE:				LED_wind_design();			break;				
			case LED_S_ROLL_MODE:			LED_s_roll_design();		break;					
			case LED_M_S_ROLL_MODE:			LED_M_s_roll_design();	break;			
			case LED_OFF_MODE:				LED_off_design();				break;
			case LED_RESET_MODE:			LED_reset_design();			break;
			case LED_PINWHELL_MODE:			LED_PINWhell_design();		break;
			case LED_SPRINGIN_MODE:			LED_springIn_design();		break;
			case LED_SPRINGDOUBLE_MODE:		LED_springDouble_design();	break;
			case LED_M_SPRINGDOUBLE_MODE:	LED_M_springDouble_design();break;
			case LED_M_SPRINGIN_MODE:		LED_M_springIn_design();	break;
			case LED_GIF_MODE:				LED_Gif_design();			break;
			default:	
				break;
		}	
		f_update_pwmbuf = 1;
	}
	if(f_update_pwmbuf)
	{
		LED_iPWMBuf_Update();
		f_update_pwmbuf = 0;
	}
	LED_Speed_Update();
}


/*****************************************************************************
* Function		: LED_Light_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_Light_Update(void)
{
	if(led_mode == LED_PWR_MODE)
	rLED_LightParam = LED_LIGHT_TAB[USER_LIGHT_DEF];
	else //if(nvs_flash_info.led_color_mode != API_COLOUR_SET)
	rLED_LightParam = LED_LIGHT_TAB[nvs_flash_info.led_light];
	// else 
	// rLED_LightParam = LED_API_LIGHT_TAB[nvs_flash_info.led_light];
}

/*****************************************************************************
* Function		: LED_Speed_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_Speed_Update(void)
{
	if(f_LED_speed_update == 0)
		return;
	f_LED_speed_update = 0;

	if(led_mode == LED_GIF_MODE)
	{
		rLED_update_cnt = rLED_GifSpeed * 10 * 2;
		rLED_update_cnt_reload = rLED_update_cnt;	
		PRINT("rLED_update_cnt_reload = %d\n",rLED_update_cnt_reload);
	}
	else if(led_mode == LED_PWR_MODE)
	{
		rLED_SpeedParam = LED_SPEED_TAB[USER_SPEED_DEF];
		rLED_update_cnt = rLED_update_cnt_set*rLED_SpeedParam/(16*25);
		rLED_update_cnt_reload = rLED_update_cnt;	
	}
	else 
	{
		rLED_SpeedParam = LED_SPEED_TAB[nvs_flash_info.led_speed];
		rLED_update_cnt = rLED_update_cnt_set*rLED_SpeedParam/(16*25);
		rLED_update_cnt_reload = rLED_update_cnt;	
	}

}

/*****************************************************************************
* Function		: LED_Darken_chat
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
__HIGH_CODE
void LED_Darken_chat(void)
{
	rDarkenCnt++;
	if(rDarkenCnt>1)
	{
		rDarkenCnt = 0;
		f_darkenIrq = 1;
	}
}

/*****************************************************************************
* Function		: LED_PWR_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_PWR_init(void)
{
	uint8_t i;
	LED_All_TurnOff();
	LED_Light_Update();
	f_LED_speed_update = 1;
	rLED_update_cnt_set = LED_PWR_TIME;
	f_LED_speed_update = 1;
	led_mode = LED_PWR_MODE;
	rLED_lineNO = 0;
	rLED_interMode = 0;
	f_enable_darken = 1;
	rLED_index = 0;
	for(i=0;i<LED_NUM;i++)
	{
		// LED_BaseBuf_Update(i,(i+2)&7);	
		get_random_colour(i);
		rPWM_DutyBuf[i] = 0x00;		
	}
	// LED_BaseBuf_Update(LED_J,1);
	// LED_BaseBuf_Update(LED_DELETE,1);	
	// LED_BaseBuf_Update(LED_Z,1);	
	// LED_BaseBuf_Update(LED_Y,1);			
	// LED_BaseBuf_Update(LED_BACKSPACE,1);
	// LED_BaseBuf_Update(LED_5,1);
	// LED_BaseBuf_Update(LED_DOT,1);		
}

/*****************************************************************************
* Function		: LED_PWR_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
__HIGH_CODE
void LED_PWR_design(void)
{
	uint8_t i;
	if(rLED_interMode == 0)
	{
		if(rLED_index < LED_PWRON_TAB_LEN)
		{
			rPWM_DutyBuf[LED_PWRON_TAB[rLED_index][0]] = PWM_MAX;
			rPWM_DutyBuf[LED_PWRON_TAB[rLED_index][1]] = PWM_MAX;
			rLED_index ++;					
		}
		if((rPWM_DutyBuf[LED_U]<10)&&(rLED_index == LED_PWRON_TAB_LEN))
		{
			rLED_interMode = 1;
			rLED_index = 0;
		}
	}
	else if(rLED_interMode == 1)
	{
		if(rLED_index<LED_CIRCLE_TAB_LEN)
		{
			for(i=0;i<LED_CIRCLE_ONELine_NUM;i++)
			{
				rPWM_DutyBuf[LED_CIRCLE_TAB[rLED_index][i]] = PWM_MAX;			
			}		
		}
		
		rLED_index++;
		if(rLED_index>=18)
		{
			f_LED_speed_update = 1;
			
			// if(nvs_flash_info.led_color_mode == 0xff)
			// {
			// 	API_Param_Load();
			// }
			if(nvs_flash_info.led_user_mode != LED_USER_GIF) 
				rLED_colour_mode_max = LED_SwitchMode_TAB[nvs_flash_info.led_user_mode][1];
			else
				rLED_colour_mode_max = LED_MulColour_MODE;
			LED_user_mode_switch();
			LED_Light_Update();
			LED_Speed_Update();
			rOLED_colour_mode_max = OLED_SwitchMode_TAB[nvs_flash_info.rOLED_user_mode][1];
			OLED_Light_Update();
			OLED_Speed_Update();
			OLED_user_mode_switch();
			rBLED_colour_mode_max = BLED_SwitchMode_TAB[nvs_flash_info.BLED_mode][1];
			BLED_Light_Update();
			BLED_Speed_Update();
			LED_BLED_SWITCH();
			if((work_mode == MODE_2_4G && RF_check_con_status(RF_CON_CONNECTED)) || (work_mode == MODE_BLE && app_con_status == APP_CON_CONNECTED) || (work_mode == MODE_USB))
			{
				if(nvs_flash_info.led_onoff  && !power_save_mode )
				{
					peripheral_enter_power_save();
				}
			}
			if(app_con_status == APP_CON_IDEL && work_mode != MODE_USB)
			{
              tmos_start_task(keyscan_taskID, IDEL_SLEEP_EVENT, CONNECTING_IDEL_SLEEP_TIMEOUT);
              tmos_start_task(keyscan_taskID, DEEP_SLEEP_EVENT, CONNECTING_DEEP_SLEEP_TIMEOUT);
			}
		}
 
	}
	
}
/*****************************************************************************
* Function		: LED_user_init_switch
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_colour_init_switch(void)
{
	nvs_flash_info.led_color_mode = LED_SwitchMode_TAB[nvs_flash_info.led_user_mode][0];
	rLED_colour_mode_max= LED_SwitchMode_TAB[nvs_flash_info.led_user_mode][1];
}

/*****************************************************************************
* Function		: LED_user_init_switch
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_user_mode_switch(void)
{
	if((nvs_flash_info.led_color_mode > rLED_colour_mode_max)&&(nvs_flash_info.led_color_mode != API_COLOUR_SET))				//颜色模式切换保护
		LED_colour_init_switch();
	switch(nvs_flash_info.led_user_mode)
	{
		case LED_USER_CONST:			LED_const_init();					break;
		case LED_USER_DARKEN:			LED_darken_init();				break;
		case LED_USER_BRIGHT:			LED_bright_init();				break;
		case LED_USER_ROLL:				LED_roll_init();					break;
		case LED_USER_VERTICAL:		LED_vertical_init();			break;
		case LED_USER_ROTATE:			LED_rotate_init();				break;
		case LED_USER_RAIN:				LED_rain_init();				break;
		case LED_USER_STAR:				LED_star_init();				break;
		case LED_USER_FLOWER:			LED_flower_init();			break;
		case LED_USER_SPREAD:			LED_spread_init();			break;
		case LED_USER_LASER:			LED_laser_init();				break;
		case LED_USER_RIPPLING:		LED_rippling_init();		break;
		case LED_USER_BREATH:			LED_breath_init();			break;
		case LED_USER_SPECTRUM:		LED_spectrum_init();		break;
		case LED_USER_SPRING:			LED_spring_init();			break;
		case LED_USER_S:					LED_S_init();						break;
		case LED_USER_SNAKE:			LED_snake_init();				break;
		case LED_USER_WIND:				LED_wind_init();				break;
		case LED_USER_GM:					LED_GM_init();					break;
		case LED_USER_SHUTTLE:    LED_shuttle_init();     break;
		case LED_USER_OFF:				LED_off_init();	break;
		case LED_USER_PINWHELL:			LED_PinWhell_init();	break;
		case LED_USER_SPRINGIN:			LED_springIn_init();	break;
		case LED_USER_SPRINGDOUBLE:		LED_springDouble_init();break;
		case LED_USER_GIF: 				LED_Gif_init();	break;		
		default:
			break;
	}
	
}

/*****************************************************************************
* Function		: LED_BaseBuf_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_BaseBuf_Update(uint8_t buf_index,uint8_t colour_index)
{
	RPWM_Base_Buf[buf_index] = LED_BaseColour_TAB[colour_index][0];	
	GPWM_Base_Buf[buf_index] = LED_BaseColour_TAB[colour_index][1];			
	BPWM_Base_Buf[buf_index] = LED_BaseColour_TAB[colour_index][2];
}

/*****************************************************************************
* Function		: LED_const_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_const_init(void)
{
	uint8_t i;
	if(led_mode != LED_CONST_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_CONST_TIME;
		f_LED_speed_update = 1;
		led_mode = LED_CONST_MODE;
		f_enable_darken = 0;
	}
	rLED_lineNO = 0;

	#if LED_API_EN
	if(nvs_flash_info.led_color_mode == API_COLOUR_SET)
	{
		for(rLED_lineNO =0;rLED_lineNO<LED_CIRCLE_TAB_LEN;rLED_lineNO++)
		{
			for(i=0;i<LED_CIRCLE_ONELine_NUM;i++)
			{
				if(nvs_flash_info.colour == API_S_COLOUR)
				{
					RPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]] = nvs_flash_info.rDuty;
					GPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]] = nvs_flash_info.gDuty;
					BPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]] = nvs_flash_info.bDuty;					
				}
				else
				{
					RPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][0];
					GPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][1];
					BPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][2];					
				}
				rPWM_DutyBuf[LED_CIRCLE_TAB[rLED_lineNO][i]] = PWM_MAX;
			}
		}
		return;
	}
	#endif
	if(rLED_lineNO <LED_CIRCLE_TAB_LEN)
	{
		for(i = 0;i<LED_CIRCLE_ONELine_NUM;i++)
		{
			if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
				LED_BaseBuf_Update(LED_CIRCLE_TAB[rLED_lineNO][i],nvs_flash_info.led_color_mode);
			else
			{
				RPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][0];
				GPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][1];
				BPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][2];
			}
			rPWM_DutyBuf[LED_CIRCLE_TAB[rLED_lineNO][i]] = PWM_MAX;
		}
		rLED_lineNO++;
	}
}

/*****************************************************************************
* Function		: LED_const_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_const_design(void)
{
	uint8_t i;

	#if LED_API_EN
	if(nvs_flash_info.led_color_mode == API_COLOUR_SET)
	{
		for(rLED_lineNO =0;rLED_lineNO<LED_CIRCLE_TAB_LEN;rLED_lineNO++)
		{
			for(i=0;i<LED_CIRCLE_ONELine_NUM;i++)
			{
				if(nvs_flash_info.colour == API_S_COLOUR)
				{
					RPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]] = nvs_flash_info.rDuty;
					GPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]] = nvs_flash_info.gDuty;
					BPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]] = nvs_flash_info.bDuty;					
				}
				else
				{
					RPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][0];
					GPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][1];
					BPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][2];					
				}
				rPWM_DutyBuf[LED_CIRCLE_TAB[rLED_lineNO][i]] = PWM_MAX;
			}
		}
		return;
	}
	#endif
	if(rLED_lineNO <LED_CIRCLE_TAB_LEN)
	{
		for(i = 0;i<LED_CIRCLE_ONELine_NUM;i++)
		{
			if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
				LED_BaseBuf_Update(LED_CIRCLE_TAB[rLED_lineNO][i],nvs_flash_info.led_color_mode);
			else
			{
				RPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][0];
				GPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][1];
				BPWM_Base_Buf[LED_CIRCLE_TAB[rLED_lineNO][i]]=LED_MUL_CONST_TAB[rLED_lineNO][2];
			}
			rPWM_DutyBuf[LED_CIRCLE_TAB[rLED_lineNO][i]] = PWM_MAX;
		}
		rLED_lineNO++;
	}

}
/*****************************************************************************
* Function		: LED_snake_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_snake_init(void)
{
	if(led_mode != LED_SNAKE_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_SNAKE_TIME;
		f_LED_speed_update = 1;
		led_mode = LED_SNAKE_MODE;
		rLED_lineNO = 0;
		rLED_index = 0;
		rLED_interMode = 0;
		f_enable_darken = 1;
	}
}

/*****************************************************************************
* Function		: LED_snake_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_snake_design(void)
{
	uint8_t i;

	if(nvs_flash_info.f_LEDMoveLeft)
	{
		if(rLED_index == 0)
			rLED_index = LED_SNAKE_TAB_LEN - 1;
		else
			rLED_index --;
	    i = LED_SNAKE_TAB[rLED_index];	
	    rPWM_DutyBuf[i] = PWM_MAX;
	}
	else
	{
	    i = LED_SNAKE_TAB[rLED_index];	
	    rPWM_DutyBuf[i] = PWM_MAX;		
		rLED_index++;
		if(rLED_index == LED_SNAKE_TAB_LEN)
		{
			rLED_index = 0;
		}
	}
	

	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
		GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
		BPWM_Base_Buf[i] = nvs_flash_info.bDuty;	
	}
	#endif	
	else
	{
		get_random_colour(i);
	}
}
/*****************************************************************************
* Function		: LED_breath_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_breath_init(void)
{
	uint8_t i;
	if(led_mode != LED_BREATH_MODE)
	{
		LED_All_TurnOff();
		rLED_value = PWM_MAX;
		rLED_update_cnt_set = LED_BREATH_TIME;
		f_LED_speed_update = 1;
		led_mode = LED_BREATH_MODE;
		f_enable_darken = 0;        
		rLED_index = 0;
	}
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;                                
		}
	}
	else 
	{
		rLED_interMode = 0;
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,rLED_interMode);
	}
}
/*****************************************************************************
* Function		: LED_breath_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_breath_design(void)
{
	uint8_t i;
	rLED_value = LED_BREATH_TAB[rLED_index];
	rLED_index++;
	if(rLED_index>=LED_BREATH_TAB_LEN)
	{
		rLED_index = 0;
		if(((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))||(nvs_flash_info.led_color_mode == LED_MulColour_MODE))
		{
			rLED_interMode ++;
			for(i=0;i<LED_NUM;i++)
				LED_BaseBuf_Update(i,rLED_interMode);
			if(rLED_interMode>=LED_MulColour_MODE) 
			{
				rLED_interMode = 0;
				for(i=0;i<LED_NUM;i++)
					LED_BaseBuf_Update(i,rLED_interMode);                        
			}	
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = rLED_value;
	}
}

/*****************************************************************************
* Function		: LED_darken_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_darken_init(void)
{
	uint8_t i;
	
	if(led_mode != LED_DARKEN_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_DARKEN_TIME;
		f_LED_speed_update = 1;
		led_mode = LED_DARKEN_MODE;
		f_enable_darken = 0;
		
	}
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
			
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}
	}
	#endif	
	
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = 0;
		rLED_light_index[i] = 0;
	}
}

/*****************************************************************************
* Function		: LED_darken_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_darken_design(void)
{
	uint8_t i;
	for(i=0;i<LED_NUM;i++)
	{
		if((rLED_light_index[i] != (LED_HalfGamma64_TAB_LEN - 1))&&(rLED_light_index[i] != 0x00))
		{
			rLED_light_index[i] --;
			rPWM_DutyBuf[i] = LED_BREATH_TAB[rLED_light_index[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_brigth_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_bright_init(void)
{
	uint8_t i;
	if(led_mode != LED_BRIGHT_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_BRIGHT_TIME;
		f_LED_speed_update = 1;
		led_mode = LED_BRIGHT_MODE;
		f_enable_darken = 0;
	}
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
			
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}
	}
	#endif	
	else
	{
		for(i=0;i<LED_NUM;i++)
		{
			get_random_colour(i);
		}
	}
	
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
		rLED_light_index[i] = LED_HalfGamma64_TAB_LEN - 1;
	}
}

/*****************************************************************************
* Function		: LED_darken_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_bright_design(void)
{
	uint8_t i;
	for(i=0;i<LED_NUM;i++)
	{
		if((rLED_light_index[i] != (LED_HalfGamma64_TAB_LEN - 1))&&(rLED_light_index[i] != 0x00))
		{
			rLED_light_index[i] ++;
			rPWM_DutyBuf[i] = LED_BREATH_TAB[rLED_light_index[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_laser_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_laser_init(void)
{
	uint8_t i;
	if(led_mode != LED_LASER_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_LASER_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_LASER_MODE;
		f_enable_darken = 1;	
		for(i=0;i<LED_COL_NUM;i++)
		{
			rSpread_Area1[i] = rSpread_Area2[i] = 0;
		}
	}
	
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}
	}
	#endif	
}

/*****************************************************************************
* Function		: LED_laser_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_laser_design(void)
{
	uint8_t i,j,k;
	
	for(i = 1;i<LED_COL_NUM;i++)
	{
		rSpread_Area1[i-1] = rSpread_Area1[i];
		rSpread_Area2[LED_COL_NUM- i] = rSpread_Area2[LED_COL_NUM-i-1];
	}
	rSpread_Area1[LED_COL_NUM-1] = 0;
	rSpread_Area2[0] = 0;
	
	for(i=0;i<LED_COL_NUM;i++)
	{
		j = rSpread_Area1[i]|rSpread_Area2[i];
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;	
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				#if LED_API_EN
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
				#endif	
			}
			j>>=1;
		}
	}
}

/*****************************************************************************
* Function		: LED_roll_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_roll_init(void)
{
	uint8_t i,j;
	if(led_mode != LED_ROLL_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_ROLL_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_ROLL_MODE;
		rLED_roll_mode = 0;
		f_enable_darken = 0;
		
		for(i=0;i<LED_COL_NUM;i++)
		{
			LED_DutyIndex[i] = LED_ROLL_INIT_TAB[i];
			for(j=0;j<6;j++)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			}
		}
	}

	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
		LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
		LED_M_roll_init();
}
/*****************************************************************************
* Function		: LED_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_roll_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_COL_NUM;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;		
		}
		else
		{
			if(LED_DutyIndex[i] == 0)
			{
				LED_DutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_DutyIndex[i]--;
		}
		
		for(j=0;j<6;j++)
		{
			rPWM_DutyBuf[LED_POSITION_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_rotate_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_rotate_init(void)
{
	uint8_t i,j;
	if(led_mode != LED_ROTATE_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_ROTATE_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_ROTATE_MODE;
		rLED_roll_mode = 0;
		f_enable_darken = 0;
		
		for(i=0;i<LED_MODE6_TAB_LEN;i++)
		{
			LED_DutyIndex[i] = LED_ROTATE_INIT_TAB[i];
			for(j=0;j<3;j++)
			{
				rPWM_DutyBuf[LED_MODE6_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			}
		}
	}
	
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
		LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
		LED_M_rotate_init();
}

/*****************************************************************************
* Function		: LED_rain_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_rotate_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_MODE6_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;		
		}
		else
		{
			if(LED_DutyIndex[i] == 0)
			{
				LED_DutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_DutyIndex[i]--;
		}

		for(j=0;j<3;j++)
		{
			rPWM_DutyBuf[LED_MODE6_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_vertical_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_vertical_init(void)
{
	uint8_t i,j;
	if(led_mode != LED_VERTICAL_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_VERTICAL_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_VERTICAL_MODE;
		rLED_roll_mode = 0;
		f_enable_darken = 0;
		
		for(i=0;i<6;i++)
		{
			LED_DutyIndex[i] = LED_VERTICAL_INIT_TAB[i];
			for(j=0;j<LED_COL_NUM;j++)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[j][i]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[j][i]);
			}
		}
	}

	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
		LED_M_vertical_init();	
}
/*****************************************************************************
* Function		: LED_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_vertical_design(void)
{
	uint8_t i,j;
	for(i=0;i<6;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;		
		}
		else
		{
			if(LED_DutyIndex[i] == 0)
			{
				LED_DutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_DutyIndex[i]--;
		}
		
		for(j=0;j<LED_COL_NUM;j++)
		{
			rPWM_DutyBuf[LED_POSITION_TAB[j][i]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
				get_random_colour(LED_POSITION_TAB[j][i]);
		}
	}
}

/*****************************************************************************
* Function		: LED_spring_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_spring_init(void)
{
	uint8_t i,j;
	if(led_mode != LED_SPRING_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_SPRING_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_SPRING_MODE;
		rLED_roll_mode = 0;
		f_enable_darken = 0;
		nvs_flash_info.f_LEDMoveLeft = 0;
		for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
		{
			LED_DutyIndex[i] = LED_SPRING_INIT_TAB[i];
			for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
			{
				rPWM_DutyBuf[LED_CIRCLE_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			}
		}
	}
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);	
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
		LED_M_spring_init();	
}

/*****************************************************************************
* Function		: LED_rain_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_spring_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;		
		}
		else
		{
			if(LED_DutyIndex[i] == 0)
			{
				LED_DutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_DutyIndex[i]--;
		}

		for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
		{
			rPWM_DutyBuf[LED_CIRCLE_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_S_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_S_init(void)
{
	uint8_t i,j,k;
	if(led_mode != LED_S_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_S_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_S_MODE;
		f_enable_darken = 1;	
		for(i=0;i<LED_COL_NUM;i++)
		{
			LED_SpreadBuf[i] = LED_S_INIT_TAB[i];
			j = LED_SpreadBuf[i];
			for(k=0;k<6;k++)
			{
				if((j&0x02) == 0x02)
					rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;
				j>>=1;
			}
		}
		f_down_move = 1;
	}
	
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}		
	}
	#endif
	else
	{
		for(i=0;i<LED_COL_NUM;i++)
		{
			j = LED_SpreadBuf[i];
			for(k=0;k<6;k++)
			{
				if((j&0x02) == 0x02)
				{
					rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
					if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
						get_random_colour(LED_POSITION_TAB[i][k]);
				}
				j>>=1;
			}
		}
	}
}

/*****************************************************************************
* Function		: LED_S_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_S_design(void)
{
	uint8_t i,j,k;

	for(i=0;i<9;i++)
	{
		LED_SpreadBuf[i] = LED_SpreadBuf[i+1]; 	
	}

	for(i=LED_COL_NUM-1;i>=9;i--)
	{
		LED_SpreadBuf[i+1] = LED_SpreadBuf[i]; 	
	}
	
	if(f_down_move == 1)
	{
		LED_SpreadBuf[9]<<=1;
		if((LED_SpreadBuf[9]&0x80) == 0x80)
			f_down_move = 0;
	}
	else
	{
		LED_SpreadBuf[9]>>=1;
		if((LED_SpreadBuf[9]&0x01) == 0x01)
			f_down_move = 1;
	}
	
	for(i=0;i<LED_COL_NUM;i++)
	{
		j = (LED_SpreadBuf[i]>>1);
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				#if LED_API_EN
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
				#endif
			}
			j>>=1;
		}
	}
}

#define		BLED_SPREAD_VALUE				100
/*****************************************************************************
* Function		: LED_spread_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_spread_init(void)
{
	uint8_t i;
	if(led_mode != LED_SPREAD_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_SPREAD_TIME;
		f_LED_speed_update = 1;
		led_mode = LED_SPREAD_MODE;
		f_enable_darken = 1;
		for(i=0;i<LED_COL_NUM;i++)
		{
			rSpread_Area1[i] = rSpread_Area2[i] = rSpread_Area3[i] = rSpread_Area4[i] = 0;
		}
	}
	
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}		
	}
	#endif
}

/*****************************************************************************
* Function		: LED_spread_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_spread_design(void)
{
	int8_t i,j,k;
	rSpread_Area1[0] >>=1;
	rSpread_Area4[0] <<=1;	
	for(i = 1;i<LED_COL_NUM;i++)
	{
		rSpread_Area1[i-1] |= rSpread_Area1[i];
		rSpread_Area1[i] >>=1;
		
		rSpread_Area4[i-1] |= rSpread_Area4[i];
		rSpread_Area4[i] <<=1;	
	}
	
	rSpread_Area2[LED_COL_NUM-1] >>=1;
	rSpread_Area3[LED_COL_NUM-1] <<=1;	
	for(i=(LED_COL_NUM-2);i>=0;i--)
	{
		rSpread_Area2[i+1] |= rSpread_Area2[i];
		rSpread_Area2[i] >>=1;
		
		rSpread_Area3[i+1] |= rSpread_Area3[i];
		rSpread_Area3[i] <<=1;	
	}
	
	for(i=0;i<LED_COL_NUM;i++)
	{
		j = (rSpread_Area1[i]|rSpread_Area2[i]|rSpread_Area3[i]|rSpread_Area4[i]);
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				#if LED_API_EN
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
				#endif
			}
			j>>=1;
		}
	}
}

/*****************************************************************************
* Function		: LED_rain_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_rain_init(void)
{
	uint8_t i,j,k;
	if(led_mode != LED_RAIN_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_RAIN_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_RAIN_MODE;
		f_enable_darken = 1;
	}
		
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}		
	}
	#endif	
		
	for(i=0;i<LED_COL_NUM;i++)
	{
		j = rSpread_Area1[i] = LED_SRAIN_INIT_TAB[i];
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				#if LED_API_EN
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
				#endif
			}
			j>>=1;
		}	
	}
}

/*****************************************************************************
* Function		: LED_rain_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_rain_design(void)
{
	uint8_t i,j,k;
	
	rLED_index++;	
	for(i=0;i<LED_COL_NUM;i++)
	{
		rSpread_Area1[i]<<=1;
		if((rSpread_Area1[i]&0x80) == 0x80)
			rSpread_Area1[i] = 0x01;	
		
		j = rSpread_Area1[i];
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
			}
			j>>=1;
		}	
	}
}

/*****************************************************************************
* Function		: LED_wind_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_wind_init(void)
{
	uint8_t i,j,k;
	if(led_mode != LED_WIND_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_WIND_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_WIND_MODE;
		f_enable_darken = 1;
	}
		
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}		
	}
	#endif	
	
	for(i=0;i<LED_COL_NUM;i++)
	{
		j = rSpread_Area1[i] = LED_WIND_INIT_TAB[i];
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				#if LED_API_EN
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
				#endif	
			}
			j>>=1;
		}	
	}
}

/*****************************************************************************
* Function		: LED_wind_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_wind_design(void)
{
	uint8_t i,j,k;
	
	rLED_index++;	
	for(i=0;i<LED_COL_NUM;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			rSpread_Area1[i]<<=1;
			if((rSpread_Area1[i]&0x80) == 0x80)
				rSpread_Area1[i] = 0x01;	
		}
		else
		{
			rSpread_Area1[i]>>=1;
			if(rSpread_Area1[i]== 0x00)
				rSpread_Area1[i] = 0x20;			
		}
		j = rSpread_Area1[i];
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				#if LED_API_EN
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
				#endif
			}
			j>>=1;
		}	
	}
}

/*****************************************************************************
* Function		: LED_spectrum_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_spectrum_init(void)
{
	uint8_t i;
	LED_All_TurnOff();
	f_LED_light = 1;
	rLED_value = PWM_MAX;
	rLED_update_cnt_set = LED_SPECTRUM_TIME;
	f_LED_speed_update = 1;
	led_mode = LED_SPECTRUM_MODE;
	f_enable_darken = 0;	
	rLED_index = 0;
	rIndex_R = 64;
	rIndex_G = 128;
	rIndex_B = 0;
	
	for(i=0;i<LED_NUM;i++)
	{
		RPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rIndex_R];
		GPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rIndex_G];
		BPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rIndex_B];
	}
	
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}

/*****************************************************************************
* Function		: LED_spectrum_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_spectrum_design(void)
{
	uint8_t i;
	rIndex_R++;
	if(rIndex_R>=LED_SPECTRUM_TAB_LEN)
		rIndex_R = 0;
	
	rIndex_G++;
	if(rIndex_G>=LED_SPECTRUM_TAB_LEN)
		rIndex_G = 0;
	
		rIndex_B++;
	if(rIndex_B>=LED_SPECTRUM_TAB_LEN)
		rIndex_B = 0;
	
	for(i=0;i<LED_NUM;i++)
	{
		RPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rIndex_R];
		GPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rIndex_G];
		BPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rIndex_B];
	}
}

/*****************************************************************************
* Function		: LED_flower_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_flower_init(void)
{
	uint8_t i,j;
	uint16_t k;
	LED_All_TurnOff();
	f_LED_light = 1;
	rLED_value = PWM_MAX;
	rLED_update_cnt_set = LED_FLOWER_TIME;
	f_LED_speed_update = 1;
	led_mode = LED_FLOWER_MODE;
	f_enable_darken = 0;	
	rLED_index = 0;
	
	for(i=0;i<LED_NUM;i++)
	{
		rLED_Specturm_index[i] = LED_FLOWER_INIT_TAB[j];
		RPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rLED_Specturm_index[i]];
		k = rLED_Specturm_index[i]+64;
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		GPWM_Base_Buf[i] = LED_SPECTRUM_TAB[k];
		k = rLED_Specturm_index[i]+128;
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		BPWM_Base_Buf[i] = LED_SPECTRUM_TAB[k];
		j++;
		if(j>=6)
			j = 0;
	}
	
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}	
}

/*****************************************************************************
* Function		: LED_flower_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_flower_design(void)
{
	uint8_t i;
	uint16_t k;
	if(nvs_flash_info.f_LEDMoveLeft)
	{
		for(i=0;i<LED_NUM;i++)
		{
			rLED_Specturm_index[i]++;
			if(rLED_Specturm_index[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_Specturm_index[i] -= LED_SPECTRUM_TAB_LEN;
			RPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rLED_Specturm_index[i]];
			
			k = rLED_Specturm_index[i]+64;
			if(k>=LED_SPECTRUM_TAB_LEN)
				k -= LED_SPECTRUM_TAB_LEN;		
			GPWM_Base_Buf[i] = LED_SPECTRUM_TAB[k];

			k = rLED_Specturm_index[i]+128;
			if(k>=LED_SPECTRUM_TAB_LEN)
				k -= LED_SPECTRUM_TAB_LEN;			
			BPWM_Base_Buf[i] = LED_SPECTRUM_TAB[k];
		}
	}
	else
	{
		for(i=0;i<LED_NUM;i++)
		{
			if(rLED_Specturm_index[i] == 0)
				rLED_Specturm_index[i] = LED_SPECTRUM_TAB_LEN-1;
			else
				rLED_Specturm_index[i]--;
			RPWM_Base_Buf[i] = LED_SPECTRUM_TAB[rLED_Specturm_index[i]];
			
			k = rLED_Specturm_index[i]+64;
			if(k>=LED_SPECTRUM_TAB_LEN)
				k -= LED_SPECTRUM_TAB_LEN;		
			GPWM_Base_Buf[i] = LED_SPECTRUM_TAB[k];

			k = rLED_Specturm_index[i]+128;
			if(k>=LED_SPECTRUM_TAB_LEN)
				k -= LED_SPECTRUM_TAB_LEN;			
			BPWM_Base_Buf[i] = LED_SPECTRUM_TAB[k];
		}	
	}
}

/*****************************************************************************
* Function		: LED_M_roll_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_roll_init(void)
{
	uint8_t i,j;
	uint16_t k;
	if(led_mode != LED_M_ROLL_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_M_ROLL_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_M_ROLL_MODE;
		f_enable_darken = 0;
		rIndex_R = 64;
		rIndex_G = 128;
		rIndex_B = 0;
	}

	for(i=0;i<LED_COL_NUM;i++)
	{
		k = rIndex_R+LED_M_ROLL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		rLED_buf[i] = k;
		
		k = rIndex_G+LED_M_ROLL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		gLED_buf[i] = k;
		
		k = rIndex_B+LED_M_ROLL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		bLED_buf[i] = k;
		
		for(j=0;j<6;j++)
		{
			RPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}
/*****************************************************************************
* Function		: LED_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_roll_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_COL_NUM;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			rLED_buf[i]++;
			if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_buf[i] = 0;
			
			gLED_buf[i]++;
			if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				gLED_buf[i] = 0;
			
			bLED_buf[i]++;
			if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				bLED_buf[i] = 0;
		}
		else
		{
			if(rLED_buf[i] == 0)
			{
				rLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rLED_buf[i] --;
			
			if(gLED_buf[i] == 0)
			{
				gLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				gLED_buf[i] --;
			
			if(bLED_buf[i] == 0)
			{
				bLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				bLED_buf[i] --;
		}

		for(j=0;j<6;j++)
		{
			RPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_M_rotate_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_rotate_init(void)
{
	uint8_t i,j;
	uint16_t k;
	LED_All_TurnOff();
	rLED_update_cnt_set = LED_M_ROTATE_TIME;
	f_LED_speed_update = 1;
	rLED_index = 0;
	led_mode = LED_M_ROTATE_MODE;
	f_enable_darken = 0;
	rIndex_R = 64;
	rIndex_G = 128;
	rIndex_B = 0;

	for(i=0;i<LED_MODE6_TAB_LEN;i++)
	{
		k = rIndex_R+LED_M_ROTATE_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		rLED_buf[i] = k;
		
		k = rIndex_G+LED_M_ROTATE_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		gLED_buf[i] = k;
		
		k = rIndex_B+LED_M_ROTATE_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		bLED_buf[i] = k;
		
		for(j=0;j<3;j++)
		{
			RPWM_Base_Buf[LED_MODE6_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_MODE6_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_MODE6_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}
/*****************************************************************************
* Function		: LED_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_rotate_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_MODE6_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			rLED_buf[i]++;
			if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_buf[i] = 0;
			
			gLED_buf[i]++;
			if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				gLED_buf[i] = 0;
			
			bLED_buf[i]++;
			if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				bLED_buf[i] = 0;
		}
		else
		{
			if(rLED_buf[i] == 0)
			{
				rLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rLED_buf[i] --;
			
			if(gLED_buf[i] == 0)
			{
				gLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				gLED_buf[i] --;
			
			if(bLED_buf[i] == 0)
			{
				bLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				bLED_buf[i] --;
		}

		for(j=0;j<3;j++)
		{
			RPWM_Base_Buf[LED_MODE6_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_MODE6_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_MODE6_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_M_spring_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_spring_init(void)
{
	uint8_t i,j;
	uint16_t k;
	LED_All_TurnOff();
	rLED_update_cnt_set = LED_M_SPRING_TIME;
	f_LED_speed_update = 1;
	rLED_index = 0;
	led_mode = LED_M_SPRING_MODE;
	f_enable_darken = 0;
	rIndex_R = 64;
	rIndex_G = 128;
	rIndex_B = 0;

	for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
	{
		k = rIndex_R+LED_M_SPRING_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		rLED_buf[i] = k;
		
		k = rIndex_G+LED_M_SPRING_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		gLED_buf[i] = k;
		
		k = rIndex_B+LED_M_SPRING_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		bLED_buf[i] = k;
		
		for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
		{
			RPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}

/*****************************************************************************
* Function		: LED_M_spring_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_spring_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			rLED_buf[i]++;
			if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_buf[i] = 0;
			
			gLED_buf[i]++;
			if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				gLED_buf[i] = 0;
			
			bLED_buf[i]++;
			if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				bLED_buf[i] = 0;
		}
		else
		{
			if(rLED_buf[i] == 0)
			{
				rLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rLED_buf[i] --;
			
			if(gLED_buf[i] == 0)
			{
				gLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				gLED_buf[i] --;
			
			if(bLED_buf[i] == 0)
			{
				bLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				bLED_buf[i] --;
		}

		for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
		{
			RPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_M_vertical_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_vertical_init(void)
{
	uint8_t i,j;
	uint16_t k;
	if(led_mode != LED_M_VERTICAL_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_M_VERTICAL_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_M_VERTICAL_MODE;
		f_enable_darken = 0;
		rIndex_R = 64;
		rIndex_G = 128;
		rIndex_B = 0;
	}

	for(i=0;i<6;i++)
	{
		k = rIndex_R+LED_M_VERTICAL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		rLED_buf[i] = k;
		
		k = rIndex_G+LED_M_VERTICAL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		gLED_buf[i] = k;
		
		k = rIndex_B+LED_M_VERTICAL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		bLED_buf[i] = k;
		
		for(j=0;j<LED_COL_NUM;j++)
		{
			RPWM_Base_Buf[LED_POSITION_TAB[j][i]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_POSITION_TAB[j][i]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_POSITION_TAB[j][i]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}
/*****************************************************************************
* Function		: LED_M_vertical_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_vertical_design(void)
{
	uint8_t i,j;
	for(i=0;i<6;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			rLED_buf[i]++;
			if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_buf[i] = 0;
			
			gLED_buf[i]++;
			if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				gLED_buf[i] = 0;
			
			bLED_buf[i]++;
			if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				bLED_buf[i] = 0;
		}
		else
		{
			if(rLED_buf[i] == 0)
			{
				rLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rLED_buf[i] --;
			
			if(gLED_buf[i] == 0)
			{
				gLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				gLED_buf[i] --;
			
			if(bLED_buf[i] == 0)
			{
				bLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				bLED_buf[i] --;
		}

		for(j=0;j<LED_COL_NUM;j++)
		{
			RPWM_Base_Buf[LED_POSITION_TAB[j][i]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_POSITION_TAB[j][i]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_POSITION_TAB[j][i]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
}

/*****************************************************************************
* Function		: LED_star_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_star_init(void)
{
	uint8_t i;
	if(led_mode != LED_STAR_MODE)
	{
		rLED_update_cnt_set = LED_STAR_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_STAR_MODE;
		f_enable_darken = 0;
		
		for(i=0;i<LED_NUM;i++)
		{
			rPWM_DutyBuf[i] = LED_STAR_INIT_TAB[i][1];
		}
	}
	
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);	
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
	{
		for(i=0;i<LED_NUM;i++)
		{
			get_random_colour(i);
		}
	}
}

/*****************************************************************************
* Function		: LED_shell_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_star_design(void)
{
	uint8_t i;
	for(i=0;i<LED_NUM;i++)
	{
		if(rPWM_DutyBuf[i] == 0)
		{
			rPWM_DutyBuf[i] = PWM_MAX;
			if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
				get_random_colour(i);
			#if LED_API_EN
			else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
				get_random_colour(i);
			#endif
		}
		else
		{
			rPWM_DutyBuf[i]--;
		}
	}
}

/*****************************************************************************
* Function		: LED_rippling_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_rippling_init(void)
{
	uint8_t i;
	if(led_mode != LED_RIPPLING_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_RIPPLING_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_RIPPLING_MODE;
		f_enable_darken = 0;
		rLED_lineNO = 0;
		for(i=0;i<LED_COL_NUM;i++)
		{
			rSpread_Area1[i] = 0;
			rSpread_Area2[i] = 0;
		}
	}
	
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);	
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
	{
		for(i=0;i<LED_NUM;i++)
		{
			get_random_colour(i);
		}
	}
}

/*****************************************************************************
* Function		: LED_rippling_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_rippling_design(void)
{
	int8_t i,j,k;
	LED_All_TurnOff();	
	
	for(i = 1;i<LED_COL_NUM;i++)
	{
		rSpread_Area1[i-1] = rSpread_Area1[i];
		rSpread_Area2[LED_COL_NUM- i] = rSpread_Area2[LED_COL_NUM-i-1];
	}
	rSpread_Area1[LED_COL_NUM-1] = 0;
	rSpread_Area2[0] = 0;
	
	for(i=0;i<LED_COL_NUM;i++)
	{
		j = rSpread_Area1[i]|rSpread_Area2[i];
		for(k=0;k<6;k++)
		{
			if((j&0x01) == 0x01)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
				if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
					get_random_colour(LED_POSITION_TAB[i][k]);
				#if LED_API_EN
				else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
					get_random_colour(LED_POSITION_TAB[i][k]);
				#endif
			}
			j>>=1;
		}
	}
}

/*****************************************************************************
* Function		: LED_roll_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_s_roll_init(void)
{
	uint8_t i,j;
	if(led_mode != LED_S_ROLL_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_S_ROLL_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_S_ROLL_MODE;
		rLED_roll_mode = 0;
		f_enable_darken = 0;
	}
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
		LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
		
		for(i=0;i<LED_COL_NUM;i++)
		{
			LED_DutyIndex[i] = LED_ROLL_INIT_TAB[i];
			LED_LeftDutyIndex[i] = LED_ROLL_INIT_TAB[i];			
			for(j=0;j<6;j++)
			{
				rPWM_DutyBuf[LED_POSITION_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			}
		}
	}
	else
	{
		LED_M_s_roll_init();
	}
}

/*****************************************************************************
* Function		: LED_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_s_roll_design(void)
{
	uint8_t i,j;
	if(nvs_flash_info.f_LEDMoveLeft)
	{
		for(i=0;i<LED_COL_NUM;i++)
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;		
			
			if(LED_LeftDutyIndex[i] == 0)
			{
				LED_LeftDutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_LeftDutyIndex[i]--;			

			for(j=0;j<6;j++)
			{
				if((j&0x01) == 0x00)
					rPWM_DutyBuf[LED_POSITION_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];		
				else
					rPWM_DutyBuf[LED_POSITION_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_LeftDutyIndex[i]];		
			}
		}	
	}
	else
	{
		for(i=0;i<LED_COL_NUM;i++)
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;		
			
			if(LED_LeftDutyIndex[i] == 0)
			{
				LED_LeftDutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_LeftDutyIndex[i]--;			

			for(j=0;j<6;j++)
			{
				if((j&0x01) == 0x01)
					rPWM_DutyBuf[LED_POSITION_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];		
				else
					rPWM_DutyBuf[LED_POSITION_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_LeftDutyIndex[i]];		
			}
		}		
	}
}

/*****************************************************************************
* Function		: LED_M_s_roll_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_s_roll_init(void)
{
	uint8_t i,j;
	uint16_t k;
	LED_All_TurnOff();
	rLED_update_cnt_set = LED_M_S_ROLL_TIME;
	f_LED_speed_update = 1;
	rLED_index = 0;
	led_mode = LED_M_S_ROLL_MODE;
	f_enable_darken = 0;
	rIndex_R = 64;
	rIndex_G = 128;
	rIndex_B = 0;

	for(i=0;i<LED_COL_NUM;i++)
	{
		k = rIndex_R+LED_M_ROLL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		rLED_buf[i] = k;
		rLED_Leftbuf[i] = k;
		
		k = rIndex_G+LED_M_ROLL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		gLED_buf[i] = k;
		gLED_Leftbuf[i] = k;
		
		k = rIndex_B+LED_M_ROLL_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		bLED_buf[i] = k;
		bLED_Leftbuf[i] = k;
		
		for(j=0;j<6;j++)
		{
			RPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}
/*****************************************************************************
* Function		: LED_M_s_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_M_s_roll_design(void)
{
	uint8_t i,j;
	
	if(nvs_flash_info.f_LEDMoveLeft)
	{
		for(i=0;i<LED_COL_NUM;i++)
		{
			rLED_buf[i]++;
			if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_buf[i] = 0;
			
			gLED_buf[i]++;
			if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				gLED_buf[i] = 0;
			
			bLED_buf[i]++;
			if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				bLED_buf[i] = 0;

			if(rLED_Leftbuf[i] == 0)
			{
				rLED_Leftbuf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rLED_Leftbuf[i] --;
			
			if(gLED_Leftbuf[i] == 0)
			{
				gLED_Leftbuf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				gLED_Leftbuf[i] --;
			
			if(bLED_Leftbuf[i] == 0)
			{
				bLED_Leftbuf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				bLED_Leftbuf[i] --;

			for(j=0;j<6;j++)
			{
				if((j&0x01) == 0x00)
				{
					RPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
					GPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
					BPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];						
				}
				else
				{
					RPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_Leftbuf[i]];
					GPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_Leftbuf[i]];
					BPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_Leftbuf[i]];						
				}
			}
		}
	}
	else
	{
		for(i=0;i<LED_COL_NUM;i++)
		{
			rLED_buf[i]++;
			if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_buf[i] = 0;
			
			gLED_buf[i]++;
			if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				gLED_buf[i] = 0;
			
			bLED_buf[i]++;
			if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				bLED_buf[i] = 0;

			if(rLED_Leftbuf[i] == 0)
			{
				rLED_Leftbuf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rLED_Leftbuf[i] --;
			
			if(gLED_Leftbuf[i] == 0)
			{
				gLED_Leftbuf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				gLED_Leftbuf[i] --;
			
			if(bLED_Leftbuf[i] == 0)
			{
				bLED_Leftbuf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				bLED_Leftbuf[i] --;

			for(j=0;j<6;j++)
			{
				if((j&0x01) == 0x01)
				{
					RPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
					GPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
					BPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];						
				}
				else
				{
					RPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_Leftbuf[i]];
					GPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_Leftbuf[i]];
					BPWM_Base_Buf[LED_POSITION_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_Leftbuf[i]];						
				}
			}
		}
	}	
}

/*****************************************************************************
* Function		: LED_shuttle_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_shuttle_init(void)
{
	uint8_t i;
	if(led_mode != LED_SHUTTLE_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_SHUTTLE_TIME;
		f_LED_speed_update = 1;
		led_mode = LED_SHUTTLE_MODE;
		rLED_lineNO = 0;
		rLED_index = 0;
		rLED_interMode = 0;
		nvs_flash_info.f_LEDMoveLeft = 0;
		f_enable_darken = 1;
	}
	
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}		
	}
	#endif
	else if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
		LED_M_s_roll_init();
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
		LED_M_s_roll_init();
	#endif
}

/*****************************************************************************
* Function		: LED_shuttle_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_shuttle_design(void)
{
	uint8_t i;
	i = LED_POSITION_TAB[rLED_index][0];
	rPWM_DutyBuf[i] = PWM_MAX;
	i = LED_POSITION_TAB[rLED_index][2];
	rPWM_DutyBuf[i] = PWM_MAX;
	i = LED_POSITION_TAB[rLED_index][4];
	rPWM_DutyBuf[i] = PWM_MAX;
	i = LED_POSITION_TAB[LED_COL_NUM-rLED_index-1][1];
	rPWM_DutyBuf[i] = PWM_MAX;
	i = LED_POSITION_TAB[LED_COL_NUM-rLED_index-1][3];
	rPWM_DutyBuf[i] = PWM_MAX;
	i = LED_POSITION_TAB[LED_COL_NUM-rLED_index-1][5];
	rPWM_DutyBuf[i] = PWM_MAX;	
	if(nvs_flash_info.f_LEDMoveLeft)
	{
		if(rLED_index == 0)
			rLED_index = LED_COL_NUM - 1;
		else
			rLED_index --;
	}
	else
	{
		rLED_index++;
		if(rLED_index == LED_COL_NUM)
		{
			rLED_index = 0;
		}
	}

	
	if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
	{
		get_random_colour(LED_POSITION_TAB[rLED_index][0]);
		get_random_colour(LED_POSITION_TAB[rLED_index][2]);
		get_random_colour(LED_POSITION_TAB[rLED_index][4]);
		get_random_colour(LED_POSITION_TAB[LED_COL_NUM-rLED_index][1]);
		get_random_colour(LED_POSITION_TAB[LED_COL_NUM-rLED_index][3]);
		get_random_colour(LED_POSITION_TAB[LED_COL_NUM-rLED_index][5]);
	}
	else if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
	}	
}

/*****************************************************************************
* Function		: LED_off_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_off_init(void)
{
	if(led_mode != LED_OFF_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_OFF_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_OFF_MODE;
		f_enable_darken = 0;
		rLED_lineNO = 0;
	}
}

/*****************************************************************************
* Function		: LED_off_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_off_design(void)
{
	LED_All_TurnOff();
}

/*****************************************************************************
* Function		: LED_reset_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_reset_init(void)
{
	uint8_t i;
	bAPP_LED_Customize = 0;
	f_Bat_Check = 0;
	rOLED_mode = OLED_OFF_MODE;
	LED_All_TurnOff();
	rLED_update_cnt = LED_RESET_TIME;
	rLED_update_cnt_reload = LED_RESET_TIME;	
	rLED_index = 0;
	nvs_flash_info.led_light = 5;
	led_mode = LED_RESET_MODE;
	f_enable_darken = 0;
	rLED_lineNO = 0;
	bmFnMakeFlag = 0;
	nvs_flash_info.led_color_mode = 0x07;
	if(nvs_flash_info.led_onoff )
	{
		nvs_flash_info.led_onoff = 0;
		peripheral_exit_power_save();
	}
	win_lock = 0;
	f_RecordLED = 0;
	nvs_flash_info.f_LEDMoveLeft = 0;
	LED_Light_Update();
	
	for(i=0;i<LED_NUM;i++)
		LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
}

/*****************************************************************************
* Function		: LED_off_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/

__HIGH_CODE
void LED_reset_design(void)
{
	uint8_t i,rKBDelayMode_temp;
	uint8_t temp[256] ={0};
	uint8_t RF_temp[64] ={0};
	if((rLED_lineNO&0x01) == 0x01)
	{
		for(i=0;i<LED_NUM;i++)
			rPWM_DutyBuf[i] = 0;
	}
	else
	{
		for(i=0;i<LED_NUM;i++)
			rPWM_DutyBuf[i] = PWM_MAX;
	}
	rLED_lineNO++;
	if(rLED_lineNO>=6)
	{
            // 按住FN＋ESC，长按3秒，键盘背光绿色闪烁3下，恢复出厂设置
		memcpy(fn_combo, API_FN_RESET_TAB, sizeof(API_FN_RESET_TAB));
		manu_falsh_write_fn_combo(fn_combo);
		memcpy(key_define, API_KEY_RESET_TAB, sizeof(API_KEY_RESET_TAB));
		manu_falsh_write_key_define(key_define);
		memcpy(gamemode, API_GM1_RESET_TAB, sizeof(API_GM1_RESET_TAB));
        manu_falsh_write_gamemode(gamemode);
		tmos_memset(led_effect, 0, 64);
		tmos_memset(led_custom, 0, MANU_FLASH_LED_CUSTOM_SIZE);
		tmos_memset(macro, 0, MANU_FLASH_MACRO_SIZE);
		// memcpy(temp, USER_GM1_ROM_TAB_RESET, sizeof(USER_GM1_ROM_TAB_RESET));
        // EEPROM_ERASE(MANU_GM1_ADDRESS, 0x100);
        // EEPROM_WRITE(MANU_GM1_ADDRESS, temp, 0x100);
		// memcpy(temp, USER_GM2_ROM_TAB_RESET, sizeof(USER_GM2_ROM_TAB_RESET));
        // EEPROM_ERASE(MANU_GM2_ADDRESS, 0x100);
        // EEPROM_WRITE(MANU_GM2_ADDRESS, temp, 0x100);
		// memcpy(temp, USER_GM3_ROM_TAB_RESET, sizeof(USER_GM3_ROM_TAB_RESET));
        // EEPROM_ERASE(MANU_GM3_ADDRESS, 0x100);
        // EEPROM_WRITE(MANU_GM3_ADDRESS, temp, 0x100);
		nvs_flash_info.led_onoff = 0;
		nvs_flash_info.caps_ctrl_mode = FALSE;
		//nvs_flash_info.mac_mode = FALSE;
		nvs_flash_info.led_user_mode = LED_USER_ROLL;
		nvs_flash_info.led_light = USER_LIGHT_DEF;
		nvs_flash_info.led_speed = USER_SPEED_DEF;
		nvs_flash_info.led_color_mode = USER_COLOUR_DEF;
		nvs_flash_info.f_LEDMoveLeft = 0;
		nvs_flash_info.BLED_mode = BLED_USER_MODE_DEF;
		nvs_flash_info.BLED_color = BLED_USER_COLOUR_INDEX;
		nvs_flash_info.rBLED_LightMode = BLED_USER_LIGHT_DEF;
        nvs_flash_info.rBLED_SpeedMode = BLED_USER_SPEED_DEF;
		nvs_flash_info.rOLED_user_mode = OLED_USER_MODE_DEF;
        nvs_flash_info.rOLED_colour_mode = OLED_USER_COLOUR_INDEX;
        nvs_flash_info.rOLED_LightMode = OLED_USER_LIGHT_DEF;
        nvs_flash_info.rOLED_SpeedMode = OLED_USER_SPEED_DEF;
		nvs_flash_info.f_OLEDMoveLeft = 0;
		nvs_flash_info.rOS_mode = 0;
		nvs_flash_info.WHELL_Mode = 0;
		nvs_flash_info.f_OLEDStop = 0;
		nvs_flash_info.BLED_off = 0;
		nvs_flash_info.profile = 0;
		nvs_flash_info.con_intval = 28;
		nvs_flash_info.con_timeout = 600;
		nvs_flash_info.capacitance = 5;
		
#if BLE_RESET 
        if(work_mode == MODE_BT)
		{
			nvs_flash_info.ble_idx = BLE_INDEX_1;
			nvs_flash_info.ble_bond_flag = 0;
			//tmos_memset(nvs_flash_info.ble_irk_flag, 0, 6);
			tmos_memset(nvs_flash_info.ble_addr_type, 0, 5);
			nvs_flash_info.ble_irk_flag[0]++;
			nvs_flash_info.ble_irk_flag[1]++;
			nvs_flash_info.ble_irk_flag[2]++;
			nvs_flash_info.ble_irk_flag[3]++;
			nvs_flash_info.ble_irk_flag[4]++;
			// nvs_flash_store();
			ble.SNVAddr = BLE_SNV_ADDR;
			GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
			ble.SNVAddr = BLE_SNV_ADDR + 0x100;
			GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
			ble.SNVAddr = BLE_SNV_ADDR + 0x200;
			GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
			ble.SNVAddr = BLE_SNV_ADDR + 0x300;
			GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
			ble.SNVAddr = BLE_SNV_ADDR + 0x400;
			GAPBondMgr_SetParameter( GAPBOND_ERASE_ALLBONDS, 0, 0 );
            if(work_mode == MODE_BT)
            {
                if( con_work_mode != BLE_INDEX_1 )
                {
                    access_ctl_process(CTL_MODE_BLE_1);
                    access_ctl_process(CTL_PAIRING);
                }
                else
                {
                    access_ctl_process(CTL_PAIRING);
                }
            }
		}
		
#endif
		nvs_flash_store();
		if(work_mode == MODE_USB)
		{
			manu_wait_usb_ready();
			RF_temp[0] = 0x55;
        	RF_temp[1] = 0xFC;
        	RF_temp[2] = 0x05;
			USB_manufacturer_report(RF_temp,64);
		}
		else if (work_mode == MODE_2_4G)
		{
			RF_temp[0] = 0x91;
			RF_temp[1] = 0x55;
        	RF_temp[2] = 0xFC;
        	RF_temp[3] = 0x05;
			RF_send_data(RF_temp,33);
		}
		LED_All_TurnOff();
		LED_Init();		
		if(work_mode != MODE_USB)
        {  
            Sleep_Mode = gamemode[3];
            PRINT("Sleep_Mode = %d\n",Sleep_Mode);
            keyscan_sleep_update();
            PRINT("$$ %d\n",__LINE__);
        }
		rKBDelayMode_temp = rKBDelayMode;
        rKBDelayMode = gamemode[4];
		if(rKBDelayMode_temp > 1 && rKBDelayMode == 1)
		{
			KEY_SCAN_FREQ  = 8000;
			TMR0_TimerInit(FREQ_SYS / KEY_SCAN_FREQ);
		}
		else if(rKBDelayMode_temp ==  1 && rKBDelayMode > 1)
		{
			KEY_SCAN_FREQ  = 1000;
			TMR0_TimerInit(FREQ_SYS / KEY_SCAN_FREQ);
		}
		if(app_con_status == APP_CON_PAIRING && work_mode == MODE_2_4G)
		{
			access_tran_report(REPORT_CMD_STATE, STATE_RE_CONNECTING);
		}
		if(app_con_status == APP_CON_PAIRING && work_mode == MODE_BT)
		{
			app_con_status = APP_CON_IDEL;		
		}
    }
}




uint8_t rData_rand;
/*****************************************************************************
* Function		: get_random_colour
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/

// 随机初始化标志
static uint8_t rand_initialized = 0;

void get_random_colour(uint8_t index)
{
 	uint8_t i;
// //    // 初始化随机数种子（只需一次）
// //     if (!rand_initialized) {
// //         srand(time(NULL));
// //         rand_initialized = 1;
// //     }
	rand_initialized ++;
	if(rand_initialized >= 255)
	{
		rand_initialized = 0;
	}
    // 生成随机索引
    i = rand_initialized % 7;//LED_ALL_COLOUR_TAB_LEN;

	RPWM_Base_Buf[index]=LED_BaseColour_TAB[i][0];
	GPWM_Base_Buf[index]=LED_BaseColour_TAB[i][1];
	BPWM_Base_Buf[index]=LED_BaseColour_TAB[i][2];
	
}


/*****************************************************************************
* Function		: MaskToIndex
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
uint8_t MaskToIndex(uint8_t data)
{
	if(data == 0x01)
		return 0;
	else if(data == 0x02)
		return 1;
	else if(data == 0x04)
		return 2;
	else if(data == 0x08)
		return 3;
	else if(data == 0x10)
		return 4;
	else if(data == 0x20)
		return 5;
	else if(data == 0x40)
		return 6;
	else if(data == 0x80)
		return 6;
	else
		return 0;
}
/*****************************************************************************
* Function		: LED_GM_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_GM_init(void)
{
	uint8_t i;
	uint32_t rAddr_GM,j;
	if(led_mode != LED_GM_MODE)
	{
		led_mode = LED_GM_MODE;
		f_LED_update = 1;
		f_RecordLED = 0;
		LED_All_TurnOff();
		f_enable_darken = 0;
	}
	if(nvs_flash_info.led_color_mode != API_COLOUR_SET)
	{
		if(rLED_GM_Index == 1)
		{
			EEPROM_READ(MANU_GM1_ADDRESS,rLED_GM_colour,LED_NUM);
		}
		else if(rLED_GM_Index == 2)
		{
			EEPROM_READ(MANU_GM2_ADDRESS,rLED_GM_colour,LED_NUM);
		}
		else if(rLED_GM_Index == 3)
		{
			EEPROM_READ(MANU_GM3_ADDRESS,rLED_GM_colour,LED_NUM);
		}
		
	}
	else
	{
		for(i=0;i<126;i++)
		{
			j = led_custom[i*4];
			if((j&0xFF) == i)
			{
				RPWM_Base_Buf[keyboard_api_led_tab[i]] = led_custom[i*4 + 1];
				GPWM_Base_Buf[keyboard_api_led_tab[i]] = led_custom[i*4 + 2];
				BPWM_Base_Buf[keyboard_api_led_tab[i]] = led_custom[i*4 + 3];
				rPWM_DutyBuf[keyboard_api_led_tab[i]] = PWM_MAX;
			}
			else
				rPWM_DutyBuf[keyboard_api_led_tab[i]] = 0x00;
		}
	}
	f_LED_update = 1;	
}

/*****************************************************************************
* Function		: LED_shell_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_GM_design(void)
{
	uint16_t i;
	uint32_t j;
	if(nvs_flash_info.led_color_mode != API_COLOUR_SET)
	{
		for(i=0;i<LED_NUM;i++)
		{
			if(rLED_GM_colour[i] == 0xFF)
			{	
				rPWM_DutyBuf[i] = 0x00;
			}
			else
			{
				rPWM_DutyBuf[i] = PWM_MAX;
				if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
				{

					LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);
					
						
				}
				else
				{
					LED_BaseBuf_Update(i,rLED_GM_colour[i]);	
		
				}
			}
		}	
	}
	else
	{
		for(i=0;i<126;i++)
		{
			j = led_custom[i*4];
			if((j&0xFF) == i)
			{
				RPWM_Base_Buf[keyboard_api_led_tab[i]] = led_custom[i*4 + 1];
				GPWM_Base_Buf[keyboard_api_led_tab[i]] = led_custom[i*4 + 2];
				BPWM_Base_Buf[keyboard_api_led_tab[i]] = led_custom[i*4 + 3];
				rPWM_DutyBuf[keyboard_api_led_tab[i]] = PWM_MAX;
			}
			else
				rPWM_DutyBuf[keyboard_api_led_tab[i]] = 0x00;
		}
	}
}


/*****************************************************************************
* Function		: LED_Update_Chat
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
__HIGH_CODE
void LED_Update_Chat(void)
{
	if(--rLED_update_cnt == 0)
	{
		rLED_update_cnt = rLED_update_cnt_reload;
		f_LED_update = 1;
	}
}

/*****************************************************************************
* Function		: LED_All_TurnOff
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_All_TurnOff(void)
{
	uint16_t i;
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = 0;
	}
	
}
__HIGH_CODE
void fnKB_LEDDisPlayInit(uint8_t Key_Index,uint8_t KB_Make)
{
	uint8_t i,j,k;
	if(nKB_CR_Code == KEY_WHELL)
		return;
	if(led_mode == LED_DARKEN_MODE)
	{
		i = LED_POS_INDEX_TAB[Key_Index][0];
		j = LED_POS_INDEX_TAB[Key_Index][1];
		i = LED_POSITION_TAB[i][j];
		PRINT("i = %d\n",i);
		if(KB_Make != 0)
		{
			rLED_light_index[i] = LED_HalfGamma64_TAB_LEN - 1;
			if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)	
				get_random_colour(i);
			 else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
			 	get_random_colour(i);
			
		}
		else
		{
			rLED_light_index[i] = LED_HalfGamma64_TAB_LEN - 2;
			
		}
		rPWM_DutyBuf[i] = LED_BREATH_TAB[rLED_light_index[i]];
	}
	else if((led_mode == LED_LASER_MODE)&&(KB_Make != 0))
	{
		j = LED_POS_INDEX_TAB[Key_Index][0];
		i = LED_POS_INDEX_TAB[Key_Index][1];
		
		i = Mask_Table[i];
		rSpread_Area1[j] |= i;
		rSpread_Area2[j] |= i;

		for(i = 1;i<LED_COL_NUM;i++)
		{
			rSpread_Area1[i-1] |= rSpread_Area1[i];                                     
			rSpread_Area2[LED_COL_NUM- i] |= rSpread_Area2[LED_COL_NUM-i-1];
		}
	
		for(i=0;i<LED_COL_NUM;i++)
		{
			j = rSpread_Area1[i]|rSpread_Area2[i];
			for(k=0;k<6;k++)
			{
				if((j&0x01) == 0x01)
				{
					rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;	
					if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
						get_random_colour(LED_POSITION_TAB[i][k]);	
					else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
						get_random_colour(LED_POSITION_TAB[i][k]);	
				}
				j>>=1;
			}
		}
	}
	else if(led_mode == LED_BRIGHT_MODE)
	{
		i = LED_POS_INDEX_TAB[Key_Index][0];
		j = LED_POS_INDEX_TAB[Key_Index][1];
		i = LED_POSITION_TAB[i][j];
		if(KB_Make != 0)
		{
			rLED_light_index[i] = 0;
		}
		else
		{
			rLED_light_index[i] = 1;
			if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
				get_random_colour(i);
			else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
				get_random_colour(i);
		}
		rPWM_DutyBuf[i] = LED_BREATH_TAB[rLED_light_index[i]];
	}
	else if((led_mode == LED_SPREAD_MODE)&&(KB_Make != 0))
	{
		j = LED_POS_INDEX_TAB[Key_Index][0];
		i = LED_POS_INDEX_TAB[Key_Index][1];
		
		i = Mask_Table[i];
		rSpread_Area1[j] = i;
		rSpread_Area2[j] = i;
		rSpread_Area3[j] = i;
		rSpread_Area4[j] = i;	
		
		for(i=0;i<LED_COL_NUM;i++)
		{
			j = (rSpread_Area1[i]|rSpread_Area2[i]|rSpread_Area3[i]|rSpread_Area4[i]);
			for(k=0;k<6;k++)
			{
				if((j&0x01) == 0x01)
				{
					rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
					if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
						get_random_colour(LED_POSITION_TAB[i][k]);
					else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
						get_random_colour(LED_POSITION_TAB[i][k]);
				}
				j>>=1;
			}
		}
	}
	else if((led_mode == LED_GM_MODE)&&(KB_Make != 0))
	{
		if(nKB_CR_Code == KEY_FN)
			return;
		if((f_RecordLED == 1)&(bmFnMakeFlag == 0))
		{
			i = LED_POS_INDEX_TAB[Key_Index][0];
			j = LED_POS_INDEX_TAB[Key_Index][1];
			i = LED_POSITION_TAB[i][j];
			
			if(nvs_flash_info.led_color_mode<LED_MulColour_MODE)
			{
				if(rLED_GM_colour[i] == 0xFF)
					rLED_GM_colour[i] = nvs_flash_info.led_color_mode;
				else
					rLED_GM_colour[i] = 0xFF;
			}
			else
			{
				if(rLED_GM_colour[i] == 0xFF)
					rLED_GM_colour[i] = 0;
				else
					rLED_GM_colour[i]++;
				if(rLED_GM_colour[i] >=8)
					rLED_GM_colour[i] = 0xFF;		
			}
			f_LED_update = 1;		
		}
	}
	else if((led_mode == LED_RIPPLING_MODE)&&(KB_Make != 0))
	{
		j = LED_POS_INDEX_TAB[Key_Index][0];
		i = LED_POS_INDEX_TAB[Key_Index][1];
		
		rSpread_Area1[j] = 0x3F;
		rSpread_Area2[j] = 0x3F;
		
		for(i=0;i<LED_COL_NUM;i++)
		{
			j = rSpread_Area1[i]|rSpread_Area2[i];
			for(k=0;k<6;k++)
			{
				if((j&0x01) == 0x01)
				{
					rPWM_DutyBuf[LED_POSITION_TAB[i][k]] = PWM_MAX;		
					if(nvs_flash_info.led_color_mode == LED_MulColour_MODE)
						get_random_colour(LED_POSITION_TAB[i][k]);
					else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_M_COLOUR))
						get_random_colour(LED_POSITION_TAB[i][k]);					
				}
				j>>=1;
			}
		}
	}
}

uint8_t pinWhell_buf[30] = {0};
void LED_PinWhell_init(void)
{
	uint8_t i,j=0,k=0;
	
	if(led_mode != LED_PINWHELL_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_PINWHELL_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_PINWHELL_MODE;
		f_enable_darken = 0;
	}
	

	memset(rPWM_DutyBuf,PWM_MAX,LED_NUM);
	memset(pinWhell_buf,0,30);
	for(i = 0;i <= LED_PINWHELL_TAB_LEN;i++)
	{
		if(LED_PINWHELL_TAB[i] != LED_REC)
		{
			RPWM_Base_Buf[LED_PINWHELL_TAB[i]] = SPECTRUM_COLOUR_TAB[j][0];
			GPWM_Base_Buf[LED_PINWHELL_TAB[i]] = SPECTRUM_COLOUR_TAB[j][1];
			BPWM_Base_Buf[LED_PINWHELL_TAB[i]] = SPECTRUM_COLOUR_TAB[j][2];
		}
		if(LED_PINWHELL_TAB[i] == LED_REC)
		{
			pinWhell_buf[k] = j;
			k++;
			if(j<126)
				j+=6;
			else
				j+=5;
		}
	}
}

void LED_PINWhell_design(void)
{
	uint8_t i,j=0;
	memset(rPWM_DutyBuf,PWM_MAX,LED_NUM);
	for(i = 0; i < 30 ;i ++)
	{
		if(nvs_flash_info.f_LEDMoveLeft == 1)
		{
			pinWhell_buf[i]++;
			if(pinWhell_buf[i]>=LED_SPECTRUM_TAB_LEN)
				pinWhell_buf[i] = 0;
		}
		else
		{
			if(pinWhell_buf[i] == 0)
			{
				pinWhell_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				pinWhell_buf[i] --;		
		}
	}
	
	for(i=0;i<=LED_PINWHELL_TAB_LEN;i++)
	{
		if(LED_PINWHELL_TAB[i] != LED_REC && j<30)
		{
			RPWM_Base_Buf[LED_PINWHELL_TAB[i]] = SPECTRUM_COLOUR_TAB[pinWhell_buf[j]][0];
			GPWM_Base_Buf[LED_PINWHELL_TAB[i]] = SPECTRUM_COLOUR_TAB[pinWhell_buf[j]][1];
			BPWM_Base_Buf[LED_PINWHELL_TAB[i]] = SPECTRUM_COLOUR_TAB[pinWhell_buf[j]][2];
		}
		if(LED_PINWHELL_TAB[i] == LED_REC)
		{
			j++;
		}	
	}
}

void LED_springIn_init(void)
{
	uint8_t i,j;
	if(led_mode != LED_SPRING_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_SPRING_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_SPRINGIN_MODE;
		rLED_roll_mode = 0;
		f_enable_darken = 0;

		for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
		{
			LED_DutyIndex[i] = LED_SPRING_INIT_TAB[i];
			for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
			{
				rPWM_DutyBuf[LED_CIRCLE_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			}
		}
	}
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);	
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
		LED_M_springIn_init();	
}

/*****************************************************************************
* Function		: LED_springIn_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_springDouble_init(void)
{
	uint16_t i;
	uint8_t j;
	if(led_mode != LED_SPRINGDOUBLE_MODE)
	{
		LED_All_TurnOff();
		rLED_update_cnt_set = LED_SPRINGDOUBLE_TIME;
		f_LED_speed_update = 1;
		rLED_index = 0;
		led_mode = LED_SPRINGDOUBLE_MODE;
		rLED_roll_mode = 0;
		f_enable_darken = 0;

		for(i=0;i<LED_CIRCLEDOUBLE_TAB_LEN;i++)
		{
			LED_DutyIndex[i] = LED_SPRING_INIT_TAB[i];
			for(j=0;j<LED_CIRCLEDOUBLE_ONELine_NUM;j++)
			{
				rPWM_DutyBuf[LED_CIRCLEDOUBLE_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			}
		}
	}
	if(nvs_flash_info.led_color_mode < LED_MulColour_MODE)
	{
		for(i=0;i<LED_NUM;i++)
			LED_BaseBuf_Update(i,nvs_flash_info.led_color_mode);	
	}
	#if LED_API_EN
	else if((nvs_flash_info.led_color_mode == API_COLOUR_SET)&&(nvs_flash_info.colour == API_S_COLOUR))
	{
		for(i=0;i<LED_NUM;i++)
		{
			RPWM_Base_Buf[i] = nvs_flash_info.rDuty;
			GPWM_Base_Buf[i] = nvs_flash_info.gDuty;
			BPWM_Base_Buf[i] = nvs_flash_info.bDuty;				
		}	
	}
	#endif
	else
		LED_M_springDouble_init();	
}


void LED_springDouble_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_CIRCLEDOUBLE_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;		
		}
		else
		{
			if(LED_DutyIndex[i] == 0)
			{
				LED_DutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_DutyIndex[i]--;
		}

		for(j=0;j<LED_CIRCLEDOUBLE_ONELine_NUM;j++)
		{
			rPWM_DutyBuf[LED_CIRCLEDOUBLE_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
			LED_BaseBuf_Update(LED_CIRCLEDOUBLE_TAB[i][j],nvs_flash_info.led_color_mode);	
		}
	}
}

/*****************************************************************************
* Function		: LED_rain_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_springIn_design(void)
{
	uint8_t i,j;
	PRINT("4\n");
	for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			if(LED_DutyIndex[i] == 0)
			{
				LED_DutyIndex[i] = (LED_ROLL_DUTY_TAB_LEN - 1);
			}
			else
				LED_DutyIndex[i]--;
		}
		else
		{
			LED_DutyIndex[i]++;
			if(LED_DutyIndex[i]>=LED_ROLL_DUTY_TAB_LEN)
				LED_DutyIndex[i] = 0;				
		}
		for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
		{
			rPWM_DutyBuf[LED_CIRCLE_TAB[i][j]] = LED_ROLL_DUTY_TAB[LED_DutyIndex[i]];
		}
	}
}

void LED_M_springIn_init(void)
{
	uint8_t i,j;
	uint16_t k;
	LED_All_TurnOff();
	rLED_update_cnt_set = LED_M_SPRINGIN_TIME;
	f_LED_speed_update = 1;
	rLED_index = 0;
	led_mode = LED_M_SPRINGIN_MODE;
	f_enable_darken = 0;
	rIndex_R = 64;
	rIndex_G = 128;
	rIndex_B = 0;

	for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
	{
		k = rIndex_R+LED_M_SPRING_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		rLED_buf[i] = k;
		
		k = rIndex_G+LED_M_SPRING_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		gLED_buf[i] = k;
		
		k = rIndex_B+LED_M_SPRING_INIT_TAB[i];
		if(k>=LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		bLED_buf[i] = k;
		
		for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
		{
			RPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}

uint8_t springdoubleBuf[6];
void LED_M_springDouble_init(void)
{
	uint16_t i;
	uint8_t j;
	uint16_t k;
	LED_All_TurnOff();
	rLED_update_cnt_set = LED_M_SPRINGDOUBLE_TIME;
	f_LED_speed_update = 1;
	rLED_index = 0;
	led_mode = LED_M_SPRINGDOUBLE_MODE;
	f_enable_darken = 0;
	// rIndex_R = 64;
	// rIndex_G = 128;
	// rIndex_B = 0;
	springdoubleBuf[0] = 0;
	springdoubleBuf[1] = 10;
	springdoubleBuf[2] = 20;
	springdoubleBuf[3] = 30;
	springdoubleBuf[4] = 40;
	springdoubleBuf[5] = 50;
	for(i=0;i<LED_CIRCLEDOUBLE_TAB_LEN;i++)
	{	

		// k = rIndex_R+LED_M_SPRING_INIT_TAB[i];
		// if(k>=LED_SPECTRUM_TAB_LEN)
		// 	k -= LED_SPECTRUM_TAB_LEN;
		// rLED_buf[i] = k;
		
		// k = rIndex_G+LED_M_SPRING_INIT_TAB[i];
		// if(k>=LED_SPECTRUM_TAB_LEN)
		// 	k -= LED_SPECTRUM_TAB_LEN;
		// gLED_buf[i] = k;
		
		// k = rIndex_B+LED_M_SPRING_INIT_TAB[i];
		// if(k>=LED_SPECTRUM_TAB_LEN)
		// 	k -= LED_SPECTRUM_TAB_LEN;
		// bLED_buf[i] = k;
		
		for(j=0;j<LED_CIRCLEDOUBLE_ONELine_NUM;j++)
		{
			RPWM_Base_Buf[LED_CIRCLEDOUBLE_TAB[i][j]] = SPECTRUM_COLOUR_TAB[springdoubleBuf[i]][0];
			GPWM_Base_Buf[LED_CIRCLEDOUBLE_TAB[i][j]] = SPECTRUM_COLOUR_TAB[springdoubleBuf[i]][1];
			BPWM_Base_Buf[LED_CIRCLEDOUBLE_TAB[i][j]] = SPECTRUM_COLOUR_TAB[springdoubleBuf[i]][2];	
		}
	}
	for(i=0;i<LED_NUM;i++)
	{
		rPWM_DutyBuf[i] = PWM_MAX;
	}
}

void LED_M_springDouble_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_CIRCLEDOUBLE_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft == 1)
		{
			springdoubleBuf[i]++;
			if(springdoubleBuf[i]>=LED_SPECTRUM_TAB_LEN)
				springdoubleBuf[i] = 0;
		}
		else
		{
			if(springdoubleBuf[i] == 0)
			{
				springdoubleBuf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				springdoubleBuf[i] --;		
		}
		// if(nvs_flash_info.f_LEDMoveLeft)
		// {
		// 	rLED_buf[i]++;
		// 	if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
		// 		rLED_buf[i] = 0;
			
		// 	gLED_buf[i]++;
		// 	if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
		// 		gLED_buf[i] = 0;
			
		// 	bLED_buf[i]++;
		// 	if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
		// 		bLED_buf[i] = 0;
		// }
		// else
		// {
		// 	if(rLED_buf[i] == 0)
		// 	{
		// 		rLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
		// 	}
		// 	else
		// 		rLED_buf[i] --;
			
		// 	if(gLED_buf[i] == 0)
		// 	{
		// 		gLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
		// 	}
		// 	else
		// 		gLED_buf[i] --;
			
		// 	if(bLED_buf[i] == 0)
		// 	{
		// 		bLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
		// 	}
		// 	else
		// 		bLED_buf[i] --;
		// }

		for(j=0;j<LED_CIRCLEDOUBLE_ONELine_NUM;j++)
		{
			RPWM_Base_Buf[LED_CIRCLEDOUBLE_TAB[i][j]] = SPECTRUM_COLOUR_TAB[springdoubleBuf[i]][0];
			GPWM_Base_Buf[LED_CIRCLEDOUBLE_TAB[i][j]] = SPECTRUM_COLOUR_TAB[springdoubleBuf[i]][1];
			BPWM_Base_Buf[LED_CIRCLEDOUBLE_TAB[i][j]] = SPECTRUM_COLOUR_TAB[springdoubleBuf[i]][2];
		}
	}
}


void LED_M_springIn_design(void)
{
	uint8_t i,j;
	for(i=0;i<LED_CIRCLE_TAB_LEN;i++)
	{
		if(nvs_flash_info.f_LEDMoveLeft)
		{
			if(rLED_buf[i] == 0)
			{
				rLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rLED_buf[i] --;
			
			if(gLED_buf[i] == 0)
			{
				gLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				gLED_buf[i] --;
			
			if(bLED_buf[i] == 0)
			{
				bLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				bLED_buf[i] --;
		}
		else
		{
			rLED_buf[i]++;
			if(rLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				rLED_buf[i] = 0;
			
			gLED_buf[i]++;
			if(gLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				gLED_buf[i] = 0;
			
			bLED_buf[i]++;
			if(bLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
				bLED_buf[i] = 0;
		}

		for(j=0;j<LED_CIRCLE_ONELine_NUM;j++)
		{
			RPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[rLED_buf[i]];
			GPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[gLED_buf[i]];
			BPWM_Base_Buf[LED_CIRCLE_TAB[i][j]] = LED_SPECTRUM_TAB[bLED_buf[i]];
		}
	}
}

void LED_Gif_init()
{
	if(led_mode != LED_GIF_MODE)
	{
		led_mode = LED_GIF_MODE;
		f_LED_update = 1;
		f_RecordLED = 0;
		rLED_GifFpsIndex = 0;
		LED_All_TurnOff();
		LED_GetGifData();
		f_enable_darken = 0;
	}
}

void LED_Gif_design()
{
	uint8_t i,j,m;
	uint8_t k = 0;
	uint8_t Gif_data[9] = {255,192,128,87,33,87,128,192,255};
	if(rLED_Gif_data == 0)
	{
		if(rLED_GifFpsIndex < rLED_GifFps)
		{ 
			for(i = 0; i < LED_SNAKE_TAB_LEN ; i++)
			{
				j = LED_SNAKE_TAB[i];
				rPWM_DutyBuf[j] = PWM_MAX;
				RPWM_Base_Buf[j] = 0;
				GPWM_Base_Buf[j] = 0xff;
				BPWM_Base_Buf[j] = 0xff;
				for(m = 0; m < LED_GIFLOVE_TAB_LEN; m++)
				{
					if(j == LED_GIFLOVE_TAB[m])
					{
						RPWM_Base_Buf[j] = Gif_data[rLED_GifFpsIndex];
						GPWM_Base_Buf[j] = 0;
						BPWM_Base_Buf[j] = 0;
					}
				}
			}
			rLED_GifFpsIndex++;
		}
		else
		{
			LED_GetGifData();
		}
	}
	else
	{

		if(rLED_GifFpsIndex >= rLED_GifFps  )
		{
			LED_GetGifData();
			
		}
		{
			uint16_t temp ;
			temp = rLED_GifFpsIndex*(LED_GIF_TAB_LEN)*3 % 4;
			FLASH_ROM_READ(IMAGE_USER_START_ADD+(rLED_GifFpsIndex*(LED_GIF_TAB_LEN)*3 - temp)+4,ExtFlash_DataBuf,(LED_GIF_TAB_LEN+temp)*3);
			for(i = 0; i < LED_GIF_TAB_LEN ; i++)
			{
				j = LED_GIF_TAB[i];
				rPWM_DutyBuf[j] = PWM_MAX;
				RPWM_Base_Buf[j] = ExtFlash_DataBuf[i*3+0 + temp];
				GPWM_Base_Buf[j] = ExtFlash_DataBuf[i*3+1 + temp];
				BPWM_Base_Buf[j] = ExtFlash_DataBuf[i*3+2 + temp];
			}
			rLED_GifFpsIndex++;
		}
	}
}


void LED_GetGifData()
{
	FLASH_ROM_READ(IMAGE_USER_START_ADD,ExtFlash_DataBuf,4);
	rLED_GifFpsIndex = 0;
	rLED_GifFps = ExtFlash_DataBuf[0] | (ExtFlash_DataBuf[1]<<8);
	rLED_GifSpeed = ExtFlash_DataBuf[2] | (ExtFlash_DataBuf[3]<<8);
	f_LED_speed_update = 1;
	LED_Speed_Update();
	//非法数据时
	if(ExtFlash_DataBuf[0] == 0xA9 && ExtFlash_DataBuf[1] == 0xBD)
	{
		rLED_Gif_data = 0;		//含有非法数据
		rLED_GifFpsIndex = 0;
		rLED_GifFps = 9;
		rLED_GifSpeed = 19;
		f_LED_speed_update = 1;
		LED_Speed_Update();
	}
	else
	{
		rLED_Gif_data = 1;		//含有合法数据
	}
}

__HIGH_CODE
uint8_t LED_GetUser(uint8_t index)
{
	if(index == 0xFF)
		return LED_USER_GIF;
	else if(index == 0x80)
		return LED_USER_GM;
	return LED_APISwitch_Tab[index];
}

uint8_t LED_GetUserIndex(uint8_t led_user)
{
	uint8_t i= 0;
	if(led_user == LED_USER_GIF)
		return 0xff;
	for(i=0;i<LED_APISwitch_Tab_LEN;i++)
	{
		if(led_user == LED_APISwitch_Tab[i])
			return i;
	}
	return 0x00;
}

//填充RF
uint8_t LED_SetRFUpdate(uint8_t led_index,uint8_t r , uint8_t g,uint8_t b,uint8_t cur_index)
{
	uint8_t i;
	uint16_t rgb565Data;

	if(led_index == cur_index)
	{
		rgb565Data = KB_rgbTo565(r,g,b);
		KB_RFLedData[i * 2] = (rgb565Data >> 8);
		KB_RFLedData[i * 2 + 1] = (rgb565Data&0xff);
		return 1;
	}
	return 0;
}

uint16_t KB_rgbTo565(uint8_t r , uint8_t g,uint8_t b)
{
	uint16_t r5 = (r >> 3) & 0x1F;  // 提取R的5个最高有效位
    uint16_t g6 = (g >> 2) & 0x3F;  // 提取G的6个最高有效位
    uint16_t b5 = (b >> 3) & 0x1F;  // 提取B的5个最高有效位
    
    // 组合成16位RGB565值 (R5 << 11 | G6 << 5 | B5)
    return (r5 << 11) | (g6 << 5) | b5;
}
