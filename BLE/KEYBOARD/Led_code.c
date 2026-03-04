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
/*_____ D E C L A R A T I O N S ____________________________________________*/


/*_____ D E F I N I T I O N S ______________________________________________*/

/*_____ M A C R O S ________________________________________________________*/


/*_____ F U N C T I O N S __________________________________________________*/

const uint8_t LED_TestBaseColour_TAB[][3]=
{
	0xff,	0x00,	0x00,			//红色
	0x00,	0xff,	0x00,			//绿色	
	0x00,	0x00,	0xff,			//蓝色	
	0xff,	0xff,	0xff,			//白色	
	0x00,	0xff,	0xff,			//青色	
	0xff,	0x80,	0x00,			//橙色
	0xff,	0xff,	0x00,			//黄色
	0xff,	0x00,	0x80,			//粉红
};

const uint8_t LED_BaseColour_TAB[][3]=
{
	0xff,	0x00,	0x00,			//红色
	0xff,	0x80,	0x00,			//橙色
	0xff,	0xff,	0x00,			//黄色
	0x00,	0xff,	0x00,			//绿色
	0x00,	0xff,	0xff,			//青色
	0x00,	0x00,	0xff,			//蓝色
	0xff,	0x00,	0x80,			//粉红
	0x7f,	0x7f,	0x7f,			//白色
};


const uint8_t LED_SwitchMode_TAB[][2]=
{
	CONST_COLOUR_SET,
	DARKEN_COLOUR_SET,	
	BRIGHT_COLOUR_SET,	
	STAR_COLOUR_SET,	
	RAIN_COLOUR_SET,
	FLOWER_COLOUR_SET,	
	BREATH_COLOUR_SET,
	SPECTRUM_COLOUR_SET,
	SPRING_COLOUR_SET,	
	VERTICAL_COLOUR_SET,
	OFF_COLOUR_SET,
	ROLL_COLOUR_SET,
	ROTATE_COLOUR_SET,
	LASER_COLOUR_SET,
	RIPPLING_COLOUR_SET,
	SPREAD_COLOUR_SET,
	SNAKE_COLOUR_SET,
	S_COLOUR_SET,
	WIND_COLOUR_SET,
	SHUTTLE_COLOUR_SET,
	PINWHELL_COLOUR_SET,
	SPRINGIN_COLOUR_SET,
	SPRINGINDOUBLE_COLOUR_SET,
	GM_COLOUR_SET,
};


const uint8_t LED_APISwitch_Tab[] = 
{
	LED_USER_OFF,	//0
	LED_USER_CONST,
	LED_USER_DARKEN,
	LED_USER_BRIGHT,
	LED_USER_STAR,
	LED_USER_RAIN,
	LED_USER_FLOWER,
	LED_USER_BREATH,
	LED_USER_SPECTRUM,
	LED_USER_SPRING,
	LED_USER_VERTICAL,
	LED_USER_ROLL,
	LED_USER_ROTATE,
	LED_USER_LASER,
	LED_USER_RIPPLING,
	LED_USER_SPREAD,
	LED_USER_SNAKE,
	LED_USER_S,
	LED_USER_WIND,
	LED_USER_SHUTTLE,
	LED_USER_GM,
	LED_USER_GM,
	LED_USER_GM,
	LED_USER_PINWHELL,
	LED_USER_SPRINGIN,
	LED_USER_SPRINGDOUBLE,
};
const uint8_t LED_APISwitch_Tab_LEN = sizeof(LED_APISwitch_Tab);

const uint8_t LED_MUL_CONST_TAB[12][3]=
{
	0,		0,		255,
	0,		60,		195,
	0,		120,	135,
	0,		195,	60,
	0,		255,	0,
	60,		195,	0,
	120,	135,	0,
	195,	60,		0,
	255,	0,		0,
	195,	0,		60,
	120,	0,		135,
	60,		0,		195,
};

const uint8_t LED_MUL_BREATH_TAB[23][3]=
{
	158,	0,		126,
	190,	0,		94,
	222,	0,		45,	
	255,	0,		0,
	222,	30,		0,
	190,	62,		0,
	158,	94,		0,
	126,	126,	0,
	94,		158,	0,
	62,		190,	0,
	30,		222,	0,
	0,		255,	0,
	0,		222,	30,
	0,		190,	62,
	0,		158,	94,
	0,		126,	126,
	0,		94,		158,
	0,		62,		190,
	0,		30,		222,
	0,		0,		255,
	45,		0,		222,
	94,		0,		190,
	126,	0,		158,
};

const uint8_t LED_PWRON_TAB[][2]=
{
	LED_CAPSLOCK,LED_PADNPL,
	LED_A,LED_PAD9,
	LED_S,LED_PAD8,
	LED_D,LED_PAD7,
	LED_F,LED_PAGEDOWN,
	LED_G,LED_END,
	LED_H,LED_DELETE,
	LED_J,LED_K29,
	LED_K,LED_EQO,
	LED_I,LED_OQO,
	LED_9,LED_P,
	LED_0,LED_L,
	LED_O,LED_O,	
};
const uint8_t LED_PWRON_TAB_LEN = sizeof(LED_PWRON_TAB)/2;

const uint8_t LED_SNAKE_TAB[]=
{	        	
	LED_ESC,	LED_F1,	LED_F2,	LED_F3,	LED_F4,	LED_F5,	LED_F6,	LED_F7,	LED_F8,	LED_F9,	LED_F10,LED_F11,LED_F12,LED_PRINT,LED_SCRLK,LED_PAUSE,	LED_CALCU,	LED_MUTE,		        	
	LED_GAT,	LED_1, 	LED_2,	LED_3, 	LED_4, 	LED_5, 	LED_6, 	LED_7, 	LED_8, 	LED_9, 	LED_0,		LED_MIS,		LED_EQU, 	LED_BACKSPACE,LED_INSERT,LED_HOME,LED_PAGEUP,LED_PADNUMLOCK,LED_PADNSL,LED_PADNMU,LED_PADNMI,
	LED_TAB, 		LED_Q, 	LED_W, 	LED_E, 	LED_R, 	LED_T, 	LED_Y, 	LED_U,	LED_I,	LED_O,	LED_P,		LED_OQO,		LED_EQO,	LED_K29,LED_DELETE,LED_END,LED_PAGEDOWN,LED_PAD7,LED_PAD8,LED_PAD9,LED_PADNPL,
	LED_CAPSLOCK,	LED_A,LED_S,LED_D,LED_F,LED_G,LED_H,LED_J,LED_K,LED_L,LED_COL,LED_CC,LED_ENTER,LED_PAD4,LED_PAD5,LED_PAD6,
	LED_LEFTSHIFT,LED_Z,LED_X,LED_C,LED_V,LED_B,LED_N,LED_M,	LED_CMA,LED_DOT,LED_SL,LED_RIGHTSHIFT,LED_UP,LED_PAD1,LED_PAD2,LED_PAD3,LED_PADENTER,
	LED_LEFTCTRL,LED_LEFTGUI,LED_LEFTALT,LED_SPACEBAR,LED_RIGHTALT,LED_FN,LED_APP,LED_RIGHTCTRL,LED_LEFT,LED_DOWN,LED_RIGHT,LED_PAD0,LED_PADDEL,
	
};
const uint8_t LED_SNAKE_TAB_LEN = sizeof(LED_SNAKE_TAB);

