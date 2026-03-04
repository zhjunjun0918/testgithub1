/********************************** (C) COPYRIGHT *******************************
 * File Name          : usb_desc.h
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2024/07/31
 * Description        : All descriptors for the keyboard and mouse composite device.
*********************************************************************************
* Copyright (c) 2024 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/


/*******************************************************************************/
/* Header File */
#include "usb_desc.h"
#include "usb.h"

/*******************************************************************************/
/* Device Descriptor */


#define USB_WBVAL(x) ((x) & 0xFF),(((x) >> 8) & 0xFF)

const uint8_t MyDevDescr[ ] =
{
    0x12,                                                   // bLength
    0x01,                                                   // bDescriptorType
    0x00, 0x02,                                             // bcdUSB
    0x00,                                                   // bDeviceClass
    0x00,                                                   // bDeviceSubClass
    0x00,                                                   // bDeviceProtocol
    DEF_USBD_UEP0_SIZE,                                     // bMaxPacketSize0
    (uint8_t)DEF_USB_VID, (uint8_t)( DEF_USB_VID >> 8 ),    // idVendor
    (uint8_t)DEF_USB_PID, (uint8_t)( DEF_USB_PID >> 8 ),    // idProduct
    (uint8_t)DEF_IC_PRG_VER, (uint8_t)( DEF_IC_PRG_VER >> 8 ),    // bcdDevice
    0x01,                                                   // iManufacturer
    0x02,                                                   // iProduct
    0x03,                                                   // iSerialNumber
    0x01,                                                   // bNumConfigurations
};

