#ifndef __SN32F240_LED_CODE_H
#define __SN32F240_LED_CODE_H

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


/*_____ D E F I N I T I O N S ______________________________________________*/
#define			LED_REC						113

#define			LED_ESC						0
#define			LED_F1						1
#define			LED_F2						2
#define			LED_F3						3
#define			LED_F4						4
#define			LED_F5						5
#define			LED_F6						6
#define			LED_F7					 	7
#define			LED_F8						8
#define			LED_F9						9
#define			LED_F10						10
#define			LED_F11						11
#define			LED_F12						12
#define			LED_PRINT					13
#define			LED_SCRLK					14
#define			LED_PAUSE					15
#define			LED_CALCU				    16
#define			LED_MUTE				    17

#define			LED_VOLDEC				    LED_REC
#define			LED_VOLINC				    LED_REC

#define         LED_PADNMI       			    18	//; keypad -
#define         LED_PADNMU      			    19	// keypad *
#define         LED_PADNSL          		    20  // /
#define         LED_PADNUMLOCK	    		    21
#define			LED_PAGEUP				        22
#define			LED_HOME					    23
#define			LED_INSERT					    24


#define			LED_BACKSPACE					25
#define			LED_EQU 				        26
#define         LED_MIS    		    	        27
#define			LED_0		 	                28
#define			LED_9					  	    29			//=+
#define			LED_8				            30			//-_
#define			LED_7						    31
#define			LED_6					   	    32
#define			LED_5						    33 
#define			LED_4					        34 
#define			LED_3					   	    35 
#define			LED_2					  	    36 
#define			LED_1					        37
#define			LED_GAT						    38


#define			LED_TAB							39
#define			LED_Q							40
#define			LED_W							41
#define			LED_E							42
#define			LED_R							43
#define			LED_T							44
#define			LED_Y							45
#define			LED_U							46
#define			LED_I							47
#define			LED_O							48
#define			LED_P							49
#define			LED_OQO							50		//[{
#define			LED_EQO							51		//]}
#define			LED_K29							52		//\|
#define			LED_DELETE					    53
#define			LED_END					        54
#define			LED_PAGEDOWN				    55
#define     	LED_PAD7          				56
#define     	LED_PAD8        				57
#define     	LED_PAD9         				58
#define     	LED_PADNPL       				59	//; keypad +

#define         LED_PAD6          				60
#define         LED_PAD5         				61
#define         LED_PAD4         				62
#define			LED_ENTER						63
#define			LED_CC							64		//'"
#define			LED_COL							65		//:;
#define			LED_L							66
#define			LED_K							67
#define			LED_J							68
#define			LED_H							69
#define			LED_G							70
#define			LED_F							71
#define			LED_D							72
#define			LED_S							73
#define			LED_A							74
#define			LED_CAPSLOCK					75

#define			LED_LEFTSHIFT					76
#define			LED_Z							77
#define			LED_X							78
#define			LED_C							79
#define			LED_V							80
#define			LED_B							81
#define			LED_N							82
#define			LED_M							83	
#define			LED_CMA							84		//.>	
#define			LED_DOT							85		//,<		
#define			LED_SL							86		///?
#define			LED_RIGHTSHIFT					87
#define			LED_UP							88
#define     	LED_PAD1       	 			    89
#define     	LED_PAD2       	  				90
#define     	LED_PAD3          				91
#define     	LED_PADENTER      				92

#define     	LED_PADDEL        		93		
#define     	LED_PAD0          		94		
#define			LED_RIGHT				95		
#define			LED_DOWN				96			
#define			LED_LEFT				97			
#define    		LED_RIGHTCTRL 			98			
#define    		LED_APP 			    99			
#define			LED_FN					100		
#define			LED_RIGHTALT		  	101	
#define			LED_SPACEBAR			102
#define			LED_LEFTALT				103		
#define			LED_LEFTGUI				104
#define			LED_LEFTCTRL			105	
//#define			LED_K45						49

#define			LED_NUMLOCK			LED_PADNUMLOCK

#define         LED_LOGO1               106
#define         LED_LOGO2               107
#define         LED_LOGO3               108
#define         LED_LOGO4               109
#define         LED_LOGO5               110
#define         LED_LOGO6               111

				/****************************************************/
#define		POS_REC 		0,0