const uint8_t LED_CIRCLE_TAB[][12]=
{
	LED_O,			LED_REC,		LED_REC,		LED_REC,		LED_REC,		LED_REC,	
	LED_REC,		LED_REC,		LED_REC,		LED_REC,		LED_REC,		LED_REC,	

	LED_0,			LED_9,			LED_I,			LED_K,			LED_L,			LED_P,			
	LED_REC,		LED_REC,		LED_REC,		LED_REC,		LED_REC,		LED_REC,	

	LED_F7,			LED_F8,			LED_8,			LED_U,			LED_J,			LED_M,	
	LED_CMA,		LED_DOT,		LED_COL,		LED_OQO,		LED_MIS,		LED_RIGHTALT,

	LED_F6,			LED_7,			LED_Y,			LED_H,			LED_N,			LED_FN,
	LED_SL,			LED_CC,			LED_EQO,		LED_EQU,		LED_F9,			LED_REC,

	LED_F5,			LED_6,			LED_T,			LED_G,			LED_B,			LED_APP,
	LED_SPACEBAR,        LED_ENTER,		LED_K29,		LED_BACKSPACE,LED_F10,	LED_REC,

	LED_5,			LED_R,			LED_F,			LED_V,			LED_PRINT,			LED_F11,
	LED_F12,		LED_INSERT, LED_DELETE,	LED_REC,LED_RIGHTCTRL,LED_RIGHTSHIFT,	

	LED_F4,			LED_4,			LED_E,			LED_D,			LED_C,			LED_SCRLK,
	LED_HOME,		LED_END,		LED_UP,			LED_LEFT,		LED_REC,		LED_DOWN,	

	LED_F3,			LED_3,			LED_W,			LED_S,			LED_X,			LED_REC,
	LED_PAGEUP,	LED_PAGEDOWN,LED_RIGHT,	LED_REC,LED_REC,	LED_PAUSE,	

	LED_F2,			LED_2,			LED_Q,			LED_A,			LED_Z,			LED_LEFTALT,
	LED_REC,	LED_NUMLOCK,		LED_PAD7,		LED_PAD4,		LED_PAD1,		LED_CALCU,

	LED_F1,			LED_1,			LED_TAB,		LED_CAPSLOCK,LED_LEFTSHIFT,	LED_LEFTGUI,
	LED_PADNSL, LED_PAD8,	  LED_PAD5,		LED_PAD2,		LED_PAD0,		LED_MUTE,

	LED_GAT,		LED_LEFTCTRL,LED_PADNMU,LED_PAD9,		LED_PAD6,		LED_PAD3,
	LED_PADDEL,	LED_REC,LED_REC,LED_REC,LED_VOLINC,		LED_REC,	

	LED_ESC,		LED_PADNMI,	LED_PADNPL,	LED_PADENTER,LED_REC,LED_REC,	
	LED_REC,		LED_VOLDEC,		LED_REC,		 LED_REC,		LED_REC,		LED_REC,
};
const uint8_t LED_CIRCLE_TAB_LEN = sizeof(LED_CIRCLE_TAB)/12;
const uint8_t LED_CIRCLE_ONELine_NUM	= 12;


const uint8_t LED_POS_INDEX_TAB[][2]=
{
//col_0,
	POS_ESC,			POS_GAT,		    POS_TAB,		  POS_CAPSLOCK,	         POS_LEFTSHIFT,	POS_LEFTCTRL,		POS_NUMLOCK,				POS_REC,
//col_1,                                                        
	POS_F1,		        POS_1,			       POS_Q,			  POS_A,			 POS_REC,				POS_LEFTGUI,		POS_PADNSL,		    POS_REC,
//col_2,                                                        
	POS_F2,				POS_2,			    POS_W,			  POS_S,				    POS_Z,					POS_LEFTALT,		POS_PADMU,			  POS_REC,
//col_3,                                                        
	POS_F3,				POS_3,			    POS_E,			  POS_D,				    POS_X,					POS_REC,				POS_PADMI,				POS_REC,
//col_4,                                                        
	POS_F4,				POS_4,			    POS_R,			  POS_F,				    POS_C,					POS_REC,				POS_PAD7,			  POS_REC,	
//col_5,                                                        
	POS_F5,				POS_5,			    POS_T,			  POS_G,				    POS_V,					POS_REC,				POS_PAD8,				POS_REC,	
//col_6,                                                        
	POS_F6,				POS_6,			    POS_Y,			  POS_H,				    POS_B,					POS_SPACEBAR,	  POS_PAD9,				POS_REC,
//col_7,POS_REC
	POS_F7,				POS_7,			    POS_U,			  POS_J,				    POS_N,					POS_REC,				POS_PADPL,		    POS_REC,
//col_8,                                                        
	POS_F8,				POS_8,			    POS_I,			  POS_K,				    POS_M,					POS_REC,	    	POS_PAD4,		    POS_REC,
//col_9,                                                        
	POS_F9,				POS_9,			    POS_O,			  POS_L,				    POS_CMA,				POS_REC,				POS_PAD5,		    POS_REC,
//col_10,                                                                                                       
	POS_F10,			POS_0,			    POS_P,			  POS_COL,			    POS_DOT,				POS_RIGHTALT,		POS_PAD6,		    POS_REC,
//col_11,                                                                                                       
	POS_F11,			POS_MIS,		    POS_OQO,		  POS_CC,				    POS_SL,					POS_FN,				  POS_PAD1,		    POS_REC,
//col_12,                                                                                                       
	POS_F12,			POS_EQU,		    POS_EQO,		  POS_REC,			    POS_REC,	      POS_APP,				POS_PAD2,		    POS_REC,
//col_13,                                                                                                       
	POS_REC,			POS_BACKSPACE,	   POS_BSL,  		POS_ENTER,	  		POS_RIGHTSHIFT,	POS_RIGHTCTRL,	POS_PAD3,	    	POS_REC,
//col_14,                                                                                                       
	POS_PRINT,		    POS_INSERT,		   POS_DELETE,	    POS_REC,					POS_CALCU,        POS_LEFT,				POS_PADENTER,	      POS_REC,
//col_15,                       
	POS_SCROLL,		    POS_HOME,		    POS_END,		  POS_REC,			  	POS_UP,					POS_DOWN,				POS_PAD0,		    POS_REC,
//col_16,                       
	POS_PAUSE,		    POS_PAGEUP,		  POS_PAGEDOWN,      POS_REC,			  	POS_MUTE,				POS_RIGHT,			POS_PADDEL,		    POS_REC,
 	
};

