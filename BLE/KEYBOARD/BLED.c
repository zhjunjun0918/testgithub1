#include "BLED.h"
#include "Led_code.h"
#include "LED_Display.h"
#include "IC5283.h"

uint8_t rBLED_buf[BLED_NUM];
uint8_t gBLED_buf[BLED_NUM];
uint8_t bBLED_buf[BLED_NUM];

uint8_t BLED_DutyBuf[BLED_NUM];

uint8_t rBLED_PWM_buf[BLED_NUM];
uint8_t gBLED_PWM_buf[BLED_NUM];
uint8_t bBLED_PWM_buf[BLED_NUM];

uint8_t	rBIndex_RLED;
uint8_t	rBIndex_GLED;
uint8_t	rBIndex_BLED;

uint8_t rBLED_SpeedParam;
uint8_t	rBLED_LightParam;
uint8_t rBLED_colour_mode_max;

uint8_t rBLED_update_cnt_set;
uint16_t rBLED_update_cnt;
uint16_t rBLED_update_cnt_reload;

uint8_t f_BLED_update;
uint16_t rBLED_Cnt[2];

/*****************************************************************************
* Function		: BLED_SwitchMode_TAB
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
const uint8_t BLED_SwitchMode_TAB[][2]=
{
	BLED_SPECTRUM_COLOUR_SET,
    BLED_CONST_COLOUR_SET,
	BLED_BREATH_COLOUR_SET,
	BLED_OFF_COLOUR_SET,
    // BLED_ROLL_COLOUR_SET,
};


/*****************************************************************************
* Function		: BLED_Init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_Init(void)
{
    // rBLED_Cnt[0] = 0;
	// rBLED_Cnt[1] = 6;
	rBLED_colour_mode_max = BLED_SwitchMode_TAB[nvs_flash_info.BLED_mode][1];
	BLED_Speed_Update();
	BLED_Light_Update();
	// LED_BLED_SWITCH();	
}
/*****************************************************************************
* Function		: LED_BLED_SWITCH
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void LED_BLED_SWITCH(void)
{
#if (__BLED_EN)

	switch(nvs_flash_info.BLED_mode)
	{
		case BLED_ROLL_MODE:					BLED_roll_init();				break;
		case BLED_SPECTRUM_MODE:			BLED_spectrum_init();		break;
		case BLED_CONST_MODE:					BLED_const_init();			break;
		case BLED_BREATH_MODE:				BLED_breath_init();			break;
		case BLED_OFF_MODE:						BLED_off_init();				break;
		default:
			BLED_const_init();
			break;
	}
#endif
}
/*****************************************************************************
* Function		: BLED_Display
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_Display(void)
{
#if (__BLED_EN)
	
	uint8_t i, j;
	
	if(f_BLED_update)
	{
		f_BLED_update = 0;
		switch(nvs_flash_info.BLED_mode)
		{
			case BLED_ROLL_MODE:			BLED_roll_design();				break;
			case BLED_SPECTRUM_MODE:	    BLED_spectrum_design();		break;		
			case BLED_BREATH_MODE:		    BLED_breath_design();			break;
			case BLED_CONST_MODE:			BLED_const_design();			break;
			case BLED_OFF_MODE:				BLED_off_design();				break;
			default:						BLED_const_design();			break;
		}
	}

	

	if(led_mode == LED_RESET_MODE || led_mode == LED_PWR_MODE)
		BLED_off_design();

	for(j = 0; j < BLED_NUM; j++)
	{
		i = BLED_SNAKE_TAB[j];

        if( !fLED_LVD && !nvs_flash_info.BLED_off && !nvs_flash_info.led_onoff)
        {
            RGB_data_light[i*3] =   	(gBLED_PWM_buf[j] * BLED_DutyBuf[j]*rBLED_LightParam) >> 16;
            RGB_data_light[i*3 + 1]  = 	(rBLED_PWM_buf[j] * BLED_DutyBuf[j]*rBLED_LightParam) >> 16;
            RGB_data_light[i*3 + 2] = 	(bBLED_PWM_buf[j] * BLED_DutyBuf[j]*rBLED_LightParam) >> 16;
			// IC5283_cfg_flash(3,0,255,0);
        }
        else
        {
            RGB_data_light[i*3] = 0;
	 	    RGB_data_light[i*3 + 1] = 0;
	 	    RGB_data_light[i*3 + 2] = 0;
        }	
	}
#endif
}

/*****************************************************************************
* Function		: BLED_Update_Chat
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_Update_Chat(void)
{
	if(--rBLED_update_cnt == 0)
	{
		rBLED_update_cnt = rBLED_update_cnt_reload;
		f_BLED_update = 1;
	}
}

/*****************************************************************************
* Function		: BLED_colour_mode_switch
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_colour_mode_switch(void)
{
	nvs_flash_info.BLED_color = BLED_SwitchMode_TAB[nvs_flash_info.BLED_color][0];
	rBLED_colour_mode_max = BLED_SwitchMode_TAB[nvs_flash_info.BLED_color][1];
}
/*****************************************************************************
* Function		: BLED_roll_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_roll_init(void)
{
#if (__BLED_EN)
	
	uint8_t i;
	uint16_t k;
	if (nvs_flash_info.BLED_mode != BLED_ROLL_MODE) 
	{
		nvs_flash_info.BLED_mode = BLED_ROLL_MODE;
		rBLED_update_cnt_set = BLED_ROLL_TIME;
		BLED_Speed_Update();
		nvs_flash_info.BLED_color = 0;
	}
	for(i = 0; i < BLED_NUM; i++)
	{
		k = 0 + BLED_M_ROLL_INIT_TAB[i];
		if(k >= LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		rBLED_buf[i] = k;
		
		k = 0x40 + BLED_M_ROLL_INIT_TAB[i];
		if(k >= LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		gBLED_buf[i] = k;
		
		k = 0x80 + BLED_M_ROLL_INIT_TAB[i];
		if(k >= LED_SPECTRUM_TAB_LEN)
			k -= LED_SPECTRUM_TAB_LEN;
		bBLED_buf[i] = k;
		
		BLED_DutyBuf[i] = BLED_PWM_MAX;
		rBLED_PWM_buf[i] = LED_SPECTRUM_TAB[rBLED_buf[i]];
		gBLED_PWM_buf[i] = LED_SPECTRUM_TAB[gBLED_buf[i]];
		bBLED_PWM_buf[i] = LED_SPECTRUM_TAB[bBLED_buf[i]];
	}	
	
#endif
}

/*****************************************************************************
* Function		: BLED_roll_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
__HIGH_CODE
void BLED_roll_design(void)
{
#if (__BLED_EN)
	
	uint8_t i;
	for(i = 0; i < BLED_NUM; i++)
	{
		if(rBLED_buf[i] == 0)
		{
			rBLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
		}
		else
			rBLED_buf[i] --;
		
		if(gBLED_buf[i] == 0)
		{
			gBLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
		}
		else
			gBLED_buf[i] --;
		
		if(bBLED_buf[i] == 0)
		{
			bBLED_buf[i] = LED_SPECTRUM_TAB_LEN -1;
		}
		else
			bBLED_buf[i] --;
		
		BLED_DutyBuf[i] = BLED_PWM_MAX;
		rBLED_PWM_buf[i] = LED_SPECTRUM_TAB[rBLED_buf[i]];
		gBLED_PWM_buf[i] = LED_SPECTRUM_TAB[gBLED_buf[i]];
		bBLED_PWM_buf[i] = LED_SPECTRUM_TAB[bBLED_buf[i]];
	}
	
#endif
}
/*****************************************************************************
* Function		: BLED_spectrum_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_spectrum_init(void)
{
#if (__BLED_EN)
	rBIndex_RLED = 0x80;
	rBIndex_GLED = 0x40;
	rBIndex_BLED = 0x00;	
	nvs_flash_info.BLED_mode = BLED_SPECTRUM_MODE;
	rBLED_update_cnt_set = BLED_SPECTRUM_TIME;
	BLED_Speed_Update();
	nvs_flash_info.BLED_color = 0;
#endif
}
/*****************************************************************************
* Function		: BLED_spectrum_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_spectrum_design(void)
{
#if (__BLED_EN)
	
	uint8_t i;
	rBIndex_RLED += 1;
	if(rBIndex_RLED >= LED_SPECTRUM_TAB_LEN)
		rBIndex_RLED = 0;
	
	rBIndex_GLED += 1;
	if(rBIndex_GLED >= LED_SPECTRUM_TAB_LEN)
		rBIndex_GLED = 0;
	
	rBIndex_BLED += 1;
	if(rBIndex_BLED >= LED_SPECTRUM_TAB_LEN)
		rBIndex_BLED = 0;
	
	for(i = 0; i < BLED_NUM; i++)
	{
		BLED_DutyBuf[i] = BLED_PWM_MAX;
		rBLED_PWM_buf[i] = LED_SPECTRUM_TAB[rBIndex_RLED];
		gBLED_PWM_buf[i] = LED_SPECTRUM_TAB[rBIndex_GLED];
		bBLED_PWM_buf[i] = LED_SPECTRUM_TAB[rBIndex_BLED];
	}

#endif
}
/*****************************************************************************
* Function		: BLED_breath_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_breath_init(void)
{
#if (__BLED_EN)
	uint8_t i;
	if (nvs_flash_info.BLED_mode != BLED_BREATH_MODE) 
	{
		rBIndex_RLED = 0x00;	
		nvs_flash_info.BLED_mode = BLED_BREATH_MODE;
		rBLED_update_cnt_set = BLED_BREATH_TIME;
		BLED_Speed_Update();
	}
	// if(nvs_flash_info.BLED_color < 8)
	// {
	// 	for(i=0;i<BLED_NUM;i++)
	// 	{
	// 		BLED_DutyBuf[i] = LED_BREATH_TAB[rBIndex_RLED];
	// 		rBLED_PWM_buf[i] = LED_BaseColour_TAB[nvs_flash_info.BLED_color][0];
	// 		gBLED_PWM_buf[i] = LED_BaseColour_TAB[nvs_flash_info.BLED_color][1];
	// 		bBLED_PWM_buf[i] = LED_BaseColour_TAB[nvs_flash_info.BLED_color][2];
	// 	}

	// }	
	// else 
	// {
	// 	for(i=0;i<BLED_NUM;i++)
	// 	{
	// 		BLED_DutyBuf[i] = LED_BREATH_TAB[rBIndex_RLED];
	// 		rBLED_PWM_buf[i] = LED_MUL_CONST_TAB[nvs_flash_info.BLED_color][0];
	// 		gBLED_PWM_buf[i] = LED_MUL_CONST_TAB[nvs_flash_info.BLED_color][1];
	// 		bBLED_PWM_buf[i] = LED_MUL_CONST_TAB[nvs_flash_info.BLED_color][2];
	// 	}
	// }	
#endif
}
/*****************************************************************************
* Function		: BLED_breath_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_breath_design(void)
{
#if (__BLED_EN)
	
	uint8_t i;
	rBIndex_RLED++;

	if(rBIndex_RLED >= LED_BREATH_TAB_LEN)
	{
		rBIndex_RLED = 0;
	}
	if(nvs_flash_info.BLED_color < 7)
	{
		for(i=0;i<BLED_NUM;i++)
		{
			BLED_DutyBuf[i] = LED_BREATH_TAB[rBIndex_RLED];
			rBLED_PWM_buf[i] = OLED_BaseColour_TAB[nvs_flash_info.BLED_color][0];
			gBLED_PWM_buf[i] = OLED_BaseColour_TAB[nvs_flash_info.BLED_color][1];
			bBLED_PWM_buf[i] = OLED_BaseColour_TAB[nvs_flash_info.BLED_color][2];
		}

	}	
	else 
	{
		for(i=0;i<BLED_NUM;i++)
		{
			BLED_DutyBuf[i] = LED_BREATH_TAB[rBIndex_RLED];
			rBLED_PWM_buf[i] = LED_MUL_BREATH_TAB[i][0];
			gBLED_PWM_buf[i] = LED_MUL_BREATH_TAB[i][1];
			bBLED_PWM_buf[i] = LED_MUL_BREATH_TAB[i][2];
		}
	}
	
#endif
}
/*****************************************************************************
* Function		: BLED_off_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_const_init(void)
{	
#if (__BLED_EN)
	
	nvs_flash_info.BLED_mode = BLED_CONST_MODE;
	rBLED_update_cnt_set = BLED_CONST_TIME;
    BLED_Speed_Update();
	// if(nvs_flash_info.BLED_color >= rBLED_colour_mode_max)
	// {
	// 	nvs_flash_info.BLED_color = 0;
	// }	
#endif
}
/*****************************************************************************
* Function		: BLED_const_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_const_design(void)
{
#if (__BLED_EN)
	
	uint8_t i;

	for(i = 0; i < BLED_NUM; i++)
	{
		BLED_DutyBuf[i] = BLED_PWM_MAX;
		// if(nvs_flash_info.BLED_color < 7)
		{
			rBLED_PWM_buf[i] = OLED_BaseColour_TAB[nvs_flash_info.BLED_color][0];
			gBLED_PWM_buf[i] = OLED_BaseColour_TAB[nvs_flash_info.BLED_color][1];
			bBLED_PWM_buf[i] = OLED_BaseColour_TAB[nvs_flash_info.BLED_color][2];
		}
		// else 
		// {
		// 	rBLED_PWM_buf[i] =LED_BaseColour_TAB[nvs_flash_info.BLED_color][0];
		// 	gBLED_PWM_buf[i] =LED_BaseColour_TAB[nvs_flash_info.BLED_color][1];
		// 	bBLED_PWM_buf[i] =LED_BaseColour_TAB[nvs_flash_info.BLED_color][2];
			
		// }

	}
	
#endif
}

/*****************************************************************************
* Function		: BLED_off_init
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_off_init(void)
{
#if (__BLED_EN)
	
	nvs_flash_info.BLED_mode = BLED_OFF_MODE;
	rBLED_update_cnt_set = BLED_OFF_TIME;
	BLED_Speed_Update();
	
#endif
}

/*****************************************************************************
* Function		: BLED_off_design
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_off_design(void)
{
#if (__BLED_EN)
	
	uint8_t i;

	for(i = 0; i < BLED_NUM; i++)
	{
		BLED_DutyBuf[i] = 0;
		rBLED_PWM_buf[i] = 0;
		gBLED_PWM_buf[i] = 0;
		bBLED_PWM_buf[i] = 0;
	}
	
#endif
}
#define		M10			(192/BLED_NUM)
const uint8_t BLED_M_ROLL_INIT_TAB[]=
{
	0*M10,		1*M10,		2*M10,		3*M10,		4*M10,		5*M10,
};
const uint8_t BLED_M_ROLL_INIT_TAB_LEN = sizeof(BLED_M_ROLL_INIT_TAB);

const uint8_t BLED_SNAKE_TAB[4] = 
{
	 LED_LOGO6,	
};

/*****************************************************************************
* Function		: BLED_SPEED_TAB
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
const uint8_t BLED_SPEED_TAB[8]=
{
	255,					//rLED_SpeedParam越小速度越快
	150,
	90,
	25,
	25,
	// 255,					//rLED_SpeedParam越小速度越快
	// 255,
	// 200,
	// 150,
	// 100,
	// 75,
	// 25,
	// 25,
};

/*****************************************************************************
* Function		: BLED_LIGHT_TAB
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
const uint8_t BLED_LIGHT_TAB[8] = 
{
	0,
	0,
	96,
	144,
	192,
	255,
	255,
	255,
};

/*****************************************************************************
* Function		: BLED_Speed_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_Speed_Update(void)
{
	rBLED_SpeedParam = BLED_SPEED_TAB[nvs_flash_info.rBLED_SpeedMode];
	rBLED_update_cnt = rBLED_update_cnt_set*rBLED_SpeedParam/(16*25);
	rBLED_update_cnt_reload = rBLED_update_cnt;	
	
}
/*****************************************************************************
* Function		: BLED_Light_Update
* Description	: 
* Input			: None
* Output		: None
* Return		: None
* Note			: None
*****************************************************************************/
void BLED_Light_Update(void)
{
	rBLED_LightParam = BLED_LIGHT_TAB[nvs_flash_info.rBLED_LightMode];
	 
}


