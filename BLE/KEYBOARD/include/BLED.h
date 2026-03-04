#ifndef _BLED_H_
#define	_BLED_H_

#include	<stdint.h>

#define		BLED_PWM_MAX				255
#define        BLED_NUM                  1
#define      __BLED_EN       1
extern uint8_t f_BLED_update;

// #define			BLED_ROLL_MODE				4
// #define			BLED_SPECTRUM_MODE		2
// #define			BLED_BREATH_MODE			1
// #define			BLED_CONST_MODE				0
// #define			BLED_OFF_MODE					3
// #define			BLED_MODE_NUM				BLED_OFF_MODE

#define			BLED_OFF_MODE				3
#define			BLED_OFF_COLOUR_SET					0,0

#define			BLED_SPECTRUM_MODE			    0
#define			BLED_SPECTRUM_COLOUR_SET		0,0

#define			BLED_BREATH_MODE			    2
#define			BLED_BREATH_COLOUR_SET			7,7

#define			BLED_CONST_MODE				        1
#define			BLED_CONST_COLOUR_SET				0,7

#define			BLED_ROLL_MODE				4
#define			BLED_ROLL_COLOUR_SET				7,7

#define			BLED_MODE_NUM				BLED_OFF_MODE

#define			BLED_ROLL_TIME			20
#define			BLED_CONST_TIME				150
#define			BLED_BREATH_TIME			40
#define			BLED_SPECTRUM_TIME		    80
#define			BLED_OFF_TIME					200
#define			BLED_BATCONST_TIME				100

extern const uint8_t BLED_M_ROLL_INIT_TAB[];
extern const uint8_t BLED_M_ROLL_INIT_TAB_LEN;
extern const uint8_t BLED_SNAKE_TAB[4];
extern uint16_t rBLED_Cnt[2];
extern const uint8_t BLED_SwitchMode_TAB[][2];
extern uint8_t rBLED_colour_mode_max;

void BLED_Init(void);
void LED_BLED_SWITCH(void);
void BLED_colour_mode_switch(void);
void BLED_Speed_Update(void);
void BLED_Light_Update(void);
void BLED_Update_Chat(void);
void BLED_Display(void);
void BLED_roll_init(void);
void BLED_roll_design(void);
void BLED_spectrum_init(void);
void BLED_spectrum_design(void);
void BLED_breath_init(void);
void BLED_breath_design(void);
void BLED_const_init(void);
void BLED_const_design(void);
void BLED_off_init(void);
void BLED_off_design(void);

#endif