const uint8_t LED_POSITION_TAB[][8]=
{
	LED_REC,				LED_REC,				LED_REC,		  	LED_REC,			LED_REC,					LED_REC,				LED_REC,	  LED_REC,
	LED_ESC,				LED_GAT,				LED_TAB,			LED_CAPSLOCK,		LED_LEFTSHIFT,				LED_LEFTCTRL,			LED_REC,		LED_REC,
	LED_REC,				LED_1,					LED_Q,				LED_A,				LED_Z,						LED_LEFTGUI,			LED_REC,		LED_REC,
	LED_F1,					LED_2,					LED_W,				LED_S,				LED_X,						LED_LEFTALT,			LED_REC,		LED_REC,
	LED_F2,					LED_3,					LED_E,				LED_D,				LED_C,						LED_REC,	     		LED_REC,		LED_REC,
	LED_F3,					LED_4,					LED_R,				LED_F,				LED_V,						LED_REC,				LED_REC,		LED_REC,
	LED_F4,					LED_5,					LED_T,				LED_G,				LED_B,						LED_SPACEBAR,			LED_REC,		LED_REC,
	LED_F5,					LED_6,					LED_Y,				LED_H,				LED_N,						LED_REC,				LED_REC,		LED_REC,
	LED_F6,					LED_7,					LED_U,				LED_J,				LED_M,						LED_REC,	      		LED_REC,		LED_REC,
	LED_F7,					LED_8,					LED_I,				LED_K,				LED_CMA,					LED_REC,				LED_REC,		LED_REC,
	LED_F8,					LED_9,					LED_O,				LED_L,				LED_DOT,					LED_RIGHTALT,			LED_REC,		LED_REC,
	LED_F9,				    LED_0,					LED_P,				LED_COL,			LED_SL,						LED_FN,					LED_REC,		LED_REC,
	LED_F10,				LED_MIS,				LED_OQO,			LED_CC,				LED_REC,					LED_REC,				LED_REC,		LED_REC,
	LED_F11,				LED_EQU,				LED_EQO,			LED_REC,			LED_REC,					LED_APP,				LED_REC,		LED_REC,
	LED_F12,				LED_BACKSPACE,	        LED_K29,			LED_ENTER,			LED_RIGHTSHIFT,				LED_RIGHTCTRL,			LED_REC,		LED_REC,
	LED_PRINT,			    LED_INSERT,			    LED_DELETE,			LED_REC,			LED_REC,					LED_LEFT,				LED_REC,		LED_REC,
	LED_SCRLK,			    LED_HOME,				LED_END,			LED_REC,			LED_UP,						LED_DOWN,				LED_REC,		LED_REC,
	LED_PAUSE,			    LED_PAGEUP,				LED_PAGEDOWN,		LED_REC,	  		LED_REC,					LED_RIGHT,				LED_REC,		LED_REC,
	LED_CALCU,				LED_PADNUMLOCK,			LED_PAD7,			LED_PAD4,	    	LED_PAD1,					LED_REC,				LED_REC,		LED_REC,
	LED_MUTE,				LED_PADNSL,				LED_PAD8,			LED_PAD5,		  	LED_PAD2,					LED_PAD0,				LED_REC,		LED_REC,
	LED_REC,				LED_PADNMU,				LED_PAD9,			LED_PAD6,		  	LED_PAD3,					LED_PADDEL,				LED_REC,		LED_REC,
	LED_REC,				LED_PADNMI,				LED_PADNPL,			LED_REC,			LED_PADENTER,		  		LED_REC,				LED_REC,		LED_REC,
};


const uint8_t LED_MODE6_TAB[][3] =
{
	LED_REC,				LED_ESC,				LED_F1,
	LED_GAT,				LED_1,					LED_2,
	LED_TAB,				LED_Q,					LED_W,
	LED_CAPSLOCK,		LED_A,					LED_REC,
	LED_LEFTSHIFT,	LED_REC,				LED_Z,
	LED_LEFTCTRL,		LED_LEFTALT,		LED_REC,
	LED_S,					LED_X,					LED_LEFTGUI,
	LED_D,					LED_C,					LED_REC,
	LED_F,					LED_V,					LED_REC,
	LED_G,					LED_B,					LED_SPACEBAR,
	LED_H,					LED_N,					LED_REC,
	LED_J,					LED_M,					LED_REC,
	LED_K,					LED_CMA,				LED_RIGHTALT,
	LED_L,					LED_DOT,				LED_FN,
	LED_COL,				LED_SL,					LED_APP,
	LED_CC,					LED_REC,				LED_REC,
	LED_REC,				LED_RIGHTSHIFT,	LED_RIGHTCTRL,
	LED_ENTER,			LED_REC,				LED_REC,
	LED_REC,				LED_REC,				LED_LEFT,
	LED_REC,				LED_UP,					LED_DOWN,
	LED_REC,				LED_REC,				LED_RIGHT,
	LED_PAD4,				LED_PAD1,				LED_PAD0,
	LED_PAD5,				LED_PAD6,				LED_REC,
	LED_PAD2,				LED_PAD3,				LED_PADENTER,
	LED_REC,				LED_PADDEL,			LED_REC,	
	LED_PAD8,				LED_PAD9,				LED_PADNPL,
	LED_PADNSL,			LED_PADNMU,			LED_PADNMI,	
	LED_REC,				LED_MUTE,			LED_REC,
	LED_CALCU,				LED_PADNUMLOCK,	LED_PAD7,	
	LED_PAUSE,			LED_PAGEUP,			LED_PAGEDOWN,
	LED_SCRLK,			LED_HOME,				LED_END,	
	LED_PRINT,			LED_INSERT,			LED_DELETE,
	LED_F12,				LED_REC,				LED_REC,
	LED_F11,				LED_BACKSPACE,	LED_K29,
	LED_F10,				LED_EQU,				LED_EQO,
	LED_F9,					LED_MIS,				LED_OQO,
	LED_F8,					LED_0,					LED_P,
	LED_F7,					LED_9,					LED_O,
	LED_F6,					LED_8,					LED_I,
	LED_F5,					LED_7,					LED_U,	
	LED_REC,				LED_6,					LED_Y,
	LED_F4,					LED_5,					LED_T,
	LED_F3,					LED_4,					LED_R,
	LED_F2,					LED_3,					LED_E,
};
const uint8_t LED_MODE6_TAB_LEN = sizeof(LED_MODE6_TAB)/3;

const uint8_t LED_ROLL_DUTY_TAB[]=
{
																24,		26,		29,		32,		35,		38,		41,		44,
																47,		50,		53,		57,		61,		65,		69,		73,
																77,		81,		85,		89,		94,		99,		104,	109,
																114,	119,	124,	129,	134,	140,	146,	152,
																158,	164,	170,	176,	182,	188,	195,	202,
																209,	216,	223,	230,	237,	244,	251,	255,
																255,	251,	244,	237,	230,	223,	216,	209,
																202,	195,	188,	182,	176,	170,	164,	158,
																152,	146,	140,	134,	129,	124,	119,	114,
																109,	104,	99,		94,		89,		85,		81,		77,
																73,		69,		65,		61,		57,		53,		50,		47,
																44,		41,		38,		35,		32,		29,		26,		24,
};
const uint8_t LED_ROLL_DUTY_TAB_LEN = sizeof(LED_ROLL_DUTY_TAB);

const uint8_t LED_ROLL_INIT_TAB[]=
{
	0,	4,	9,	13,	18,	22,	27,	31,	36,	40,
	45,	49,	54,	58,	63,	67,	72,	76,	81,	85,
	90,	94,	99,
};
const uint8_t LED_ROLL_INIT_TAB_LEN = sizeof(LED_ROLL_INIT_TAB);

const uint8_t LED_M_ROLL_INIT_TAB[]=
{
	0,		10,		20,		30,		40,		50,		60,		70,		80,		90,
	100,	110,	120,	130,	140,	150,	160,	170,	180,	190,
};
const uint8_t LED_M_ROLL_INIT_TAB_LEN = sizeof(LED_M_ROLL_INIT_TAB);

#define                M3                        (96/LED_MODE6_TAB_LEN)
const uint8_t LED_ROTATE_INIT_TAB[]=
{
        0*M3,                1*M3,                2*M3,                3*M3,                4*M3,                5*M3,                6*M3,                7*M3,                8*M3,                9*M3,
        10*M3,        11*M3,        12*M3,        13*M3,        14*M3,        15*M3,        16*M3,        17*M3,        18*M3,        19*M3,
        20*M3,        21*M3,        22*M3,        23*M3,        24*M3,        25*M3,        26*M3,        27*M3,        28*M3,        29*M3,
        30*M3,        31*M3,        32*M3,        33*M3,        34*M3,        35*M3,        36*M3,        37*M3,        38*M3,        39*M3,
        40*M3,        41*M3,        42*M3,        43*M3,        44*M3,        45*M3,        46*M3,        47*M3,        48*M3,        49*M3,
};
const uint8_t LED_ROTATE_INIT_TAB_LEN = sizeof(LED_ROTATE_INIT_TAB);

