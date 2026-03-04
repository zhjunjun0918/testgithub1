#ifndef __LED_DISPLAY_H
#define __LED_DISPLAY_H
#include "IC5283.h"
#define PWM_MAX 255
#define LED_API_EN 1
#define  LED_COL_NUM 22
/*_____ D E F I N I T I O N S ______________________________________________*/

#define			LED_PWR_TIME				300				//150ms/500us 最慢
#define			LED_CONST_TIME			300
#define			LED_DARKEN_TIME			160
#define 		LED_RIVER_TIME			700
#define			LED_SNAKE_TIME			200				//30ms/500us
#define			LED_BREATH_TIME			240				//25ms/500us
#define			LED_ROLL_TIME				60				//10ms/500us
#define			LED_M_ROLL_TIME			60				//
#define			LED_BRIGHT_TIME			160
#define			LED_S_TIME					400
#define			LED_SPREAD_TIME			240
#define			LED_RAIN_TIME				700
#define			LED_VERTICAL_TIME		100
#define			LED_ROTATE_TIME			80
#define			LED_M_VERTICAL_TIME	100
#define			LED_M_ROTATE_TIME		80
#define			LED_SPRING_TIME			100
#define			LED_M_SPRING_TIME		80
#define			LED_LASER_TIME			150
#define			LED_RIPPLING_TIME		400
#define			LED_SPECTRUM_TIME		200
#define			LED_M_SPECTRUM_TIME	90
#define			LED_SHUTTLE_TIME		350
#define			LED_FLOWER_TIME			100
#define			LED_WIND_TIME				600
#define			LED_STAR_TIME				300
#define			LED_S_ROLL_TIME			80
#define			LED_M_S_ROLL_TIME		80
#define			LED_OFF_TIME				400
#define			LED_RESET_TIME			600
#define			LED_GM_TIME					100

#define			LED_SPRINGIN_TIME		100
#define			LED_SPRINGDOUBLE_TIME	100	
#define			LED_M_SPRING_TIME		80
#define			LED_M_SPRINGIN_TIME		80
#define			LED_M_SPRINGDOUBLE_TIME	80
#define 		LED_PINWHELL_TIME		60

#define			LED_USER_CONST				0
#define			CONST_COLOUR_SET			8,8

#define			LED_USER_DARKEN				1
#define			DARKEN_COLOUR_SET			8,8

#define			LED_USER_BRIGHT				2
#define			BRIGHT_COLOUR_SET			8,8

#define			LED_USER_STAR					3
#define			STAR_COLOUR_SET				8,8

#define			LED_USER_RAIN					4
#define			RAIN_COLOUR_SET				8,8

#define			LED_USER_FLOWER				5
#define			FLOWER_COLOUR_SET			0,0

#define			LED_USER_BREATH				6
#define			BREATH_COLOUR_SET			8,8

#define			LED_USER_SPECTRUM			7
#define			SPECTRUM_COLOUR_SET		0,0

#define			LED_USER_SPRING				8
#define			SPRING_COLOUR_SET			8,8

#define			LED_USER_VERTICAL			9			
#define			VERTICAL_COLOUR_SET		8,8

#define			LED_USER_OFF					10
#define			OFF_COLOUR_SET				0,0

#define			LED_USER_ROLL					11
#define			ROLL_COLOUR_SET				8,8

#define			LED_USER_ROTATE				12
#define			ROTATE_COLOUR_SET			8,8

#define			LED_USER_LASER				13
#define			LASER_COLOUR_SET			8,8

#define			LED_USER_RIPPLING			14
#define			RIPPLING_COLOUR_SET		8,8

#define			LED_USER_SPREAD				15
#define			SPREAD_COLOUR_SET			8,8

#define			LED_USER_SNAKE				16
#define			SNAKE_COLOUR_SET			8,8

#define			LED_USER_S						17
#define			S_COLOUR_SET					8,8

#define			LED_USER_WIND					18
#define			WIND_COLOUR_SET				8,8

#define			LED_USER_SHUTTLE			19
#define			SHUTTLE_COLOUR_SET		8,8

#define  		LED_USER_PINWHELL				20
#define 		PINWHELL_COLOUR_SET				8,8

