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
#include "stdlib.h"
#include "OLED_display.h"
#include "LED_Code.h"
#include "OLED_Code.h"
#include "LED_Display.h"
#include "key_function.h"
#include "keyscan.h"
#include "nvs_flash.h"
/*_____ D E C L A R A T I O N S ____________________________________________*/
uint8_t f_OLED_update;
uint8_t rOLED_mode;
uint16_t rOLED_update_cnt_reload;
uint16_t rOLED_update_cnt;
uint16_t rOLED_buf[OLED_NUM];
uint8_t gOLED_buf[OLED_NUM];
uint8_t OLED_DutyIndex[OLED_NUM];
uint8_t ROPWM_Base_Buf[OLED_NUM];
uint8_t GOPWM_Base_Buf[OLED_NUM];
uint8_t BOPWM_Base_Buf[OLED_NUM];
uint8_t rOPWM_DutyBuf[OLED_NUM];
uint8_t RGB_Indexbuf[OLED_NUM];
uint8_t f_RGB_index;
uint8_t F_OPWM_Index;
uint8_t rOLED_LightParam;
uint8_t rOLED_index;
uint8_t rODarkenCnt;
uint8_t f_OdarkenIrq;
uint8_t f_enable_Odarken;
uint8_t f_update_Opwmbuf;
uint8_t rOLED_SpeedParam;
uint8_t	rOLED_LightParam;
uint16_t rOLED_update_cnt_set;
uint8_t rOLED_colour_mode_max;
uint8_t rOLED_Index;
uint8_t rOLED_ROLL[16];
uint8_t rOLED_Cnt;
uint16_t rOLED_ShiftBuf;
uint8_t f_Logo_Off;

uint8_t rOLED_interMode;

void OLED_iPWMBuf_Update(void);
void OLED_const_design(void);
void OLED_breath_design(void);
void OLED_spectrum_design(void);
void OLED_roll_design(void);
void OLED_spring_design(void);
void OLED_rotate_design(void);
void OLED_M_roll_design(void);
void OLED_M_spring_design(void);
void OLED_M_rotate_design(void);
void OLED_M_snake_design(void);
void OLED_M_breath_design(void);
void OLED_off_design(void);
void OLED_test_design(void);
void OLED_All_darken(void);
void OLED_Speed_Update(void);
void OLED_All_TurnOff(void);
#define		ODARKEN_CNT			4
/*_____ M A C R O S ________________________________________________________*/