#define                M4                        (192/LED_MODE6_TAB_LEN)
const uint8_t LED_M_ROTATE_INIT_TAB[]=
{
        0*M4,         1*M4,                2*M4,                3*M4,                4*M4,                5*M4,                6*M4,                7*M4,                8*M4,                9*M4,
        10*M4,        11*M4,        12*M4,        13*M4,        14*M4,        15*M4,        16*M4,        17*M4,        18*M4,        19*M4,
        20*M4,        21*M4,        22*M4,        23*M4,        24*M4,        25*M4,        26*M4,        27*M4,        28*M4,        29*M4,
        30*M4,        31*M4,        32*M4,        33*M4,        34*M4,        35*M4,        36*M4,        37*M4,        38*M4,        39*M4,
        40*M4,        41*M4,        42*M4,         43*M4,        //44*M4,     45*M4,        46*M4,    
};
const uint8_t LED_M_ROTATE_INIT_TAB_LEN = sizeof(LED_M_ROTATE_INIT_TAB);


const uint8_t LED_M_VERTICAL_INIT_TAB[]=
{
	0,	23,		46,		69,		92,		115,
};
const uint8_t LED_M_VERTICAL_INIT_TAB_LEN = sizeof(LED_M_VERTICAL_INIT_TAB);

const uint8_t LED_VERTICAL_INIT_TAB[]=
{
	0,	16,		32,		48,		64,		72,
};
const uint8_t LED_VERTICAL_INIT_TAB_LEN = sizeof(LED_VERTICAL_INIT_TAB);




const uint8_t LED_SPRING_INIT_TAB[]=
{
	0,	8,	16,	24,	32,	40,	48,	56,	64,	72,	80,	88,
};
const uint8_t LED_SPRING_INIT_TAB_LEN = sizeof(LED_SPRING_INIT_TAB);

const uint8_t LED_M_SPRING_INIT_TAB[]=
{
	0,	14,		28,		42,		56,		70,		84,		98,		112,	126,	140,	154,	
};

const uint8_t LED_M_SPRING_INIT_TAB_LEN = sizeof(LED_M_SPRING_INIT_TAB);

const uint8_t LED_FLOWER_INIT_TAB[] = 
{
	0,	32,		64,		96,		128,	160,
};

const uint8_t LED_S_INIT_TAB[]=
{
	0x02,	0x04,	0x08,	0x10,	0x20,	0x40,	0x20,	0x10,	0x08,	0x04,	0x02,	0x04,
	0x08,	0x10,	0x20,	0x40,	0x20,	0x10,	0x08,	0x04,	0x02,	0x04,	0x08,
};
const uint8_t LED_S_INIT_TAB_LEN = sizeof(LED_S_INIT_TAB);

const uint8_t LED_SRAIN_INIT_TAB[]=
{
	0x01,	0x04,	0x10,	0x02,	0x40,	0x08,	0x20,	0x02,	0x08,	0x40,
	0x10,	0x01,	0x04,	0x40,	0x02,	0x08,	0x01,	0x04,	0x10,	0x20,
	0x40,	0x02,	0x01,
};
const uint8_t LED_SRAIN_INIT_TAB_LEN = sizeof(LED_SRAIN_INIT_TAB);

const uint8_t LED_WIND_INIT_TAB[]=
{
	0x01,	0x02,	0x04,	0x08,	0x10,	0x20,	0x01,	0x02,	0x04,	0x08,
	0x10,	0x20,	0x01,	0x02,	0x04,	0x08,	0x10,	0x20,	0x01,	0x02,
	0x04,	0x08,	0x10,
};
const uint8_t LED_WIND_INIT_TAB_LEN = sizeof(LED_WIND_INIT_TAB);

/*32级gamma补偿数据*/	
const uint8_t gamma32[32] =	{ 0,		1,		2,		4,		6,		10,		13,		18,
															22,		28,		33,		39,		46,		53,		61,		69,
															78,		86,		96,		106,	116,	126,	138,	149,
															161,	173,	186,	199,	212,	226,	240,	255};
/*64级gamma补偿数据*/
const uint8_t LED_BREATH_TAB[] =
{
		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		12,		14,		16,		18,		20,		22,
		24,		26,		29,		32,		35,		38,		41,		44,
		47,		50,		53,		57,		61,		65,		69,		73,
		77,		81,		85,		89,		94,		99,		104,	109,
		114,	119,	124,	129,	134,	140,	146,	152,
		158,	164,	170,	176,	182,	188,	195,	202,
		209,	216,	223,	230,	237,	244,	251,	255,

		255,	251,	244,	237,	230,	223,	216,	209,
		202,	195,	188,	182,	176,	170,	164,	158,
		152,	146,	140,	134,	129,	124,	119,	114,
		109,	104,	99,		94,		89,		85,		81,		77,
		73,		69,		65,		61,		57,		53,		50,		47,
		44,		41,		38,		35,		32,		29,		26,		24,
		22,		20,		18,		16,		14,		12,		0,		0,
		0,		0,		0,		0,		0,		0,		0,		0,
};
const uint8_t LED_HalfGamma64_TAB_LEN	= 64;
const uint8_t LED_BREATH_TAB_LEN = 128;
															
const uint8_t LED_SPECTRUM_TAB[]=
{
//红-->黄
		255,	255,	255,	255,	255,	255,	255,	255,	255,	255,	
		255,	255,	255,	255,	255,	255,	255,	255,	255,	255,	
		255,	255,	255,	255,	255,	255,	255,	255,	255,	255,	
		255,	255,	
//黄-->绿
		255,	240,	226,	212,	199,	186,	173,	161,	149,	138,	
		126,	116,	106,	96,		86,		78,		69,		61,		53,		46,	
		39,		33,		28,		22,		18,		13,		10,		6,		4,		2,
		1,		0,
//绿-->青
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,	
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		
//青-->蓝
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,	
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		
//蓝-->紫
		0,		1,		2,		4,		6,		10,		13,		18,		22,		28,		
		33,		39,		46,		53,		61,		69,		78,		86,		96,		106,	
		116,	126,	138,	149,	161,	173,	186,	199,	212,	226,	
		240,	255,	

//紫-->红
		255,	255,	255,	255,	255,	255,	255,	255,	255,	255,	
		255,	255,	255,	255,	255,	255,	255,	255,	255,	255,	
		255,	255,	255,	255,	255,	255,	255,	255,	255,	255,	
		255,	255,	
};
const uint8_t LED_SPECTRUM_TAB_LEN = 192;		

const uint8_t LED_SPECTRUM64_TAB[]=
{
//红-->黄
		63,		63,		63,		63,		63,		63,		63,		63,		63,		63,	
		63,		63,		63,		63,		63,		63,		63,		63,		63,		63,	
		63,		63,		63,		63,		63,		63,		63,		63,		63,		63,	
		63,		63,	
//黄-->绿
		63,		60,		56,		53,		50,		46,		43,		40,		38,		36,	
		34,		32,		30,		28,		26,		24,		22,		20,		18,		16,	
		14,		12,		10,		8,		7,		6,		5,		4,		3,		2,
		1,		0,
//绿-->青
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,	
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		
//青-->蓝
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,	
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
		0,		0,		
//蓝-->紫
		0,		1,		2,		3,		4,		5,		6,		7,		8,		10,		
		12,		14,		16,		18,		20,		22,		24,		26,		28,		30,	
		32,		34,		36,		38,		40,		43,		46,		50,		53,		56,	
		60,		63,	

//紫-->红
		63,		63,		63,		63,		63,		63,		63,		63,		63,		63,	
		63,		63,		63,		63,		63,		63,		63,		63,		63,		63,	
		63,		63,		63,		63,		63,		63,		63,		63,		63,		63,	
		63,		63,	
};
const uint8_t LED_SPECTRUM64_TAB_LEN = 192;