#define 		LED_USER_SPRINGIN				21
#define 		SPRINGIN_COLOUR_SET				8,8

#define			LED_USER_SPRINGDOUBLE			22
#define 		SPRINGINDOUBLE_COLOUR_SET		8,8

#define			LED_USER_GM						23
#define			GM_COLOUR_SET					8,8
#define			LED_USER_NUM					22

#define 		LED_USER_GIF				25
#define			DARKEN_CNT						4				//1ms/500us
#define			LED_INDI_SPEC_TIME		40			//20ms/500us
#define			SPEED_LED_ALARM_GLINT	200			//

#define			LED_PWR_MODE				0
#define			LED_CONST_MODE			1
#define			LED_BREATH_MODE			2
#define			LED_SPECTRUM_MODE		3
#define			LED_M_VERTICAL_MODE	4
#define			LED_FLOWER_MODE			5
#define			LED_STAR_MODE				6
#define			LED_DARKEN_MODE			7
#define			LED_LASER_MODE			8
#define			LED_BRIGHT_MODE			9
#define			LED_ROLL_MODE				10
#define			LED_M_ROLL_MODE			11
#define			LED_ROTATE_MODE			12
#define			LED_M_ROTATE_MODE		13
#define			LED_S_MODE					14
#define			LED_SPREAD_MODE			15
#define			LED_RAIN_MODE				16
#define			LED_SNAKE_MODE			17
#define			LED_GM_MODE					18
#define			LED_RIPPLING_MODE		19
#define			LED_VERTICAL_MODE		20
#define			LED_SPRING_MODE			21
#define			LED_M_SPRING_MODE		22
#define			LED_SHUTTLE_MODE		23 
#define			LED_WIND_MODE				24
#define			LED_S_ROLL_MODE			25
#define			LED_M_S_ROLL_MODE		26
#define 		LED_PINWHELL_MODE		28
#define 		LED_SPRINGIN_MODE		29
#define 		LED_M_SPRINGIN_MODE		30
#define			LED_SPRINGDOUBLE_MODE	31
#define			LED_M_SPRINGDOUBLE_MODE	32
#define			LED_6PALACE_MODE		33
#define			LED_OFF_MODE			34
#define			LED_RESET_MODE			35
#define       	LED_GIF_MODE			37
#define			LED_MODE_MAX_MUN		33

#define			LED_MulColour_MODE		8

#define			LIGHT_MODE_MAX			5
#define			SPEED_MODE_MAX			5

#define			LA_SPREAD_EN				1

#define			LED_RGB_MODE				1
#define			LED_KEY_MODE				2
#define			LED_ALARM_MODE			3

#define			LED_RGB_TIME				1000
#define			LED_KEY_TIME				1000
#define			LED_ALARM_TIME			1000
#define			LED_L_ALARM_TIME		400

#define			API_COLOUR_SET			0xFF
#define			API_S_COLOUR				0x00
#define			API_M_COLOUR				0x01
#define			SPEED_LED_GLINT				150			//

extern uint8_t f_darkenIrq;								//渐灭刷新标识
extern uint8_t f_LED_speed_update;
extern uint8_t rLED_LightParam;
extern uint8_t rLED_colour_mode_max;	
extern uint8_t led_mode;
extern uint8_t rLED_GM_Index;
extern uint8_t rLED_GM_colour[LED_NUM];			//LED_NUM必须小于0x7F
extern uint8_t f_RecordLED;
/*_____ M A C R O S ________________________________________________________*/


/*_____ D E C L A R A T I O N S ____________________________________________*/

typedef struct
{
	uint16_t cnt;							//时间计数
	uint16_t reload_cnt;			//时间计时到标识
	uint8_t num;							//闪烁次数
}LEDGlint;

extern uint8_t RGB_data_light[LED_NUM*3];
#define			KB_IDLE_TIME		30000
#define			KB_LED_IDLE			15000