/* Configuration Descriptor */
const uint8_t MyCfgDescr[ ] =
{
    /* Configuration Descriptor */
    0x09,                                                   // bLength
    0x02,                                                   // bDescriptorType
    USB_WBVAL(81+42),   /* wTotalLength */
    0x04,                                                   // bNumInterfaces
    0x01,                                                   // bConfigurationValue
    0x00,                                                   // iConfiguration
    0xA0,                                                   // bmAttributes: Bus Powered; Remote Wakeup
    0x32,                                                   // MaxPower: 100mA

    /* Interface Descriptor (Mouse) */
    0x09,                                                   // bLength
    0x04,                                                   // bDescriptorType
    0x00,                                                   // bInterfaceNumber
    0x00,                                                   // bAlternateSetting
    0x01,                                                   // bNumEndpoints
    0x03,                                                   // bInterfaceClass
    0x01,                                                   // bInterfaceSubClass
    0x02,                                                   // bInterfaceProtocol: Mouse
    0x00,                                                   // iInterface

    /* HID Descriptor (Mouse) */
    0x09,                                                   // bLength
    0x21,                                                   // bDescriptorType
    0x10, 0x01,                                             // bcdHID
    0x00,                                                   // bCountryCode
    0x01,                                                   // bNumDescriptors
    0x22,                                                   // bDescriptorType
    USB_WBVAL(DEF_USBD_REPORT_DESC_LEN_MS),/* wDescriptorLength */

    /* Endpoint Descriptor (Mouse) */
    0x07,                                                   // bLength
    0x05,                                                   // bDescriptorType
    0x81,                                                   // bEndpointAddress: IN Endpoint 2
    0x03,                                                   // bmAttributes
    0x08, 0x00,                                             // wMaxPacketSize
    0x01,                                                    // bInterval: 1mS

    //   -----Interface ÃèÊö·û Other --------------
        0x09,   /* bLength */
        0x04,   /* bDescriptorType USB_INTERFACE_DESCRIPTOR_TYPE*/
        0x01,   /* bInterfaceNumber */
        0x00,   /* bAlternateSetting */
        0x01,   /* bNumEndpoints */
        0x03,   /* bInterfaceClass */
        0x01,   /* bInterfaceSubClass */
        0x01,   /* HID Protocol Codes HID_PROTOCOL_NONE*/
        0x00,   /* iInterface */
        //½Ó¿ÚÃèÊö·û

        0x09,   /* bLength */
        0x21,   /* bDescriptorType HID_HID_DESCRIPTOR_TYPE*/
        USB_WBVAL(0x0100),/* bcdHID */
        0x00,   /* bCountryCode */
        0x01,   /* bNumDescriptors */
        0x22,   /* bDescriptorType HID_REPORT_DESCRIPTOR_TYPE*/
        USB_WBVAL(DEF_USBD_REPORT_DESC_LEN_OTR),/* wDescriptorLength */
        //HIDÀàÃèÊö·û

        0x07,   /* bLength */
        0x05,   /* bDescriptorType USB_ENDPOINT_DESCRIPTOR_TYPE*/
        0x82,   /* bEndpointAddress *//* USB_ENDPOINT_IN USB_EP2 */
        0x03,   /* bmAttributes */
        USB_WBVAL(DEF_USBD_HS_PACK_SIZE),/* wMaxPacketSize */
        0x01,   /* bInterval *//* 1ms */

    //   -----Interface ÃèÊö·û Manufacturer --------------
    0x09,        // bLength
    0x04,        // bDescriptorType (Interface)
    0x02,        // bInterfaceNumber 2
    0x00,        // bAlternateSetting
    0x02,        // bNumEndpoints 2
    0x03,        // bInterfaceClass
    0x01,        // bInterfaceSubClass
    0x00,        // bInterfaceProtocol
    0x00,        // iInterface (String Index)

    0x09,        // bLength
    0x21,        // bDescriptorType (HID)
    0x11, 0x01,  // bcdHID 1.11
    0x00,        // bCountryCode
    0x01,        // bNumDescriptors
    0x22,        // bDescriptorType[0] (HID)
    USB_WBVAL(DEF_USBD_REPORT_DESC_LEN_MF),/* wDescriptorLength */

    0x07,        // bLength
    0x05,        // bDescriptorType (Endpoint)
    0x83,        // bEndpointAddress (IN/D2H)
    0x03,        // bmAttributes (Interrupt)
    0x40, 0x00,  // wMaxPacketSize 64
    0x01,        // bInterval 1 (unit depends on device speed)

    0x07,        // bLength
    0x05,        // bDescriptorType (Endpoint)
    0x03,        // bEndpointAddress (OUT/H2D)
    0x03,        // bmAttributes (Interrupt)
    0x40, 0x00,  // wMaxPacketSize 64
    0x01,        // bInterval 1 (unit depends on device speed)

    //   -----Interface ÃèÊö·û IAP --------------
        0x09,   /* bLength */
        0x04,   /* bDescriptorType USB_INTERFACE_DESCRIPTOR_TYPE*/
        0x03,   /* bInterfaceNumber */
        0x00,   /* bAlternateSetting */
        0x02,   /* bNumEndpoints */
        0x03,   /* bInterfaceClass */
        0x00,   /* bInterfaceSubClass */
        0x00,   /* HID Protocol Codes HID_PROTOCOL_NONE*/
        0x00,   /* iInterface */
        //½Ó¿ÚÃèÊö·û

        0x09,   /* bLength */
        0x21,   /* bDescriptorType HID_HID_DESCRIPTOR_TYPE*/
        USB_WBVAL(0x0111),/* bcdHID */
        0x00,   /* bCountryCode */
        0x01,   /* bNumDescriptors */
        0x22,   /* bDescriptorType HID_REPORT_DESCRIPTOR_TYPE*/
        USB_WBVAL(DEF_USBD_REPORT_DESC_LEN_IAP),/* wDescriptorLength */
        //HIDÀàÃèÊö·û

        0x07,   /* bLength */
        0x05,   /* bDescriptorType USB_ENDPOINT_DESCRIPTOR_TYPE*/
        0x84,   /* bEndpointAddress *//* USB_ENDPOINT_IN USB_EP4 */
        0x03,   /* bmAttributes */
        0x40, 0x00,                                             // wMaxPacketSize
        0x08,   /* bInterval *//* 1ms */

        0x07,   /* bLength */
        0x05,   /* bDescriptorType USB_ENDPOINT_DESCRIPTOR_TYPE*/
        0x04,   /* bEndpointAddress *//* USB_ENDPOINT_OUT USB_EP4 */
        0x03,   /* bmAttributes */
        0x40, 0x00,                                             // wMaxPacketSize
        0x08,   /* bInterval *//* 1ms */
        //¶Ëµã4ÃèÊö·û

};

