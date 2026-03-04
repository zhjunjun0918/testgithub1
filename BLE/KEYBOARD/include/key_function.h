/**
* @file KB_FnFunction.H
* @brief 存放FN组合键的实现函数和组合键的编码
* @author LYX
* @date 20250630
* @version  V1.0.0
* @par History:
*/
#ifndef __KB_FNFUNCTION_H_
#define __KB_FNFUNCTION_H_

#include "key_code.h"
#define DEF_CB_MAKECNT	  10
#define DEF_CB_RELEASECNT 500 
#define CODE_CHANGE(code)  (((code&0xff)<<16)|(code&0xff00)|(code>>16))
#define API_KEY_CODE(code) ((code<<16)|0x02)				//普通按键
#define API_CON_CODE(code) ((code<<8)|0x03)					//多媒体
#define API_FUN_CODE(code) ((CODE_CHANGE(code)<<8)|0x0d)
enum KB_FNCODE
{
    KB_RESET = 1,               
    KB_BT_DEV1,          
    KB_BT_DEV2,        
    KB_BT_DEV3,            
    KB_RF_DEV,            
    KB_ALT_MAKE,            
    KB_BAT_CHECK,           
    KB_WIN_SWITCH,          
    KB_MAC_SWITCH,          
    KB_ANDROID_SWITCH,      
    KB_LED_SWITCH,          
    KB_LED_COLOUR,         
    KB_LED_BRIGHT,          
    KB_LED_DARK,            
    KB_LED_QUICK,           
    KB_LED_SLOW,            
    KB_LED_OFF,             
    KB_ALT_TAB,             
    KB_WIN_E,               
    KB_WIN_TAB,             
    KB_WIN_H,               
    KB_WIN_LOCK,           
    KEY_ALEDSWITCH = 165,			//侧灯切换
    KEY_ALEDCOLOUR = 164,         //侧灯颜色
    KEY_ALEDBRIGHT = 162,         //侧灯亮度
    KEY_ALEDSPEED = 163,	        //侧灯速度
    KEY_OLEDSWITCH = 126,         //正面灯条切换
    KEY_OLEDSPEED = 208,          //正面灯条速度
    KEY_OLEDCOLOUR = 188,         //正面灯条颜色
    KEY_CTRLUP,             //CTRL+UP
    KEY_USBMODE,             //USB模式切换
    KEY_LEDDIR,              //LED方向切换
    KEY_ALTESC,              //ALT+ESC
    KEY_SHIFTGAT,            //SHITFT+GAT ~
    KEY_LCDLEFT,             //LCD彩屏左切
    KEY_LCDRIGHT,            //LCD彩屏右切
    KEY_LCDENTER,            //LCD彩屏确认
    KEY_LEDTEST,             //灯光测试模式
    KEY_LCDOFF,              //屏幕关闭
    KEY_SCREENSWITCH,        //点阵灯效切换
    KEY_SCREENBRIGHT,        //点阵亮度加
    KEY_SCREENDARK,          //点阵亮度减
    KEY_SCREENSLOW,         //点阵速度减
    KEY_SCREENQUICK,        //点阵速度加
    KEY_POWERONMODE,        //唤醒模式切换
    KEY_WHEELMODE,          //旋钮模式切换
    KEY_WINX,               //WIN+X
    KEY_CTRLCAP,            //CTRL与CAP对换
    KEY_APIOFF,             //屏蔽驱动功能
    KEY_CTRLDOWN,           //CTRL+DOWN
    KEY_LEDSWITCHNEXT,      //灯光效果正面切换
    KEY_LEDSWITCHLAST,      //灯光效果反向切换
    KB_WIN_D,               //WIN+D
    KEY_MUSIC_COLOUR,       //拾音灯颜色切换
    KEY_MUSIC_MODE,         //拾音灯模式切换
    KEY_MUSIC_OFF,          //拾音灯开关
    KEY_HOMEKEY,            //HOME
    KB_IOS_SWITCH,          //IOS切换
    KB_SCREEN_TEST,         //点阵屏测试模式
    KB_SCREEN_COLOUR,       //点阵屏测试颜色
    KB_OLEDBRIGHT = 207,         //正面灯条亮度切换
    KB_SCREEN_OFF,          //点阵屏开关
    KB_LED_GIF,             //GIF模式
    KB_OLEDQUICKLY,         //正面灯条速度加
    KB_OLEDSLOW,            //正面灯条速度减
    KB_OLEDLIGHTUP ,        //正面灯条亮度加
    KB_OLEDLIGHTDOWN,       //正面灯条亮度减
    KB_MARCOPLAY,              //按键宏
    KB_BT_DEV4,             //蓝牙通道4
    KB_BT_DEV5,             //蓝牙通道5
    KB_LEDREC1,             //自定义灯光1
    KB_LEDREC2,             //自定义灯光2
    KB_POWERSLEEP,          //低功耗模式
    KB_ALEDLASERCOLOR,      //侧灯扩散颜色
    KB_OLEDOFF = 83,
    KB_BLEDOFF = 89,
    KB_LEDREC3 = 98,                          //自定义灯光3
    KB_LEDREC = 99,                          //自定义灯光录制
    KB_LEDBOXSWITCH = 128,   //灯箱效果切换    
    KB_ALEDdir = 149, //侧灯方向
    // KB_LEDBOXOFF = 191,//灯箱打开关闭



};
extern uint32_t rHoldKey_Status;
extern uint8_t f_Param_Save;
extern uint8_t f_Bat_Check;
extern uint8_t win_lock;
extern uint8_t rLED_userTemp   ;
extern uint8_t rLED_colourTemp ;
extern uint8_t f_SaveParam;
extern uint8_t SYS_flag;
extern uint8_t KB_marcoApiIndex;
extern uint8_t SYS_WIN_FLAG,SYS_MAC_FLAG,SYS_ARDN_FLAG;
extern uint16_t sys_ARDN_cnt, sys_MAC_cnt,  sys_WIN_cnt;
// extern uint8_t   led_onoff;
void KB_SpecialKey(void);
void KB_MakeFunction(void);
void KB_SetApiReset(uint8_t * ApiData);
void KEY_RESET_FUNC(void);
void KEY_BTDEV1_FUNC(void);
void KEY_BTDEV2_FUNC(void);
void KEY_BTDEV3_FUNC(void);
void KEY_RFMODE_FUNC(void);
void KEY_BATCHECK_FUNC(void);
void KEY_WinSwitch_FUNC(void);
void KEY_MacSwitch_FUNC(void);
void KEY_AndroidSwitch_FUNC(void);
void KEY_IosSwitch_FUNC(void);
void KEY_LedSwitch_FUNC(void);
void KEY_LedColou_FUNC(void);
void KEY_LedBright_FUNC(void);
void KEY_LedDir_FUNC(void);
void KEY_LedDark_FUNC(void);
void KEY_LedSlow_FUNC(void);
void KEY_LedQuick_FUNC(void);
void KEY_WinTab_FUNC(void);
void KEY_CTRLUP_FUNC(void);
void KEY_WinH_FUNC(void);
void KEY_WinLock_FUNC(void);
void KEY_AledSwitch_FUNC(void);
void KEY_BledSwitch_FUNC(void);
void KEY_BledColor_FUNC(void);
void KEY_BledBright_FUNC(void);
void KEY_BledSpeed_FUNC(void);
void KEY_AledBright_FUNC(void);
void KEY_AledSpeed_FUNC(void);
void KEY_AledColor_FUNC(void);
void KEY_OledColor_FUNC(void);
void KEY_OledSpeed_FUNC(void);
void KEY_OledSwitch_FUNC(void);
void KEY_ALTTAB_FUNC(void);
void KEY_ALTESC_FUNC(void);
void KEY_WinD_FUNC(void);
void KEY_WinE_FUNC(void);
void KEY_LedOff_FUNC(void); 
void KEY_ScreenTest_FUNC(void);
void KEY_ScreenColour_FUNC(void);
void KEY_ScreenBright_FUNC(void);
void KEY_ScreenDark_FUNC(void);
void KEY_ScreenQuick_FUNC(void);
void KEY_ScreenSlow_FUNC(void);
void KEY_LedGif_FUNC(void);
void KEY_ScreenOff_FUNC(void);
void KEY_AledLaserColor_FUNC(void);
void KEY_Bat_Check(void);
void KB_FnFunction(uint32_t FnCode);
void KB_SOCD_Check(uint8_t* key_temp);
uint8_t GetKeyAPICode(uint8_t CRcode);
void KB_ReleaseWinSet(void);
void KB_CB_SetRelease(void);
void KB_CB_Release(void);
void KB_CB_Make(void);
void KB_MT_Check(uint8_t api_keycode,uint8_t* key_temp);
void KB_MT_SetRelease(uint8_t key_code);
void KB_TGL_Check(uint8_t api_keycode,uint8_t* key_temp);
void KB_MT_DelayCnt(void);
void KB_MT_Release(void);
void KEY_OLedBright_FUNC(void);
void KEY_OLedDark_FUNC(void);
void KEY_OLedQuick_FUNC(void);
void KEY_OLedSlow_FUNC(void);
void KEY_OLeddir_FUNC(void);
void KEY_LOGO_OFF(void);
void KEY_LEDREC(void);
void KEY_RECMODESWITCH_FUNC(uint8_t GM_Index);
void KEY_OLEDOFF_FUNC(void);
void KEY_WHEELMODE_FUNC(void);
#endif