#define		SPEED_LED_LVD_GLINT		180					//Base 2ms
#define		SPEED_LED_PAIR_GLINT	60					//Base 2ms
#define		SPEED_LED_RELINK_GLINT  200				//500ms@2ms
#define		SPEED_LED_CH_GLINT		300					//Base 2ms
#define			LED_MASK_NUM				0x01
#define			LED_MASK_CAP				0x02
#define			LED_MASK_SCR				0x04
#define			LED_MASK_WIN				0x08
#define			LED_MASK_BT					0x10
#define			LED_MASK_ALL				0x20
#define			LED_MASK_LVD				0x40
#define			LED_MASK_MAC				0x80
#define			LED_MASK_FN					0x100
#define			LED_MASK_ALARM			0x200
#define			LED_MASK_RECOED			0x400
#define			LED_MASK_EX					0x800
void fnKB_LEDDisPlayInit(uint8_t Key_Index,uint8_t KB_Make);
void LED_FNKeycode_Set(void);
void LED_TestDisplay(void);
void LED_Speed_Update(void);
void LED_Light_Update(void);
void LED_Init(void);
void LED_Display(void);
void LED_off_design(void);
void LED_Update_Chat(void);
void LED_Logo_Update_Chat(void);
void LED_Darken_chat(void);
void LED_Indi_Spec_Chat(void);
void LED_All_TurnOff(void);
void LED_PWR_init(void);
void LED_const_init(void);
void LED_snake_init(void);
void LED_breath_init(void);
void LED_roll_init(void);
void LED_M_roll_init(void);
void LED_s_roll_init(void);
void LED_M_s_roll_init(void);
void LED_vertical_init(void);
void LED_M_vertical_init(void);
void LED_M_rotate_init(void);
void LED_spring_init(void);
void LED_M_spring_init(void);
void LED_rippling_init(void);
void LED_spectrum_init(void);
void LED_M_spectrum_init(void);
void LED_user_mode_switch(void);
void LED_colour_init_switch(void);
void get_random_colour(uint8_t index);
void LED_bright_init(void);
void LED_S_init(void);
void LED_spread_init(void);
void LED_darken_init(void);
void LED_laser_init(void);
void LED_rain_init(void);
void LED_star_init(void);
void LED_flower_init(void);
void LED_rotate_init(void);
void LED_spring_init(void);
void LED_M_spring_init(void);
void LED_shuttle_init(void);
void LED_wind_init(void);
void LED_6palace_init(void);
void LED_off_init(void);
void LED_GM_init(void);
void LED_reset_init(void);
void LED_Alarm_Set(uint8_t num);
void LED_Single_Alarm_Set(uint8_t num);
void KB_NormalParam_Flash(void);
void MLED_PWMBuf_Update(void);
void LED_PWR_design(void);
extern void KB_SaveParam_Flash(uint32_t ISP_TARGET_ADDR,uint8_t *pData,uint16_t offset,uint16_t dl);
void KB_Flash_Write(const void *src_data_ptr, uint32_t size_bytes,uint32_t addr,uint32_t index);
void LED_TestInit(void);
void LED_test_design(void);
void LED_RGB_init(void);
void LED_KEY_init(void);
void LED_BLED_SWITCH(void);
void BLED_Light_Update(void);
void LED_Alarm_init(uint32_t Time);
extern void KB_GetColStatus_DisIR(void);
void LED_x_SetColor(uint8_t LED,uint8_t R,uint8_t G,uint8_t B);
uint8_t LED_All_darken(void);
void IC5283_special_effect_1_refresh();
void LED_Update_Chat();
void LED_Alarm_Set(uint8_t cnt);
void LED_Glint_Chat(void);
void LED_PinWhell_init(void);
void LED_PINWhell_design(void);
void LED_springIn_init(void);
void LED_springDouble_init(void);
void LED_springDouble_design(void);
void LED_springIn_design(void);
void LED_M_springIn_init(void);
void LED_M_springDouble_init(void);
void LED_M_springDouble_design(void);
void LED_M_springIn_design(void);
void LED_Gif_init(void);
void LED_Gif_design(void);
void LED_GetGifData(void);
uint8_t LED_GetUser(uint8_t index);
uint8_t LED_GetUserIndex(uint8_t led_user);
uint8_t LED_SetRFUpdate(uint8_t led_index,uint8_t r , uint8_t g,uint8_t b,uint8_t cur_index);

uint16_t KB_rgbTo565(uint8_t r , uint8_t g,uint8_t b);
#endif