/*_____ F U N C T I O N S __________________________________________________*/
/*****************************************************************************
* Function		: OLED_Init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_Init(void)
{
	OLED_All_TurnOff();
	f_Logo_Off = 0;
}
/*****************************************************************************
* Function		: OLED_All_darken
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_All_darken(void)
{
	uint8_t i;
	if(f_enable_Odarken)
	{
		for(i=0;i<OLED_NUM;i++)
		{
			if(rOPWM_DutyBuf[i]>0)
			{
				rOPWM_DutyBuf[i]--;
			}
		}
	}	
}

/*****************************************************************************
* Function		: OLED_Display
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_Display(void)
{
	if(f_OdarkenIrq)
	{
		f_OdarkenIrq = 0;
		OLED_All_darken();
		f_update_Opwmbuf = 1;
	}
	if(f_OLED_update)
	{
		f_OLED_update = 0;
		switch(rOLED_mode)
		{
			case OLED_M_ROLL_MODE:		OLED_M_roll_design();		break;
			case OLED_BREATH_MODE:		OLED_breath_design();		break;
			case OLED_SPECTRUM_MODE:	OLED_spectrum_design();	break;
			case OLED_CONST_MODE:			OLED_const_design();		break;
			case OLED_M_SNAKE_MODE:		OLED_M_snake_design();	break;
			case OLED_OFF_MODE:				OLED_off_design();			break;
			default:		break;
		}
		f_update_Opwmbuf = 1;
	}
	if(f_update_Opwmbuf)
	{
		OLED_iPWMBuf_Update();	
	}
}

/*****************************************************************************
* Function		: User_mode_switch
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_iPWMBuf_Update(void)
{
	uint8_t i,j;

    for(j =0;j<OLED_LINE_TAB_LEN;j++)
	{
		i = OLED_LINE_TAB[j][0];
		if((!fLED_LVD && !nvs_flash_info.led_onoff)&&(nvs_flash_info.f_OLEDStop==0))
		{
			RGB_data_light[i*3] = ((GOPWM_Base_Buf[j]*rOPWM_DutyBuf[j]*rOLED_LightParam)>>16);
			RGB_data_light[i*3 + 1] = ((ROPWM_Base_Buf[j]*rOPWM_DutyBuf[j]*rOLED_LightParam)>>16);
			RGB_data_light[i*3 + 2] = ((BOPWM_Base_Buf[j]*rOPWM_DutyBuf[j]*rOLED_LightParam)>>16);					
		}
		else 
		{
			RGB_data_light[i*3] = 0;
			RGB_data_light[i*3 + 1]  = 0;
			RGB_data_light[i*3 + 2] = 0;					
		}
		i = OLED_LINE_TAB[j][1];	
		if((!fLED_LVD && !nvs_flash_info.led_onoff)&&(nvs_flash_info.f_OLEDStop==0))
		{
			RGB_data_light[i*3] = ((GOPWM_Base_Buf[j]*rOPWM_DutyBuf[j]*rOLED_LightParam)>>16);
			RGB_data_light[i*3 + 1] = ((ROPWM_Base_Buf[j]*rOPWM_DutyBuf[j]*rOLED_LightParam)>>16);
			RGB_data_light[i*3 + 2] = ((BOPWM_Base_Buf[j]*rOPWM_DutyBuf[j]*rOLED_LightParam)>>16);					
		}
		else 
		{
			RGB_data_light[i*3] = 0;
			RGB_data_light[i*3 + 1]  = 0;
			RGB_data_light[i*3 + 2] = 0;					
		}		
	}


}
	


/*****************************************************************************
* Function		: User_mode_switch
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
 void OLED_user_mode_switch(void)
{
	if(nvs_flash_info.rOLED_user_mode>OLED_USER_NUM)
	{
		//rOLED_user_mode = *(volatile uint8_t *)(ROM_USER_ADDR+6);	
	}
	
	switch(nvs_flash_info.rOLED_user_mode)
	{
		case OLED_USER_ROLL:			OLED_M_roll_init();		break;
		case OLED_USER_SPECTRUM:		OLED_spectrum_init();	break;
		// case 2:	nvs_flash_info.rOLED_colour_mode = 6;	OLED_const_init();		break;
		// case 3: nvs_flash_info.rOLED_colour_mode = 0;   OLED_const_init();	   break;
		// case 4:	nvs_flash_info.rOLED_colour_mode = 7;   OLED_const_init(); break;
		// case 5:	nvs_flash_info.rOLED_colour_mode = 3;   OLED_const_init(); break;
		// case 6:	nvs_flash_info.rOLED_colour_mode = 1;   OLED_const_init(); break;
		// case 7:	nvs_flash_info.rOLED_colour_mode = 5;   OLED_const_init(); break;
		// case 8:	nvs_flash_info.rOLED_colour_mode = 2;   OLED_const_init(); break;						    
		case OLED_USER_CONST:			OLED_const_init();	break;
		case OLED_USER_BREATH:			OLED_breath_init();		break;
		case OLED_USER_OFF:				OLED_off_init();			break;
		default:	
			break;
	}
}

/*****************************************************************************
* Function		: OLED_colour_mode_switch
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_colour_mode_switch(void)
{
	nvs_flash_info.rOLED_colour_mode = OLED_SwitchMode_TAB[nvs_flash_info.rOLED_user_mode][0];
	rOLED_colour_mode_max = OLED_SwitchMode_TAB[nvs_flash_info.rOLED_user_mode][1];
}
/*****************************************************************************
* Function		: OLED_BaseBuf_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_BaseBuf_Update(uint8_t buf_index,uint8_t colour_index)
{
	ROPWM_Base_Buf[buf_index] = OLED_BaseColour_TAB[colour_index][0];	
	GOPWM_Base_Buf[buf_index] = OLED_BaseColour_TAB[colour_index][1];			
	BOPWM_Base_Buf[buf_index] = OLED_BaseColour_TAB[colour_index][2];
}
/*****************************************************************************
* Function		: OLED_const_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_const_init(void)
{
	uint8_t i;
	rOLED_mode = OLED_CONST_MODE;
	rOLED_update_cnt_set = OLED_CONST_TIME;
	OLED_Speed_Update();
	F_OPWM_Index = 0;
	rOLED_index = 0;
	f_enable_Odarken = 0;

	f_RGB_index = 0;
	for(i=0;i<OLED_NUM;i++)
	{
		OLED_BaseBuf_Update(i,nvs_flash_info.rOLED_colour_mode);
		rOPWM_DutyBuf[i] = PWM_MAX;
	}	
}

/*****************************************************************************
* Function		: OLED_const_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_const_design(void)
{
	uint8_t i;

	for(i=0;i<OLED_NUM;i++)
	{
		rOPWM_DutyBuf[i] = PWM_MAX;
	}
}
	
/*****************************************************************************
* Function		: OLED_breath_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_M_breath_init(void)
{
	uint8_t i;
	if(rOLED_mode != OLED_M_BREATH_MODE)
		rOLED_index = 0;
	rOLED_mode = OLED_M_BREATH_MODE;
	rOLED_update_cnt_set = OLED_BREATH_TIME;
	OLED_Speed_Update();
	F_OPWM_Index = 1;
	f_enable_Odarken = 0;
	{
		f_RGB_index = 0;
		for(i=0;i<OLED_NUM;i++)
		{
			RGB_Indexbuf[i] = nvs_flash_info.rOLED_colour_mode;
			rOPWM_DutyBuf[i] = 0x00;
		}		
	}
}

/*****************************************************************************
* Function		: OLED_breath_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_M_breath_design(void)
{
	uint8_t i;
	rOLED_index ++;
	if(rOLED_index>=LED_BREATH_TAB_LEN)
	{
		rOLED_index = 0;	
		nvs_flash_info.rOLED_colour_mode++;
		if(nvs_flash_info.rOLED_colour_mode>=OLED_MulColour_MODE)		
			nvs_flash_info.rOLED_colour_mode = 0;
	}
	
	for(i=0;i<OLED_NUM;i++)
	{
		RGB_Indexbuf[i] = nvs_flash_info.rOLED_colour_mode;
		rOPWM_DutyBuf[i] = LED_BREATH_TAB[rOLED_index];;
	}	
}

/*****************************************************************************
* Function		: OLED_breath_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_breath_init(void)
{
	uint8_t i;
	if(rOLED_mode != OLED_BREATH_MODE)
		rOLED_index = 0;
	rOLED_mode = OLED_BREATH_MODE;
	rOLED_update_cnt_set = OLED_BREATH_TIME;
	OLED_Speed_Update();
	F_OPWM_Index = 1;
	f_enable_Odarken = 0;
	
	f_RGB_index = 0;
	if(nvs_flash_info.rOLED_colour_mode < OLED_MulColour_MODE)
	{
		for(i=0;i<OLED_NUM;i++)
			OLED_BaseBuf_Update(i,nvs_flash_info.rOLED_colour_mode);
	}	
	// if(nvs_flash_info.rOLED_colour_mode >= OLED_MulColour_MODE)
	// 	nvs_flash_info.rOLED_colour_mode = 0;
}

/*****************************************************************************
* Function		: OLED_breath_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_breath_design(void)
{
	uint8_t i;
	rOLED_index ++;
	if(rOLED_index>=LED_BREATH_TAB_LEN)
	{
		rOLED_index = 0;
		rOLED_interMode += 1;
		if(rOLED_interMode >= 7)
			rOLED_interMode = 0;
	}			
	
	if(nvs_flash_info.rOLED_colour_mode == OLED_MulColour_MODE)
	{
		for(i=0;i<OLED_NUM;i++)
		{
			rOPWM_DutyBuf[i] = LED_BREATH_TAB[rOLED_index];
			OLED_BaseBuf_Update(i,rOLED_interMode);
		}	
	}
	else if(nvs_flash_info.rOLED_colour_mode < 7)
	{
		rOLED_interMode =0;
		for(i=0;i<OLED_NUM;i++)
		{
			rOPWM_DutyBuf[i] = LED_BREATH_TAB[rOLED_index];
			OLED_BaseBuf_Update(i,nvs_flash_info.rOLED_colour_mode);
		}	
	}
}

/*****************************************************************************
* Function		: OLED_breath_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_M_spectrum_init(void)
{
	uint8_t i;
	rOLED_mode = OLED_SPECTRUM_MODE;
	rOLED_update_cnt_set = OLED_M_SPECTRUM_TIME;
	OLED_Speed_Update();
	F_OPWM_Index = 0;
	rOLED_index = 0;
	f_RGB_index = 0;
	f_enable_Odarken = 0;
	
	for(i=0;i<OLED_NUM;i++)
	{
		ROPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][0];
		GOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][1];
		BOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][2];
	}
	
	for(i=0;i<OLED_NUM;i++)
	{
		rOPWM_DutyBuf[i] = PWM_MAX;
	}
}

/*****************************************************************************
* Function		: OLED_breath_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_spectrum_init(void)
{
	uint8_t i;
	rOLED_mode = OLED_SPECTRUM_MODE;
	rOLED_update_cnt_set = OLED_SPECTRUM_TIME;
	OLED_Speed_Update();
	F_OPWM_Index = 0;
	rOLED_index = 0;
	f_RGB_index = 0;
	f_enable_Odarken = 0;
	
	rOLED_Index = 0;
	
	for(i=0;i<OLED_NUM;i++)
	{
		ROPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][0];
		GOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][1];
		BOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][2];
		
		rOPWM_DutyBuf[i] = PWM_MAX;
	}
}

/*****************************************************************************
* Function		: OLED_breath_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_spectrum_design(void)
{
	uint8_t i;
	rOLED_Index++;
	if(rOLED_Index>=SPECTRUM_COLOUR_TAB_LEN)
		rOLED_Index = 0;
	
	for(i=0;i<OLED_NUM;i++)
	{
		ROPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][0];
		GOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][1];
		BOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_Index][2];
	}
}

/*****************************************************************************
* Function		: OLED_roll_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_M_roll_init(void)
{
	uint8_t i,j;
	rOLED_mode = OLED_M_ROLL_MODE;
	rOLED_update_cnt_set = OLED_M_ROLL_TIME;
	OLED_Speed_Update();

	F_OPWM_Index = 0;
	rOLED_index = 0;
	f_enable_Odarken = 0;
	f_RGB_index = 0;
	rOLED_Index = 0;
	
	for(i=0;i<OLED_M_ROLL_TAB_LEN;i++)                                
	{
		for(j=0;j<2;j++)
		{
			rOLED_buf[i] = OLED_M_ROLL_INIT_TAB[i];	
			rOPWM_DutyBuf[i] = PWM_MAX;			
			
			ROPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][0];
			GOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][1];
			BOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][2];				
		}
	}
}

/*****************************************************************************
* Function		: OLED_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_M_roll_design(void)
{
	uint8_t i,j;
//	if(rOLED_colour_mode == OLED_MulColour_MODE)
	{
		for(i=0;i<OLED_M_ROLL_TAB_LEN;i++)
		{
			for(j=0;j<2;j++)
			{
				if(nvs_flash_info.f_OLEDMoveLeft == 1)
				{
					rOLED_buf[i]++;
					if(rOLED_buf[i]>=LED_SPECTRUM_TAB_LEN)
						rOLED_buf[i] = 0;
				}
				else
				{
					if(rOLED_buf[i] == 0)
					{
						rOLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
					}
					else
						rOLED_buf[i] --;		
				}			
				ROPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][0];
				GOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][1];
				BOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][2];				
			}
		}		
	}
}

/*****************************************************************************
* Function		: OLED_M_snake_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_M_snake_init(void)
{
	uint8_t i;
	
	rOLED_mode = OLED_M_SNAKE_MODE;
	rOLED_update_cnt_set = OLED_SNAKE_TIME;
	OLED_Speed_Update();
	rOLED_index = 0;

	rOLED_ShiftBuf = 0x03;	
	
	rOLED_index = 0;
	f_enable_Odarken = 0;
	
	if(nvs_flash_info.rOLED_colour_mode == OLED_MulColour_MODE)
	{
		for(i=0;i<OLED_M_ROLL_INIT_TAB_LEN;i++)
		{
			rOLED_buf[i] = OLED_M_ROLL_INIT_TAB[i];				
		}	
	}
	else
	{
		for(i=0;i<OLED_NUM;i++)
			OLED_BaseBuf_Update(i,nvs_flash_info.rOLED_colour_mode);		
	}
}

/*****************************************************************************
* Function		: OLED_rotate_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_M_snake_design(void)
{
	uint16_t i,j;
	if(nvs_flash_info.rOLED_colour_mode == OLED_MulColour_MODE)
	{
		for(i=0;i<OLED_M_ROLL_INIT_TAB_LEN;i++)
		{
			if(rOLED_buf[i] == 0)
			{
				rOLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
			}
			else
				rOLED_buf[i] --;		
					
			ROPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][0];
			GOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][1];
			BOPWM_Base_Buf[i] = SPECTRUM_COLOUR_TAB[rOLED_buf[i]][2];	
		}	
	}
	else
	{
		for(i=0;i<OLED_NUM;i++)
			OLED_BaseBuf_Update(i,nvs_flash_info.rOLED_colour_mode);		
	}
	
	rOLED_Cnt ++;
	if(rOLED_Cnt>=8)
	{
		rOLED_Cnt = 0;
		if(nvs_flash_info.f_OLEDMoveLeft == 0)	
		{
			if(rOLED_ShiftBuf == 0x00)
				rOLED_ShiftBuf = 0xC00;
			else
				rOLED_ShiftBuf >>= 1;
		}
		else
		{
			rOLED_ShiftBuf <<= 1;
			if(rOLED_ShiftBuf == 0xC00)
				rOLED_ShiftBuf = 0x03;			
		}
		
		j = rOLED_ShiftBuf;
		for(i=0;i<28;i++)
		{
			if(j&0x01)
				rOPWM_DutyBuf[i] = PWM_MAX;
			else
				rOPWM_DutyBuf[i] = 0;
			j >>= 1;
		}
	}
}

/*****************************************************************************
* Function		: OLED_off_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_off_init(void)
{
	uint8_t i;
	rOLED_mode = OLED_OFF_MODE;
	rOLED_update_cnt_set = OLED_OFF_TIME;
	OLED_Speed_Update();
	
	F_OPWM_Index = 1;
	rOLED_index = 0;
	f_RGB_index = 0;
	f_enable_Odarken = 0;
	for(i=0;i<OLED_NUM;i++)
	{
		rOPWM_DutyBuf[i] = 0x00;
	}
}

/*****************************************************************************
* Function		: OLED_off_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_off_design(void)
{
	OLED_All_TurnOff();
}

/*****************************************************************************
* Function		: OLED_All_TurnOff
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_All_TurnOff(void)
{
	uint8_t i;
	for(i=0;i<OLED_NUM;i++)
		rOPWM_DutyBuf[i] = 0x00;
}
/*****************************************************************************
* Function		: OLED_Light_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_Light_Update(void)
{
	rOLED_LightParam = OLED_LIGHT_TAB[nvs_flash_info.rOLED_LightMode];
}

/*****************************************************************************
* Function		: LED_Speed_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_Speed_Update(void)
{
	// if(nvs_flash_info.rOLED_colour_mode != API_COLOUR_SET)
	// 	rOLED_SpeedParam = OLED_SPEED_TAB[2];	
	// else
		rOLED_SpeedParam = OLED_SPEED_TAB[nvs_flash_info.rOLED_SpeedMode];
	rOLED_update_cnt = rOLED_update_cnt_set*rOLED_SpeedParam/(16*25);
	rOLED_update_cnt_reload = rOLED_update_cnt;	
}

/*****************************************************************************
* Function		: LED_Update_Chat
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_Update_Chat(void)
{
	if(--rOLED_update_cnt == 0)
	{
		rOLED_update_cnt = rOLED_update_cnt_reload;
		f_OLED_update = 1;
	}
}

/*****************************************************************************
* Function		: OLED_Darken_chat
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void OLED_Darken_chat(void)
{
	rODarkenCnt++;
	if(rODarkenCnt>ODARKEN_CNT)
	{
		rODarkenCnt = 0;
		f_OdarkenIrq = 1;
	}
}