#define POS_ESC      1,0
#define POS_F1       3,0
#define POS_F2       4,0
#define POS_F3       5,0
#define POS_F4       6,0
#define POS_F5  	 	 7,0
#define POS_F6       8,0
#define POS_F7       9,0
#define POS_F8       10,0
#define POS_F9       11,0
#define POS_F10      12,0
#define POS_F11      13,0
#define POS_F12      14,0
#define POS_PRINT    15,0
#define POS_SCROLL   16,0
#define POS_PAUSE    17,0
#define POS_CALCU   18,0
#define POS_MUTE    19,0


#define POS_GAT           1,1
#define POS_1             2,1
#define POS_2             3,1
#define POS_3             4,1
#define POS_4             5,1
#define POS_5             6,1
#define POS_6             7,1
#define POS_7             8,1
#define POS_8             9,1
#define POS_9             10,1
#define POS_0             11,1
#define POS_MIS           12,1
#define POS_EQU           13,1
#define POS_BACKSPACE     14,1
#define POS_INSERT        15,1
#define POS_HOME     	  	16,1
#define POS_PAGEUP        17,1
#define	POS_NUMLOCK				18,1
#define POS_PADNSL        19,1
#define POS_PADMU         20,1   
#define POS_PADMI         21,1

#define POS_TAB           1,2
#define POS_Q             2,2
#define POS_W             3,2
#define POS_E             4,2
#define POS_R             5,2
#define POS_T             6,2
#define POS_Y             7,2
#define POS_U             8,2
#define POS_I             9,2
#define POS_O             10,2
#define POS_P             11,2
#define POS_OQO           12,2
#define POS_EQO           13,2
#define POS_BSL           14,2
#define POS_DELETE        15,2
#define POS_END           16,2
#define POS_PAGEDOWN      17,2
#define	POS_PAD7          18,2
#define POS_PAD8          19,2
#define POS_PAD9          20,2
#define POS_PADPL         21,2



#define POS_CAPSLOCK       1,3
#define POS_A              2,3
#define POS_S              3,3
#define POS_D              4,3
#define POS_F              5,3
#define POS_G              6,3
#define POS_H              7,3
#define POS_J              8,3
#define POS_K              9,3
#define POS_L              10,3
#define POS_COL            11,3
#define POS_CC             12,3
#define POS_ENTER          14,3
#define POS_PAD4           18,3
#define POS_PAD5           19,3
#define POS_PAD6           20,3



#define POS_LEFTSHIFT      1,4
#define POS_Z              2,4
#define POS_X              3,4
#define POS_C              4,4
#define POS_V              5,4
#define POS_B              6,4
#define POS_N              7,4
#define POS_M              8,4
#define POS_CMA            9,4
#define POS_DOT            10,4
#define POS_SL             11,4
#define POS_RIGHTSHIFT     14,4
#define POS_UP             16,4
#define POS_PAD1           18,4
#define POS_PAD2           19,4
#define POS_PAD3           20,4
#define POS_PADENTER       21,4                           

#define POS_LEFTCTRL       1,5
#define POS_LEFTGUI        2,5
#define POS_LEFTALT        3,5
#define POS_SPACEBAR       6,5
#define POS_RIGHTALT       10,5
#define POS_FN             11,5
#define POS_APP    				 13,5
#define POS_RIGHTCTRL      14,5
#define POS_LEFT           15,5
#define POS_DOWN           16,5
#define POS_RIGHT          17,5
#define POS_PAD0           19,5
#define POS_PADDEL         20,5




//col_0,

	
	