/* Mouse Report Descriptor */
const uint8_t MouseRepDesc[ ] =
{
    0x05, 0x01,        // Usage Page (Generic Desktop Ctrls)
    0x09, 0x02,        // Usage (Mouse)
    0xA1, 0x01,        // Collection (Application)
    0x09, 0x01,        //   Usage (Pointer)
    0xA1, 0x00,        //   Collection (Physical)
    0x05, 0x09,        //     Usage Page (Button)
    0x19, 0x01,        //     Usage Minimum (0x01)
    0x29, 0x03,        //     Usage Maximum (0x03)
    0x15, 0x00,        //     Logical Minimum (0)
    0x25, 0x01,        //     Logical Maximum (1)
    0x75, 0x01,        //     Report Size (1)
    0x95, 0x03,        //     Report Count (3)
    0x81, 0x02,        //     Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x75, 0x05,        //     Report Size (5)
    0x95, 0x01,        //     Report Count (1)
    0x81, 0x01,        //     Input (Const,Array,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x05, 0x01,        //     Usage Page (Generic Desktop Ctrls)
    0x09, 0x30,        //     Usage (X)
    0x09, 0x31,        //     Usage (Y)
    0x09, 0x38,        //     Usage (Wheel)
    0x15, 0x81,        //     Logical Minimum (-127)
    0x25, 0x7F,        //     Logical Maximum (127)
    0x75, 0x08,        //     Report Size (8)
    0x95, 0x03,        //     Report Count (3)
    0x81, 0x06,        //     Input (Data,Var,Rel,No Wrap,Linear,Preferred State,No Null Position)
    0xC0,              //   End Collection
    0xC0,              // End Collection

    // 52 bytes

    // best guess: USB HID Report Descriptor

};
//   -----±¨¸æÃèÊö·ûOther--------------
const uint8_t HID_ReportDescriptorOther[]=
{
    //¼üÅÌ±¨±í£º
    0x05, 0x01,        // Usage Page (Generic Desktop Ctrls)
    0x09, 0x06,        // Usage (Keyboard)
    0xA1, 0x01,        // Collection (Application)
    0x85, REPORT_ID_KEYBOARD,     //   ReportID(1)
    0x05, 0x07,        //   Usage Page (Kbrd/Keypad)
    0x19, 0xE0,        //   Usage Minimum (0xE0)
    0x29, 0xE7,        //   Usage Maximum (0xE7)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x08,        //   Report Count (8)
    0x81, 0x02,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x95, 0x01,        //   Report Count (1)
    0x75, 0x08,        //   Report Size (8)
    0x81, 0x01,        //   Input (Const,Array,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x95, 0x03,        //   Report Count (3)
    0x75, 0x01,        //   Report Size (1)
    0x05, 0x08,        //   Usage Page (LEDs)
    0x19, 0x01,        //   Usage Minimum (Num Lock)
    0x29, 0x03,        //   Usage Maximum (Scroll Lock)
    0x91, 0x02,        //   Output (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0x95, 0x05,        //   Report Count (5)
    0x75, 0x01,        //   Report Size (1)
    0x91, 0x01,        //   Output (Const,Array,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0x95, 0x05,        //   Report Count (5)
    0x75, 0x08,        //   Report Size (8)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x05, 0x07,        //   Usage Page (Kbrd/Keypad)
    0x19, 0x00,        //   Usage Minimum (0x00)
    0x29, 0xFF,        //   Usage Maximum (0xFF)
    0x81, 0x00,        //   Input (Data,Array,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x05, 0xFF,        //   Usage Page (Reserved 0xFF)
    0x09, 0x03,        //   Usage (0x03)
    0x75, 0x08,        //   Report Size (8)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x02,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0xC0,              // End Collection
//
//      0x05, 0x01,     // Usage Pg (Generic Desktop)
//      0x09, 0x06,     // Usage (Keyboard)
//      0xA1, 0x01,     // Collection: (Application)
//      0x85, REPORT_ID_KEYBOARD,     //   ReportID(1)
//                      //
//      0x05, 0x07,     // Usage Pg (Key Codes)
//      0x19, 0xE0,     // Usage Min (224)
//      0x29, 0xE7,     // Usage Max (231)
//      0x15, 0x00,     // Log Min (0)
//      0x25, 0x01,     // Log Max (1)
//                      //
//                      // Modifier byte
//      0x75, 0x01,     // Report Size (1)
//      0x95, 0x08,     // Report Count (8)
//      0x81, 0x02,     // Input: (Data, Variable, Absolute)
//                      //
//                      // Reserved byte
//      0x95, 0x01,     // Report Count (1)
//      0x75, 0x08,     // Report Size (8)
//      0x81, 0x01,     // Input: (Constant)
//                      //
//                      // LED report
//      0x95, 0x05,     // Report Count (5)
//      0x75, 0x01,     // Report Size (1)
//      0x05, 0x08,     // Usage Pg (LEDs)
//      0x19, 0x01,     // Usage Min (1)
//      0x29, 0x05,     // Usage Max (5)
//      0x91, 0x02,     // Output: (Data, Variable, Absolute)
//                      //
//                      // LED report padding
//      0x95, 0x01,     // Report Count (1)
//      0x75, 0x03,     // Report Size (3)
//      0x91, 0x01,     // Output: (Constant)
//                      //
//                      // Key arrays (6 bytes)
//      0x95, 0x06,     // Report Count (6)
//      0x75, 0x08,     // Report Size (8)
//      0x15, 0x00,     // Log Min (0)
//      0x25, 0x65,     // Log Max (101)
//      0x05, 0x07,     // Usage Pg (Key Codes)
//      0x19, 0x00,     // Usage Min (0)
//      0x29, 0x65,     // Usage Max (101)
//      0x81, 0x00,     // Input: (Data, Array)
//                      //
//      0xC0 ,           // End Collection


    //È«¼üÅÌ£º
    0x05,0x01,                  //0     GLOBAL_USAGE_PAGE(Generic Desktop Controls)
    0x09,0x06,                  //2     LOCAL_USAGE(Keyboard)
    0xA1,0x01,                  //4     MAIN_COLLECTION(Applicatior)
    0x85,REPORT_ID_ALL_KEYBOARD,                  //6     GLOBAL_REPORT_ID(2)
    0x05,0x07,                  //8     GLOBAL_USAGE_PAGE(Keyboard/Keypad)
    0x19,0x00,                  //10    LOCAL_USAGE_MINIMUM(4)
    0x29,0x77,                  //12    LOCAL_USAGE_MAXIMUM(112)
    0x15,0x00,                  //14    GLOBAL_LOGICAL_MINIMUM(0)
    0x25,0x01,                  //16    GLOBAL_LOCAL_MAXIMUM(1)
    0x75,0x01,                  //18    GLOBAL_REPORT_SIZE(1)
    0x95,0x78,                  //20    GLOBAL_REPORT_COUNT(120)
    0x81,0x02,                  //22    MAIN_INPUT(data var absolute NoWrap linear PreferredState NoNullPosition NonVolatile )  Input 15.0
    0xC0,                       //24    MAIN_COLLECTION_END


    //¶àÃ½Ìå¿ØÖÆ£º
    0x05,0x0C,                  //0     GLOBAL_USAGE_PAGE(Consumer)
    0x09,0x01,                  //2     LOCAL_USAGE(    Consumer Control    )
    0xA1,0x01,                  //4     MAIN_COLLECTION(Applicatior)
    0x85,REPORT_ID_CONSUMER,                  //6     GLOBAL_REPORT_ID(3)
    0x15,0x00,                  //8     GLOBAL_LOGICAL_MINIMUM(0)
    0x26,0xFF,0x1F,             //10    GLOBAL_LOCAL_MAXIMUM(8191/8191)
    0x19,0x00,                  //13    LOCAL_USAGE_MINIMUM(0)
    0x2A,0xFF,0x1F,             //15    LOCAL_USAGE_MAXIMUM(8191)
    0x75,0x10,                  //18    GLOBAL_REPORT_SIZE(16)
    0x95,0x01,                  //20    GLOBAL_REPORT_COUNT(1)
    0x81,0x00,                  //22    MAIN_INPUT(data array absolute NoWrap linear PreferredState NoNullPosition NonVolatile )    Input 2.0
    0xC0,                       //24    MAIN_COLLECTION_END


    //ÏµÍ³¿ØÖÆ£º
    0x05,0x01,                  //0     GLOBAL_USAGE_PAGE(Generic Desktop Controls)
    0x09,0x80,                  //2     LOCAL_USAGE()
    0xA1,0x01,                  //4     MAIN_COLLECTION(Applicatior)
    0x85,REPORT_ID_SYS_CTL,                  //6     GLOBAL_REPORT_ID(4)
    0x05,0x01,                  //8     GLOBAL_USAGE_PAGE(Generic Desktop Controls)
    0x19,0x81,                  //10    LOCAL_USAGE_MINIMUM(129)
    0x29,0x83,                  //12    LOCAL_USAGE_MAXIMUM(131)
    0x15,0x00,                  //14    GLOBAL_LOGICAL_MINIMUM(0)
    0x25,0x01,                  //16    GLOBAL_LOCAL_MAXIMUM(1)
    0x95,0x03,                  //18    GLOBAL_REPORT_COUNT(3)
    0x75,0x01,                  //20    GLOBAL_REPORT_SIZE(1)
    0x81,0x02,                  //22    MAIN_INPUT(data var absolute NoWrap linear PreferredState NoNullPosition NonVolatile )  Input 0.3
    0x95,0x01,                  //24    GLOBAL_REPORT_COUNT(1)
    0x75,0x05,                  //26    GLOBAL_REPORT_SIZE(5)
    0x81,0x01,                  //28    MAIN_INPUT(const array absolute NoWrap linear PreferredState NoNullPosition NonVolatile )   Input 1.0
    0xC0                       //30    MAIN_COLLECTION_END
};