const uint8_t LED_STAR_INIT_TAB[][2]=
{
	1,	120,
	3,	23,
	4,	79,
	6,	100,
	5,	200,
	0,	155,
//6	
	7,	145,
	2,	99,
	6,	44,
	1,	180,
	0,	210,
	4,	10,
//12	
	5,	130,
	3,	80,
	6,	10,
	2,	210,
	3,	45,
	0,	180,
//18	
	1,	120,
	4,	211,
	5,	255,
	2,	20,
	1,	65,
	6,	100,
//24	
	3,	90,
	0,	175,
	2,	240,
	4,	100,
	5,	60,
	1,	10,
//30	
	3,	245,
	4,	76,
	0,	180,
	5,	200,
	2,	100,
	3,	30,
//36	
	1,	200,
	4,	180,
	0,	35,
	3,	250,
	5,	120,
	1,	90,
//42	
	2,	70,
	4,	200,
	6,	150,
	3,	35,
	5,	140,
	2,	10,
//48	
	4,	125,
	0,	234,
	1,	195,
	3,	160,
	2,	65,
	6,	20,
//54	
	4,	210,
	5,	155,
	6,	230,
	3,	23,
	0,	120,
	6,	100,
//60	
	5,	200,
	4,	75,
	3,	60,
	2,	89,
	6,	34,
	1,	23,
//66	
	0,	210,
	4,	10,
	5,	130,
	3,	80,
	6,	180,
	2,	245,
//72	
	3,	150,
	0,	80,
	1,	120,
	4,	230,
	5,	255,
	2,	30,
//78	
	1,	30,
	6,	100,
	3,	90,
	0,	150,
	2,	240,
	4,	211,
//84	
	5,	60,
	1,	10,
	3,	245,
	4,	122,
	0,	180,
	6,	200,
//90	
	2,	100,
	3,	30,
	1,	200,
	4,	80,
	0,	165,
	3,	250,
//96	
	5,	120,
	1,	60,
	2,	170,
	4,	240,
	6,	210,
	3,	9,
//102	
	5,	110,
	2,	5,
	4,	80,
	0,	210,
	1,	190,
	3,	150,
//108	
	2,	50,
	6,	100,
	4,	210,
	5,	80,
	6,	10,
	2,	198,
//114	
	3,	30,
	0,	80,
	1,	120,
	4,	150,
	2,	20,
	5,	225,
//120	
	1,	35,
	6,	80,	
	0,	210,
	4,	120,
	3,	188,
	2,	250,
};

const uint8_t LED_ALL_COLOUR_TAB[][3]=
{
	41,		36,		33,			//象牙黑
	192,	192,	192,		//灰色
	112,	138,	135,		//冷灰
	112,	128,	105,		//石板灰
	128,	128,	105,		//暖灰色
	
	255,	255,	255,		//白色
	250,	235,	215,		//古董白
	240,	255,	255,		//天蓝色
	245,	245,	245,		//白烟
	255,	235,	205,		//白杏仁
	255,	248,	220,		//cornsilk
	252,	230,	201,		//蛋壳色
	255,	250,	240,		//花白
	220,	220,	220,		//gainsboro
	248,	248,	255,		//ghostWhile
	240,	255,	240,		//蜜露橙
	250,	255,	240,		//象牙白
	250,	240,	230,		//亚麻色
	255,	222,	173,		//navajoWhile
	253,	245,	230,		//old lace	
	255,	245,	238,		//海贝壳色
	255,	250,	250,		//雪白
	
	255,		0,		0,		//红色
	156,	102,	 31,		//砖红
	227,	 23,	 13,		//镉红
	255,	127,	 80,		//珊瑚红
	178,	 34,	 34,		//耐火砖红
	176,	 23,	 31,		//印度红
	176,	 48,	 96,		//栗色
	255,	192,	203,		//粉红
	135,	 38,	 87,		//草莓色
	250,	128,	114,		//橙红色
	255,	 99,	 71,		//番茄红
	255,	 69,	  0,		//桔红
	255,		0,	255,		//深红色
									
	255,	255,		0,		//黄色
	227,	207,	 87,		//香蕉色
	255,	153,	 18,		//镉黄
	235,	142,	 85,		//deugello
	255,	227,	132,		//forum gold
	255,	215,		0,		//金黄色
	218,	165,	105,		//黄花色
	227,  168,	105,		//瓜色
	255,   97,		0,		//橙色
	255,   97,		3,		//镉橙
	237,	145,	 33,		//胡萝卜色
	255,	128,	  0,		//桔黄
	245,	222,	179,		//淡黄色
	
	128,	 42,	 42,		//棕色
	163,	148,	128,		//米色
	138,	 54,	 15,		//锻浓黄土色
	135,	 51,	 36,		//锻棕土色
	210,	105,	 30,		//巧克力色
	255,	125,	 64,		//肉色
	240,	230,	140,		//黄褐色
	188,	143,	143,		//玫瑰红
	199,	 97,	 20,		//肖贡土色
	115,	 74,	 18,		//标土棕
	94,		 38,	 18,		//乌贼墨棕
	160,	 82,	 45,		//赫色
	139,	 69,	 19,		//马棕色
	244,	164,   96,		//沙棕色
	210,	180,	140,		//棕褐色
	
	0,		  0,	255,		//蓝色
	61,		 89,	171,		//钴色
	30,		144,	255,		//dondger blue
	11,		 23,	 70,		//jackie blue
	3,		168,	158,		//锰蓝
	25,		 25,	112,		//深蓝色
	51,		161,	201,		//孔雀蓝
	0,		199,	140,		//土耳其玉色
	176,	224,	230,		//浅灰蓝色
	65,		105,	225,		//品蓝
	106,	 90,	205,		//石板蓝
	135,	206,	235,		//天蓝
	
	0,		255,	255,		//青色
	56,		 94,	 15,		//绿土
	8,		 46,	 84,		//靛青
	127,	255,	212,		//碧绿色	
	64,		224,	208,		//青绿色
				
	0,		255,	  0,		//绿色
	127,	255,	  0,		//黄绿色
	61,		145,	 64,		//钴绿色
	0,		201,	 87,		//翠绿色
	34,		139, 	 34,		//森林绿
	124,	252,	  0,		//草地色
	50,		205,	 50,		//酸橙绿
	189,	252,	201,		//薄荷色
	107,	142,	 35,		//草绿色
	48,		128,	 20,		//暗绿色
	46,		139,	 87,		//海绿色
	0,		255,	127,		//嫩绿色
	
	160,	32,		240,		//紫色
	138,	43,		226,		//紫罗兰色
	160,	102,	211,		//jasoa
	153,	51,		250,		//湖紫色
	218,	112,	214,		//淡紫色
	221,	160,	221,		//梅红色
};
const uint8_t LED_ALL_COLOUR_TAB_LEN = sizeof(LED_ALL_COLOUR_TAB) / sizeof(LED_ALL_COLOUR_TAB[0]);

