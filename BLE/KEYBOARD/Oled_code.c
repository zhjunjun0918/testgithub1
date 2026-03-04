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
#include "LED_Code.h"
#include "LED_Display.h"
#include "OLED_Code.h"
#include "OLED_Display.h"
/*_____ D E C L A R A T I O N S ____________________________________________*/

/*_____ D E F I N I T I O N S ______________________________________________*/

/*_____ M A C R O S ________________________________________________________*/


/*_____ F U N C T I O N S __________________________________________________*/
/*_____ D E F I N I T I O N S ______________________________________________*/

/*_____ M A C R O S ________________________________________________________*/


/*_____ F U N C T I O N S __________________________________________________*/
const uint8_t OLED_SwitchMode_TAB[][2]=
{
	OLED_SPECTRUM_COLOUR_SET,
	OLED_ROLL_COLOUR_SET,
	OLED_CONST_COLOUR_SET,
//	OLED_SNAKE_COLOUR_SET,
	OLED_BREATH_COLOUR_SET,
	OLED_OFF_COLOUR_SET,
	
};

const uint8_t OLED_BaseColour_TAB[][3]=
{
	0x00,	0x00,	0xff,			//蓝色	
	0xff,	0xff,	0x00,			//黄色
	0xff,	0x00,	0x80,			//粉红
	0x00,	0xff,	0xff,			//青色	
	0xff,	0xa0,	0xf0,			//白色
	0xff,	0x00,	0x00,			//红色
	0x00,	0xff,	0x00,			//绿色
};


const uint8_t OLED_ROLL_DUTY_TAB[]=
{
	3,		7,		11,		15,		19,		23,		27,		31,
	35,		40,		45,		50,		55,		60,		65,		70,
	75,		80,		85,		89,		94,		99,		104,	109,
	114,	119,	124,	129,	134,	140,	146,	152,
	158,	164,	170,	176,	182,	188,	195,	202,
	209,	216,	223,	230,	237,	244,	251,	255,
	255,	251,	244,	237,	230,	223,	216,	209,
	202,	195,	188,	182,	176,	170,	164,	158,
	152,	146,	140,	134,	129,	124,	119,	114,
	109,	104,	99,		94,		89,		85,		80,		75,
	70,		65,		60,		55,		50,		45,		40,		35,
	31,		27,		23,		19,		15,		11,		7,		3,
};

const uint8_t OLED_ROLL_DUTY_TAB_LEN = sizeof(OLED_ROLL_DUTY_TAB);

const uint8_t OLED_ROLL_INIT_TAB[]=
{
	0,		3,		7,		10,		14,		17,		21,		24,		28,		31,
		35,		38,		42,		45,		49,		52,		56,		59,		63,		66,
		70,		73,		77,		80,		84,		87,		0,		3,		7,		10,	
		14,		17,		21,		24,		28,		31,		35,		38,		42,		45,	
		49,		52,		56,		59,		63,		66,		70,		73,		77,		80,
		83,		86,		89,		
};
const uint8_t OLED_ROLL_INIT_TAB_LEN = sizeof(OLED_ROLL_INIT_TAB);

#define		M5			(204/10)
const uint8_t OLED_M_ROLL_INIT_TAB[]=
{
	// 0,		8,		16,		24,		32,		40,		48,		56,		64,		72,			
	// 80,		88,		96,		104,	112,	120,	127,	134,	140,	146,
	// 152,	158,	
	0,10,20,30,40,50,
		// 0*M5,		1*M5,		2*M5,		3*M5,		4*M5,		5*M5,    6*M5,		7*M5,		8*M5,		9*M5,
};
const uint8_t OLED_M_ROLL_INIT_TAB_LEN = sizeof(OLED_M_ROLL_INIT_TAB);

const uint16_t OLED_M_SNAKE_INIT_TAB[] =
{
	10,		34,		58,		106,		130,	154,
};
const uint16_t OLED_SNAKE_SPECTRUM_LEN	 = sizeof OLED_M_SNAKE_INIT_TAB;

const uint8_t OLED_LINE_TAB[][2] =
{
  LED_LOGO1,LED_REC,
  LED_LOGO2,LED_REC,
  LED_LOGO3,LED_REC,
  LED_LOGO4,LED_REC,
  LED_LOGO5,LED_REC,
//   LED_LOGO6,LED_REC,
};
const uint8_t OLED_LINE_TAB_LEN = sizeof(OLED_LINE_TAB)/2;

const uint8_t OLED_M_ROLL_TAB[][2]=
{
	OLED1,	OLED18,
	OLED2,	OLED19,
	OLED3,	OLED20,
	OLED4,	OLED21,
	OLED5,	OLED22,
	OLED6,	OLED23,
};
const uint8_t OLED_M_ROLL_TAB_LEN	= sizeof(OLED_M_ROLL_TAB)/2;

const uint8_t OLED_SPRING_TAB[][2]=
{
	OLED1,	OLED15,
	OLED2,	OLED16,
	OLED3,	OLED17,
	OLED4,	OLED18,
	OLED5,	OLED19,
	OLED6,	OLED20,
	OLED7,	OLED21,
	OLED8,	OLED22,
	OLED9,	OLED23,
};
const uint8_t OLED_SPRING_TAB_LEN	= sizeof(OLED_SPRING_TAB)/2;

const uint8_t OLED_SPRING_INIT_TAB[]=
{
		0,		6,		12,		18,		24,		30,		36,		42,		48,		54,		60,		66,
		72,		78,		84,		90,	
};
const uint8_t OLED_SPRING_INIT_TAB_LEN = sizeof(OLED_SPRING_INIT_TAB);

const uint8_t OLED_M_SPRING_INIT_TAB[]=
{
		0,		12,		24,		36,		48,		64,		72,		84,		96,		108,	120,	132,	144,	156,	168,	180,
};
const uint8_t OLED_M_SPRING_INIT_TAB_LEN = sizeof(OLED_M_SPRING_INIT_TAB);

const uint16_t OLED_M_ROTATE_INIT_TAB[]=
{
	0,		40,		80,		120,	160,	200,	240,	280,	320,	360,	
	400,	440,	480,	520,	560,	600,	640,	680,	700,
};
const uint8_t OLED_M_ROTATE_INIT_TAB_LEN = sizeof(OLED_M_ROTATE_INIT_TAB);
const uint16_t SPECTRUM_COLOUR_ROTATE_LEN = 768;

const uint8_t OLED_LIGHT_TAB[8] = 
{
	0,
	0,
	32,//64,	
	100,//100
	160,//160,
	255,//255
	255,//255
	255,
};

const uint8_t OLED_API_LIGHT_TAB[17] = 
{
	0,
	25,
	40,//64,	
	55,//100
	60,//160,
	75,//255
	75,//255
	75,
};

const uint8_t OLED_SPEED_TAB[8]=
{
	255,					//rLED_SpeedParam越小速度越快
	255,
	100,
	50,
	50,
	// 255,					//rLED_SpeedParam越小速度越快
	// 255,
	// 200,
	// 150,
	// 100,
	// 75,
	// 25,
	// 25,
};

const uint8_t OLED_API_SPEED_TAB[17] =
{
	255,					//rLED_SpeedParam越小速度越快
	255,
	150,
	100,
	75,
	25,
	25,
	25,		
};