//   -----±¨¸æÃèÊö·ûManufacturer--------------
const uint8_t HID_ReportDescriptorManufacturer[]=
{
    0x06, 0x80, 0xFF,  // Usage Page (Vendor Defined 0xFF80)
    0x09, 0x61,        // Usage (0x61)
    0xA1, 0x01,        // Collection (Application)
    0x06, 0xFF, 0xFF,  //   Usage Page (Vendor Defined 0xFFFF)
    0x19, 0x00,        //   Usage Minimum (0x00)
    0x29, 0x7F,        //   Usage Maximum (0x7F)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x75, 0x08,        //   Report Size (8)
    0x95, DevEP5SIZE,        //   Report Count (64)
    0x81, 0x02,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x06, 0xFF, 0xFF,  //   Usage Page (Vendor Defined 0xFFFF)
    0x19, 0x00,        //   Usage Minimum (0x00)
    0x29, 0x7F,        //   Usage Maximum (0x7F)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x75, 0x08,        //   Report Size (8)
    0x95, DevEP5SIZE,        //   Report Count (64)
    0x91, 0x02,        //   Output (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0xC0,              // End Collection

    // 42 bytes
};

//   -----±¨¸æÃèÊö·ûIAP--------------
const uint8_t HID_ReportDescriptorIAP_1[]=
{

    0x06, 0x60, 0xFF,  // Usage Page (Vendor Defined 0xFF70)
    0x09, 0x61,        // Usage (0x71)
    0xA1, 0x01,        // Collection (Application)
    0x09, 0x62,        //   Usage (0x62)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x95, 0x40,        //   Report Count (63)
    0x75, 0x08,        //   Report Size (8)
    0x81, 0x02,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x09, 0x63,        //   Usage (0x63)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x95, 0x40,        //   Report Count (63)
    0x75, 0x08,        //   Report Size (8)
    0x91, 0x02,        //   Output (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0xC0              // End Collection
};