const uint8_t keyboard_api_led_tab[128]=
{
//row0
	LED_ESC,		
	LED_F1,			
	LED_F2,			
	LED_F3,			
	LED_F4,			
	LED_F5,			
	LED_F6,			
	LED_F7,			
	LED_F8,			
	LED_F9,			
	LED_F10,			
	LED_F11,			
	LED_F12,			
	LED_VOLINC,			
	LED_VOLDEC,			
	LED_MUTE,	
//row0
	LED_GAT,			
	LED_1,			
	LED_2,			
	LED_3,			
	LED_4,			
	LED_5,			
	LED_6,			
	LED_7,			
	LED_8,			
	LED_9,			
	LED_0,			
	LED_MIS,			
	LED_EQU,			
	LED_NUMLOCK,			
	LED_PADNSL,			
	LED_PADNMU,	               
//row2        
	LED_TAB,                                
	LED_Q,                                                
	LED_W,                                        
	LED_E,                                                
	LED_R,                                                
	LED_T,                                                
	LED_Y,                                                
	LED_U,                                                
	LED_I,                                                
	LED_O,                                                
	LED_P,                                                
	LED_OQO,                                        
	LED_EQO,                                        
	LED_PAD7,					
	LED_PAD8,					
	LED_PAD9,                               
//row3
	LED_CAPSLOCK,                        
	LED_A,                                                
	LED_S,                                                
	LED_D,                                                
	LED_F,                                                
	LED_G,                                                
	LED_H,                                                
	LED_J,                                                
	LED_K,                                                
	LED_L,                                                
	LED_COL,                                        
	LED_CC,                                        
	LED_K29,                                        
	LED_PAD4,		
	LED_PAD5,		
	LED_PAD6,                             
//row4
	LED_LEFTSHIFT,                
	LED_Z,                                                
	LED_X,                                                
	LED_C,                                                
	LED_V,                                                
	LED_B,                                                
	LED_N,                                                
	LED_M,                                                
	LED_CMA,                                        
	LED_DOT,                                        
	LED_SL,                                        
	LED_RIGHTSHIFT,        
	LED_ENTER,                                
	LED_PAD1,	
	LED_PAD2,	
	LED_PAD3,	                                                     
//row5        
	LED_LEFTCTRL,                
	LED_LEFTGUI,                                
	LED_LEFTALT,                        
	LED_SPACEBAR,                
	LED_RIGHTALT,                
	LED_FN,                                        
	LED_APP,        
	LED_RIGHTCTRL,                
	LED_LEFT,                                
	LED_DOWN,                                
	LED_UP,                                        
	LED_RIGHT,                                
	LED_BACKSPACE,                
	LED_PAD0,
	LED_PADDEL,
	LED_PADENTER,               
//row6
	LED_CALCU, 
	LED_REC,
	LED_REC,
	LED_PRINT,        
	LED_SCRLK,                
	LED_REC,
	LED_PAUSE,        
	LED_INSERT,                
	LED_HOME,                                
	LED_PAGEUP,                        
	LED_DELETE,                        
	LED_END,                                
	LED_PAGEDOWN,  
	LED_PADNMI,
	LED_PADNPL,       
	LED_REC,                                
	            
//row7
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
	LED_REC,
};
const uint8_t LED_LIGHT_TAB[8] = 
{
	0,
	0,
	32,
	64,
	96,
	110,
	110,
	128,
};

// const uint8_t BLED_LIGHT_TAB[8] = 
// {
// 	0,
// 	0,
// 	2,
// 	4,
// 	6,
// 	8,
// 	8,
// 	8,
// };

const uint8_t LED_API_LIGHT_TAB[17] = 
{
	0,
	16,
	32,	
	48,
	64,
	80,
	96,
	112,
	128,
	144,
	160,
	176,
	192,
	208,
	224,
	240,
	255,
};

const uint8_t LED_SPEED_TAB[8] =
{
	255,					//rLED_SpeedParam越小速度越快
	255,
	200,
	150,
	100,
	75,
	40,
	40,
};

const uint8_t LED_API_SPEED_TAB[17] =
{
	255,					//rLED_SpeedParam越小速度越快
	255,
	240,
	224,
	208,
	192,
	176,
	160,
	146,
	132,
	118,	
	104,	
	90,	
	76,	
	62,	
	48,		
	34,	
};

const uint8_t BLED_BREATH_TAB[] = 
{
		0,		1,		2,		3,		4,		5,		6,		7,		8,		10,		
		12,		14,		16,		18,		20,		22,		24,		26,		28,		30,	
		32,		34,		36,		38,		40,		43,		46,		50,		53,		56,	
		60,		63,	
		63,		60,		56,		53,		50,		46,		43,		40,		38,		36,	
		34,		32,		30,		28,		26,		24,		22,		20,		18,		16,	
		14,		12,		10,		8,		7,		6,		5,		4,		3,		2,
		1,		0,
};
const uint8_t BLED_BREATH_TAB_LEN = sizeof(BLED_BREATH_TAB);

const uint8_t API_MODE_SWITCH_TAB[20] = {	0,1,	2,	3,	4,	5,	6,	7,	8, 9,10, 11, 12, 13, 14, 15, 16, 17,	18,	19,};

const uint8_t LED_PINWHELL_TAB[]=
{
    LED_O,                                        LED_9,                                                LED_F7,                                        LED_REC,
	LED_I,                                        LED_8,                                                LED_F6,                                        LED_REC,
	LED_F5,                                        LED_7,                                                LED_REC,                
	LED_F4,                                        LED_6,                                                LED_U,                                        LED_REC,
	LED_F3,                                        LED_5,                                                LED_Y,                                        LED_REC,
	LED_F2,                                        LED_4,                                                LED_T,                                        LED_REC,
	LED_F1,                                        LED_3,                                                LED_R,                                        LED_REC,
	LED_ESC,                                LED_2,                                                LED_E,                                        LED_REC,
	LED_GAT,                                LED_1,                                                LED_W,                                        LED_REC,
	LED_TAB,                                LED_Q,                                                LED_REC,                
	LED_CAPSLOCK,                LED_A,                                                LED_S,                                        LED_D,                        LED_F,                                LED_G,                LED_H, LED_REC,
	LED_LEFTSHIFT,        LED_Z,                                                LED_X,                                        LED_C,                        LED_V,                                LED_B,          LED_J, LED_REC,
	LED_LEFTCTRL,                LED_LEFTGUI,                        LED_REC,        
	LED_LEFTALT,                LED_REC,                        
	LED_SPACEBAR,                LED_J,LED_N,                        LED_M,                                        LED_REC,
	LED_K,                                        LED_CMA,        LED_RIGHTALT,                                  LED_REC,               
	LED_L,                                        LED_DOT,                                        LED_FN,                                        LED_REC,
	LED_SL,                          LED_APP,                LED_RIGHTCTRL, LED_REC,               
	LED_RIGHTSHIFT,LED_COL,LED_CC,LED_REC,
	LED_LEFT,                    LED_DOWN,                         LED_ENTER,                        LED_UP,                LED_RIGHT,LED_REC,
	LED_PAD0,                                LED_PADDEL,                                LED_PAD1,                LED_REC,                
	LED_PAD2,        LED_PAD4,LED_PAD5,LED_PAD3,LED_PADENTER,                LED_PAD6,                                        LED_PADNPL,        LED_REC,
	LED_PAD9,                        LED_PADNMI,        LED_PADNMU,LED_REC,
	LED_PAD8,                                LED_PADNSL,                          LED_PAD7,        LED_PADNUMLOCK,      LED_END,                 LED_PAGEDOWN,        LED_PAGEUP,LED_REC,
	LED_PAUSE,   LED_CALCU,  LED_MUTE,  LED_REC,
	LED_SCRLK,        LED_HOME,          LED_INSERT,LED_REC,
	LED_PRINT,LED_DELETE,LED_K29,        LED_REC,
	LED_BACKSPACE,        LED_EQO,        LED_F12,    LED_F11,LED_REC,
	LED_OQO,LED_EQU,        LED_MIS,        LED_F10,LED_F9,        LED_REC,
	LED_F8,                                        LED_0,                                                LED_P,
};
const uint8_t LED_PINWHELL_TAB_LEN = sizeof(LED_PINWHELL_TAB);