extern const uint8_t LED_TestBaseColour_TAB[][3];
extern const uint8_t LED_BaseColour_TAB[][3];
extern const uint8_t OLED_BaseColour_TAB[][3];
extern const uint8_t LED_SwitchMode_TAB[][2];
extern const uint8_t LED_PWRON_TAB[][2];
extern const uint8_t LED_PWRON_TAB_LEN;
extern const uint8_t LED_SNAKE_TAB[];
extern const uint8_t LED_SNAKE_TAB_LEN;
extern const uint8_t LED_CIRCLE_TAB_LEN;
extern const uint8_t LED_CIRCLE_TAB[][12];
extern const uint8_t LED_CIRCLE_ONELine_NUM;
extern const uint8_t LED_MUL_CONST_TAB[][3];
extern const uint8_t LED_MUL_BREATH_TAB[][3];
extern const uint8_t LED_ROLL_DUTY_TAB[];
extern const uint8_t LED_ROLL_DUTY_TAB_LEN;
extern const uint8_t LED_ROLL_INIT_TAB_LEN;
extern const uint8_t LED_ROLL_INIT_TAB[];
extern const uint8_t LED_M_ROLL_INIT_TAB[];
extern const uint8_t LED_M_ROLL_INIT_TAB_LEN;
extern const uint8_t LED_ROTATE_INIT_TAB_LEN;
extern const uint8_t LED_ROTATE_INIT_TAB[];
extern const uint8_t LED_M_ROTATE_INIT_TAB[];
extern const uint8_t LED_M_ROTATE_INIT_TAB_LEN;
extern const uint8_t LED_VERTICAL_INIT_TAB_LEN;
extern const uint8_t LED_VERTICAL_INIT_TAB[];
extern const uint8_t LED_M_VERTICAL_INIT_TAB[];
extern const uint8_t LED_M_VERTICAL_INIT_TAB_LEN;
extern const uint8_t LED_SPRING_INIT_TAB[];
extern const uint8_t LED_SPRING_INIT_TAB_LEN;
extern const uint8_t LED_M_SPRING_INIT_TAB[];
extern const uint8_t LED_M_SPRING_INIT_TAB_LEN;
extern const uint8_t LED_STAR_LIGHT_INIT_TAB[];
extern const uint8_t LED_ALL_COLOUR_TAB[][3];
extern const uint8_t LED_ALL_COLOUR_TAB_LEN;
extern const uint8_t LED_COLOUR_RANDOM_TAB[];
extern const uint8_t LED_S_INIT_TAB_LEN;
extern const uint8_t LED_S_INIT_TAB[];
extern const uint8_t LED_SRAIN_INIT_TAB[];
extern const uint8_t LED_SRAIN_INIT_TAB_LEN;
extern const uint8_t LED_WIND_INIT_TAB_LEN;
extern const uint8_t LED_WIND_INIT_TAB[];
extern const uint8_t LED_FLOWER_INIT_TAB[];
extern const uint8_t API_MODE_SWITCH_TAB[20];
extern const uint8_t gamma32[32];
extern const uint8_t LED_BREATH_TAB[];
extern const uint8_t LED_BREATH_TAB_LEN;
extern const uint8_t LED_SPECTRUM_TAB[];
extern const uint8_t LED_SPECTRUM_TAB_LEN;
extern const uint8_t LED_SPECTRUM64_TAB[];
extern const uint8_t LED_SPECTRUM64_TAB_LEN;
extern const uint8_t LED_gamma64_TAB_LEN;
extern const uint8_t LED_HalfGamma64_TAB_LEN;
extern const uint8_t LED_SPECTRUM_TAB_LEN;
extern const uint8_t LED_POS_INDEX_TAB[][2];
extern const uint8_t LED_POSITION_TAB[][8];
extern const uint8_t LED_STAR_INIT_TAB[][2];
extern const uint8_t LED_MODE6_TAB[][3];
extern const uint8_t LED_MODE6_TAB_LEN;
extern const uint8_t keyboard_api_led_tab[];
extern const uint8_t LED_LIGHT_TAB[];
extern const uint8_t LED_SPEED_TAB[];
extern const uint8_t LED_API_LIGHT_TAB[];
extern const uint8_t LED_API_SPEED_TAB[];
extern const uint8_t BLED_BREATH_TAB[];
extern const uint8_t BLED_BREATH_TAB_LEN;
extern const uint8_t BLED_M_ROLL_INIT_TAB[];
extern const uint8_t BLED_M_ROLL_INIT_TAB_LEN;
extern const uint8_t BLED_LIGHT_TAB[];
extern const uint8_t LED_PINWHELL_TAB[];
extern const uint8_t LED_PINWHELL_TAB_LEN ;
extern const uint8_t SPECTRUM_COLOUR_TAB[][3] ;
extern const uint8_t SPECTRUM_COLOUR_TAB_LEN ;
extern const uint8_t LED_CIRCLEDOUBLE_TAB[][32];
extern const uint8_t LED_CIRCLEDOUBLE_TAB_LEN ;
extern const uint8_t LED_CIRCLEDOUBLE_ONELine_NUM;
extern const uint8_t LED_APISwitch_Tab[];
extern const uint8_t LED_APISwitch_Tab_LEN;
extern const uint8_t LED_GIF_TAB[];
extern const uint8_t LED_GIF_TAB_LEN;
extern const uint8_t LED_GIFLOVE_TAB[];
extern const uint8_t LED_GIFLOVE_TAB_LEN;
/*_____ M A C R O S ________________________________________________________*/


/*_____ D E C L A R A T I O N S ____________________________________________*/


#endif	/*__SN32F240_LED_CODE_H*/