//   -----±¨¸æÃèÊö·ûIAP--------------
const uint8_t HID_ReportDescriptorIAP[]=
{

    0x06, 0x70, 0xFF,  // Usage Page (Vendor Defined 0xFF70)
    0x09, 0x71,        // Usage (0x71)
    0xA1, 0x01,        // Collection (Application)
    0x09, 0x62,        //   Usage (0x62)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x95, 0x40,        //   Report Count (63)
    0x75, 0x08,        //   Report Size (8)
    0x81, 0x02,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x09, 0x63,        //   Usage (0x63)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x95, 0x40,        //   Report Count (63)
    0x75, 0x08,        //   Report Size (8)
    0x91, 0x02,        //   Output (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0xC0              // End Collection
};

/* Qualifier Descriptor */
const uint8_t  MyQuaDesc[ ] =
{
    0x0A,                                                   // bLength
    0x06,                                                   // bDescriptorType
    0x00, 0x02,                                             // bcdUSB
    0x00,                                                   // bDeviceClass
    0x00,                                                   // bDeviceSubClass
    0x00,                                                   // bDeviceProtocol
    0x40,                                                   // bMaxPacketSize0
    0x00,                                                   // bNumConfigurations
    0x00                                                    // bReserved
};

/* Language Descriptor */
const uint8_t MyLangDescr[ ] =
{
    0x04,
    0x03,
    0x09,
    0x04
};

/* Manufacturer Descriptor */
const uint8_t MyManuInfo[ ] =
{
    0x0E,
    0x03,
    'w',
    0,
    'c',
    0,
    'h',
    0,
    '.',
    0,
    'c',
    0,
    'n',
    0
};

/* Product Information */
uint8_t MyProdInfo[64]  =
{
    0x0C,
    0x03,
    'C',
    0,
    'H',
    0,
    '5',
    0,
    '8',
    0,
    '5',
    0
};

/* Serial Number Information */
uint8_t  MySerNumInfo[64] =
{
    0x16,
    0x03,
    '0',
    0,
    '1',
    0,
    '2',
    0,
    '3',
    0,
    '4',
    0,
    '5',
    0,
    '6',
    0,
    '7',
    0,
    '8',
    0,
    '9',
    0
};