const uint8_t SPECTRUM_COLOUR_TAB[][3] =
{
//红-->黄
		255,	0,		0,
		255,	1,		0,
		255,	2,		0,
		255,	4,		0,	
		255,	6,		0,
		255,	10,		0,
		255,	13,		0,
		255,	18,		0,       
		255,	22,		0,
		255, 	28,  	0,
		255,	33,		0,
		255,	39,		0,
		255,	46,		0,
		255,	53,		0,
		255,	61,		0,
		255,	69,		0,
		255,	78,		0,
		255,	86,		0,
		255,	96,		0,
		255,	106,		0,
		255,	116,		0,
		255,	126,		0,
		255,	138,		0,       
		255,	149,		0,
		255, 	161,  	0,
		255,	173,		0,
		255,	186,		0,
		255,	199,		0,
		255,	212,		0,
		255,	226,		0,
		255,	240,		0,
		255,	255,		0,
//黄-->绿
		255,	255,	0,
		240,	255,	0,
		226,	255,	0,
		212,	255,	0,
		199,	255,  0,
		186,	255,	0,
		173,	255,	0,
		161,	255,	0,
		149,	255, 	0,
		138,	255,	0,
		126,	255,	0,
		116,	255,	0,
		106,	255,	0,
		96,		255,	0,
		86,		255,	0,
		78,		255,	0,
		69,		255,	0,
		61,		255,	0,
		53,		255,	0,
		46,		255,  0,
		39,		255,	0,
		33,		255,	0,
		28,		255,	0,
		22,		255, 	0,
		18,		255,	0,
		13,		255,	0,
		10,		255,	0,
		6,		255,	0,
		4,		255,	0,
		2,		255,	0,
		1,		255,	0,
		0,		255,	0,
//绿-->青
		0,	255,		0,
		0,	255,		1,
		0,	255,		2,
		0,	255,		4,
		0,	255,		6,
		0,	255,		10,
		0,	255,		13,
		0,	255,		18,
		0,	255,  	22,
		0, 	255,		28,
		0,	255,		33,
		0,	255,		39,
		0,	255,		46,
		0,	255,		53,
		0,	255,		61,
		0,	255,		69,
		0,	255,		78,
		0,	255,		86,
		0,	255,		96,
		0,	255,		106,
		0,	255,		116,
		0,	255,		126,
		0,	255,		138,
		0,	255,  	149,
		0, 	255,		161,
		0,	255,		173,
		0,	255,		186,
		0,	255,		199,
		0,	255,		212,
		0,	255,		226,
		0,	255,		240,
		0,	255,		255,
//青-->蓝
		0,	255,	255,
		0,	240,	255,
		0,	226,	255,
		0,	212,	255,
		0,	199,	255,
		0,	186,	255,
		0,	173,	255,
		0,	161,	255,
		0,	149,	255,
		0,	138,	255,
		0,	126,	255,
		0,	116,	255,
		0,	106,	255,
		0,	96,		255,
		0,	86,		255,
		0,	78,		255,
		0,	69,		255,
		0,	61,		255,
		0,	53,		255,
		0,	46,		255,
		0,	39,		255,
		0,	33,		255,
		0,	28,		255,
		0,	22,		255,
		0,	18,		255,
		0,	13,		255,
		0,	10,		255,
		0,	6,		255,
		0,	4,		255,
		0,	2,		255,
		0,	1,		255,
		0,	0,		255,
//蓝-->紫
		0,		0,	255,
		1,		0,	255,
		2,		0,	255,
		4,		0,	255,
		6,		0,	255,
		10,		0,	255,
		13,		0,	255,
		18,		0,	255,
		22,		0,	255,
		28,		0,	255,
		33,		0,	255,
		39,		0,	255,
		46,		0,	255,
		53,		0,	255,
		61,		0,	255,
		69,		0,	255,
		78,		0,	255,
		86,		0,	255,
		96,		0,	255,
		106,	0,	255,
		116,	0,	255,
		126,	0,	255,
		138,	0,	255,
		149,	0,	255,
		161,	0,	255,
		173,	0,	255,
		186,	0,	255,
		199,	0,	255,
		212,	0,	255,
		226,	0,	255,
		240,	0,	255,
		255,	0,	255,

//紫-->红
		255,	0,	255,
		255,	0,	240,
		255,	0,	226,
		255,	0,	212,
		255,	0,	199,
		255,	0,	186,
		255,	0,	173,
		255,	0,	161,
		255,	0,	149,
		255,	0,	138,
		255,	0,	126,
		255,	0,	116,
		255,	0,	106,
		255,	0,	96,
		255,	0,	86,
		255,	0,	78,
		255,	0,	69,
		255,	0,	61,
		255,	0,	53,
		255,	0,	46,
		255,	0,	39,
		255,	0,	33,
		255,	0,	28,
		255,	0,	22,
		255,	0,	18,
		255,	0,	13,
		255,	0,	10,
		255,	0,	6,
		255,	0,	4,
		255,	0,	2,
		255,	0,	1,
		255,	0,	0,
};

const uint8_t SPECTRUM_COLOUR_TAB_LEN = sizeof(SPECTRUM_COLOUR_TAB)/3;


//两个圈
const uint8_t LED_CIRCLEDOUBLE_TAB[][32] = {
	// 第1-2行：R键区域
    LED_R,      LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    
    LED_END,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,

    // 第3-4行：数字键和功能键区域
    LED_REC,    LED_4,   LED_5,   LED_E,   LED_T,   LED_D,   LED_F,   LED_REC,
    LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    
    LED_REC,    LED_HOME, LED_INSERT, LED_PAGEDOWN, LED_PAGEUP, LED_DELETE, LED_REC, LED_REC,
    LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,

    // 第5-6行：F键和主字母行上半部分
    LED_REC,    LED_REC, LED_F3,  LED_F4,  LED_REC, LED_6,   LED_W,   LED_Y,
    LED_S,      LED_H,   LED_X,   LED_C,   LED_V,   LED_B,   LED_3,   LED_G,
    
    LED_REC,    LED_REC, LED_PRINT, LED_SCRLK, LED_PAUSE, LED_PAD7, LED_PAD4, LED_UP,
    LED_REC, LED_K29, LED_RIGHTSHIFT, LED_ENTER, LED_LEFT, LED_DOWN, LED_RIGHT, LED_REC,

    // 第7-8行：主字母行下半部分和控制键
    LED_F5,     LED_7,   LED_U,   LED_J,   LED_N,   LED_SPACEBAR, LED_LEFTALT, LED_REC,
    LED_Z,      LED_A,   LED_Q,   LED_REC, LED_REC, LED_2,   LED_F2,  LED_REC,
    
    LED_F12,    LED_F11, LED_REC, LED_PADNUMLOCK, LED_PAD1, LED_PAD0, LED_BACKSPACE, LED_CALCU,
    LED_RIGHTCTRL, LED_APP, LED_SL, LED_CC, LED_COL, LED_EQO, LED_OQO, LED_EQU,

    // 第9-10行：功能键和数字键区域
	LED_F6,     LED_8,   LED_I,   LED_K,   LED_M,   LED_F1,  LED_1,   LED_LEFTGUI,
    LED_F10,     LED_MIS,   LED_P,   LED_L,   LED_CMA, LED_RIGHTALT, LED_FN, LED_REC,
		
	LED_REC,    LED_MUTE, LED_PADNSL, LED_PAD2, LED_PAD5, LED_PAD8, LED_PAD6, LED_PAD9,
    LED_REC,    LED_REC, LED_REC, LED_REC,LED_REC, LED_REC, LED_REC,LED_REC,

    // 第11-12行：顶部控制键和方向键
    LED_ESC,    LED_GAT, LED_TAB, LED_CAPSLOCK, LED_LEFTSHIFT, LED_REC, LED_LEFTCTRL, LED_REC,
    LED_F7,LED_F8,LED_F9, LED_9,    LED_0,   LED_O,   LED_DOT,  LED_REC,
    

	LED_REC,    LED_REC,    LED_REC, LED_REC, LED_REC,LED_REC, LED_REC, LED_REC,
	LED_REC,    LED_REC, LED_PADNMU, LED_PADNMI,LED_PADNPL, LED_PAD3, LED_PADDEL, LED_PADENTER,
    // // 第1-2行：R键区域
    // LED_R,      LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    // LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    
    // LED_END,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    // LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,

    // // 第3-4行：数字键和功能键区域
    // LED_REC,    LED_4,   LED_5,   LED_E,   LED_T,   LED_D,   LED_F,   LED_REC,
    // LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,
    
    // LED_REC,    LED_HOME, LED_INSERT, LED_PAGEDOWN, LED_PAGEUP, LED_DELETE, LED_REC, LED_REC,
    // LED_REC,    LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC, LED_REC,

    // // 第5-6行：F键和主字母行上半部分
    // LED_REC,    LED_REC, LED_F3,  LED_F4,  LED_REC, LED_6,   LED_W,   LED_Y,
    // LED_S,      LED_H,   LED_X,   LED_C,   LED_V,   LED_B,   LED_3,   LED_G,
    
    // LED_REC,    LED_REC, LED_PRINT, LED_SCRLK, LED_PAUSE, LED_PAD7, LED_PAD4, LED_UP,
    // LED_REC, LED_K29, LED_RIGHTSHIFT, LED_ENTER, LED_LEFT, LED_DOWN, LED_RIGHT, LED_REC,

    // // 第7-8行：主字母行下半部分和控制键
    // LED_F5,     LED_7,   LED_U,   LED_J,   LED_N,   LED_SPACEBAR, LED_LEFTALT, LED_REC,
    // LED_Z,      LED_A,   LED_Q,   LED_REC, LED_REC, LED_2,   LED_F2,  LED_REC,
    
    // LED_F12,    LED_F11, LED_CALCU, LED_PADNUMLOCK, LED_PAD1, LED_PAD0, LED_BACKSPACE, LED_REC,
    // LED_RIGHTCTRL, LED_APP, LED_SL, LED_CC, LED_COL, LED_EQO, LED_OQO, LED_EQU,

    // // 第9-10行：功能键和数字键区域
	// LED_F6,     LED_8,   LED_I,   LED_K,   LED_M,   LED_F1,  LED_1,   LED_LEFTGUI,
    // LED_F10,     LED_MIS,   LED_P,   LED_L,   LED_CMA, LED_RIGHTALT, LED_FN, LED_MUTE,
		
	// LED_REC,    LED_REC, LED_PADNSL, LED_PAD2, LED_PAD5, LED_PAD8, LED_PAD6, LED_PAD9,
    // LED_REC,    LED_REC, LED_REC, LED_REC,LED_REC, LED_REC, LED_REC,LED_REC,

    // // 第11-12行：顶部控制键和方向键
    // LED_ESC,    LED_GAT, LED_TAB, LED_CAPSLOCK, LED_LEFTSHIFT, LED_REC, LED_LEFTCTRL, LED_REC,
    // LED_F7,LED_F8,LED_F9, LED_9,    LED_0,   LED_O,   LED_DOT,  LED_REC,
    
	// LED_REC,    LED_REC,    LED_REC, LED_REC, LED_REC,LED_REC, LED_REC, LED_REC,
	// LED_REC,    LED_REC, LED_PADNMU, LED_PADNMI,LED_PADNPL, LED_PAD3, LED_PADDEL, LED_PADENTER,
};
const uint8_t LED_CIRCLEDOUBLE_TAB_LEN = sizeof(LED_CIRCLEDOUBLE_TAB)/32;
const uint8_t LED_CIRCLEDOUBLE_ONELine_NUM	= 32;

const uint8_t LED_GIFLOVE_TAB[]=
{                                                
        LED_8,         LED_9,                      LED_MIS,                LED_EQU,         
        LED_U,        LED_I,        LED_O,        LED_P,                LED_OQO,                LED_EQO,        
        LED_J,LED_K,LED_L,LED_COL,LED_CC,
        LED_CMA,LED_DOT,LED_SL,
        LED_RIGHTALT,
};
const uint8_t LED_GIFLOVE_TAB_LEN = sizeof(LED_GIFLOVE_TAB);

const uint8_t LED_GIF_TAB[]=
{	        	
	LED_ESC,	LED_F1,	LED_F2,	LED_F3,	LED_F4,	LED_F5,	LED_F6,	LED_F7,	LED_F8,	LED_F9,	LED_F10,LED_F11,LED_F12,LED_PRINT,LED_SCRLK,LED_PAUSE,	LED_CALCU,	LED_MUTE,		        	
	LED_GAT,LED_1, 	LED_2,	LED_3, 	LED_4, 	LED_5, 	LED_6, 	LED_7, 	LED_8, 	LED_9, 	LED_0,		LED_MIS,		LED_EQU, 	LED_BACKSPACE,LED_INSERT,LED_HOME,LED_PAGEUP,LED_PADNUMLOCK,LED_PADNSL,LED_PADNMU,LED_PADNMI,
	LED_TAB, 		LED_Q, 	LED_W, 	LED_E, 	LED_R, 	LED_T, 	LED_Y, 	LED_U,	LED_I,	LED_O,	LED_P,		LED_OQO,		LED_EQO,	LED_K29,LED_DELETE,LED_END,LED_PAGEDOWN,LED_PAD7,LED_PAD8,LED_PAD9,LED_PADNPL,
	LED_CAPSLOCK,	LED_A,LED_S,LED_D,LED_F,LED_G,LED_H,LED_J,LED_K,LED_L,LED_COL,LED_CC,LED_ENTER,LED_PAD4,LED_PAD5,LED_PAD6,
	LED_LEFTSHIFT,LED_Z,LED_X,LED_C,LED_V,LED_B,LED_N,LED_M,	LED_CMA,LED_DOT,LED_SL,LED_RIGHTSHIFT,LED_UP,LED_PAD1,LED_PAD2,LED_PAD3,LED_PADENTER,
	LED_LEFTCTRL,LED_LEFTGUI,LED_LEFTALT,LED_SPACEBAR,LED_RIGHTALT,LED_FN,LED_APP,LED_RIGHTCTRL,LED_LEFT,LED_DOWN,LED_RIGHT,LED_PAD0,LED_PADDEL,
	
};
const uint8_t LED_GIF_TAB_LEN = sizeof(LED_GIF_TAB);
