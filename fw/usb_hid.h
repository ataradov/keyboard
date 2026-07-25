// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2019-2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _USB_HID_H_
#define _USB_HID_H_

/*- Includes ----------------------------------------------------------------*/
#include "usb_std.h"

/*- Definitions -------------------------------------------------------------*/
#define USB_HID_BDC_V1_11          0x0111

#define USB_HID_NO_COUNTRY_CODE    0

#define USB_HID_IDLE_RESOLUTION    4 // ms

enum
{
  USB_HID_GET_REPORT   = 0x01,
  USB_HID_GET_IDLE     = 0x02,
  USB_HID_GET_PROTOCOL = 0x03,
  USB_HID_SET_REPORT   = 0x09,
  USB_HID_SET_IDLE     = 0x0a,
  USB_HID_SET_PROTOCOL = 0x0b,
};

enum
{
  USB_HID_DEVICE_CLASS = 3,  // USB Human Interface Device Class
};

enum
{
  USB_HID_SUB_CLASS_NOBOOT = 0x00,
  USB_HID_SUB_CLASS_BOOT   = 0x01,
};

enum
{
  USB_HID_PROTOCOL_GENERIC  = 0x00,
  USB_HID_PROTOCOL_KEYBOARD = 0x01,
  USB_HID_PROTOCOL_MOUSE    = 0x02,
};

enum
{
  USB_HID_DESCRIPTOR          = 0x21,
  USB_HID_REPORT_DESCRIPTOR   = 0x22,
  USB_HID_PHYSICAL_DESCRIPTOR = 0x23,
};

enum
{
  USB_HID_REPORT_TYPE_INPUT   = 1,
  USB_HID_REPORT_TYPE_OUTPUT  = 2,
  USB_HID_REPORT_TYPE_FEATURE = 3,
};

enum
{
  USB_HID_PROCOTOL_BOOT   = 0,
  USB_HID_PROCOTOL_REPORT = 1,
};

enum
{
  USB_HID_MODIFIER_LEFT_CTRL   = (1 << 0),
  USB_HID_MODIFIER_LEFT_SHIFT  = (1 << 1),
  USB_HID_MODIFIER_LEFT_ALT    = (1 << 2),
  USB_HID_MODIFIER_LEFT_GUI    = (1 << 3),
  USB_HID_MODIFIER_RIGHT_CTRL  = (1 << 4),
  USB_HID_MODIFIER_RIGHT_SHIFT = (1 << 5),
  USB_HID_MODIFIER_RIGHT_ALT   = (1 << 6),
  USB_HID_MODIFIER_RIGHT_GUI   = (1 << 7),
};

enum
{
  USB_HID_LED_NUM_LOCK    = (1 << 0),
  USB_HID_LED_CAPS_LOCK   = (1 << 1),
  USB_HID_LED_SCROLL_LOCK = (1 << 2),
  USB_HID_LED_COMPOSE     = (1 << 3),
  USB_HID_LED_KANA        = (1 << 4),
};

enum
{
  USB_HID_BUTTON_LEFT   = (1 << 0),
  USB_HID_BUTTON_RIGHT  = (1 << 1),
  USB_HID_BUTTON_MIDDLE = (1 << 2),
};

enum
{
  USB_HID_KEY_NONE             = 0x00, // Reserved (no event indicated)
  USB_HID_KEY_ERROR_ROLL_OVER  = 0x01, // Keyboard ErrorRollOver
  USB_HID_KEY_POST_FAIL        = 0x02, // Keyboard POSTFail
  USB_HID_KEY_ERROR_UNDEFINED  = 0x03, // Keyboard ErrorUndefined

  USB_HID_KEY_A                = 0x04, // Keyboard a and A
  USB_HID_KEY_B                = 0x05, // Keyboard b and B
  USB_HID_KEY_C                = 0x06, // Keyboard c and C
  USB_HID_KEY_D                = 0x07, // Keyboard d and D
  USB_HID_KEY_E                = 0x08, // Keyboard e and E
  USB_HID_KEY_F                = 0x09, // Keyboard f and F
  USB_HID_KEY_G                = 0x0a, // Keyboard g and G
  USB_HID_KEY_H                = 0x0b, // Keyboard h and H
  USB_HID_KEY_I                = 0x0c, // Keyboard i and I
  USB_HID_KEY_J                = 0x0d, // Keyboard j and J
  USB_HID_KEY_K                = 0x0e, // Keyboard k and K
  USB_HID_KEY_L                = 0x0f, // Keyboard l and L
  USB_HID_KEY_M                = 0x10, // Keyboard m and M
  USB_HID_KEY_N                = 0x11, // Keyboard n and N
  USB_HID_KEY_O                = 0x12, // Keyboard o and O
  USB_HID_KEY_P                = 0x13, // Keyboard p and P
  USB_HID_KEY_Q                = 0x14, // Keyboard q and Q
  USB_HID_KEY_R                = 0x15, // Keyboard r and R
  USB_HID_KEY_S                = 0x16, // Keyboard s and S
  USB_HID_KEY_T                = 0x17, // Keyboard t and T
  USB_HID_KEY_U                = 0x18, // Keyboard u and U
  USB_HID_KEY_V                = 0x19, // Keyboard v and V
  USB_HID_KEY_W                = 0x1a, // Keyboard w and W
  USB_HID_KEY_X                = 0x1b, // Keyboard x and X
  USB_HID_KEY_Y                = 0x1c, // Keyboard y and Y
  USB_HID_KEY_Z                = 0x1d, // Keyboard z and Z

  USB_HID_KEY_1                = 0x1e, // Keyboard 1 and !
  USB_HID_KEY_2                = 0x1f, // Keyboard 2 and @
  USB_HID_KEY_3                = 0x20, // Keyboard 3 and #
  USB_HID_KEY_4                = 0x21, // Keyboard 4 and $
  USB_HID_KEY_5                = 0x22, // Keyboard 5 and %
  USB_HID_KEY_6                = 0x23, // Keyboard 6 and ^
  USB_HID_KEY_7                = 0x24, // Keyboard 7 and &
  USB_HID_KEY_8                = 0x25, // Keyboard 8 and *
  USB_HID_KEY_9                = 0x26, // Keyboard 9 and (
  USB_HID_KEY_0                = 0x27, // Keyboard 0 and )

  USB_HID_KEY_ENTER            = 0x28, // Keyboard Return (ENTER)
  USB_HID_KEY_ESC              = 0x29, // Keyboard ESCAPE
  USB_HID_KEY_BACKSPACE        = 0x2a, // Keyboard DELETE (Backspace)
  USB_HID_KEY_TAB              = 0x2b, // Keyboard Tab
  USB_HID_KEY_SPACE            = 0x2c, // Keyboard Spacebar
  USB_HID_KEY_MINUS            = 0x2d, // Keyboard - and (underscore)
  USB_HID_KEY_EQUAL            = 0x2e, // Keyboard = and +
  USB_HID_KEY_LEFT_BRACE       = 0x2f, // Keyboard [ and {
  USB_HID_KEY_RIGHT_BRACE      = 0x30, // Keyboard ] and }
  USB_HID_KEY_BACKSLASH        = 0x31, // Keyboard \ and |
  USB_HID_KEY_HASH_TILDE       = 0x32, // Keyboard Non-US # and ~
  USB_HID_KEY_SEMICOLON        = 0x33, // Keyboard ; and :
  USB_HID_KEY_APOSTROPHE       = 0x34, // Keyboard ' and "
  USB_HID_KEY_GRAVE            = 0x35, // Keyboard Grave Accent and Tilde
  USB_HID_KEY_COMMA            = 0x36, // Keyboard , and <
  USB_HID_KEY_DOT              = 0x37, // Keyboard . and >
  USB_HID_KEY_SLASH            = 0x38, // Keyboard / and ?
  USB_HID_KEY_CAPS_LOCK        = 0x39, // Keyboard Caps Lock

  USB_HID_KEY_F1               = 0x3a, // Keyboard F1
  USB_HID_KEY_F2               = 0x3b, // Keyboard F2
  USB_HID_KEY_F3               = 0x3c, // Keyboard F3
  USB_HID_KEY_F4               = 0x3d, // Keyboard F4
  USB_HID_KEY_F5               = 0x3e, // Keyboard F5
  USB_HID_KEY_F6               = 0x3f, // Keyboard F6
  USB_HID_KEY_F7               = 0x40, // Keyboard F7
  USB_HID_KEY_F8               = 0x41, // Keyboard F8
  USB_HID_KEY_F9               = 0x42, // Keyboard F9
  USB_HID_KEY_F10              = 0x43, // Keyboard F10
  USB_HID_KEY_F11              = 0x44, // Keyboard F11
  USB_HID_KEY_F12              = 0x45, // Keyboard F12

  USB_HID_KEY_PRINT_SCREEN     = 0x46, // Keyboard Print Screen
  USB_HID_KEY_SCROLL_LOCK      = 0x47, // Keyboard Scroll Lock
  USB_HID_KEY_PAUSE            = 0x48, // Keyboard Pause
  USB_HID_KEY_INSERT           = 0x49, // Keyboard Insert
  USB_HID_KEY_HOME             = 0x4a, // Keyboard Home
  USB_HID_KEY_PAGE_UP          = 0x4b, // Keyboard Page Up
  USB_HID_KEY_DELETE           = 0x4c, // Keyboard Delete Forward
  USB_HID_KEY_END              = 0x4d, // Keyboard End
  USB_HID_KEY_PAGE_DOWN        = 0x4e, // Keyboard Page Down
  USB_HID_KEY_RIGHT            = 0x4f, // Keyboard Right Arrow
  USB_HID_KEY_LEFT             = 0x50, // Keyboard Left Arrow
  USB_HID_KEY_DOWN             = 0x51, // Keyboard Down Arrow
  USB_HID_KEY_UP               = 0x52, // Keyboard Up Arrow

  USB_HID_KEY_NUM_LOCK         = 0x53, // Keyboard Num Lock and Clear
  USB_HID_KEY_KPSLASH          = 0x54, // Keypad /
  USB_HID_KEY_KPASTERISK       = 0x55, // Keypad *
  USB_HID_KEY_KPMINUS          = 0x56, // Keypad -
  USB_HID_KEY_KPPLUS           = 0x57, // Keypad +
  USB_HID_KEY_KPENTER          = 0x58, // Keypad ENTER
  USB_HID_KEY_KP1              = 0x59, // Keypad 1 and End
  USB_HID_KEY_KP2              = 0x5a, // Keypad 2 and Down Arrow
  USB_HID_KEY_KP3              = 0x5b, // Keypad 3 and PageDn
  USB_HID_KEY_KP4              = 0x5c, // Keypad 4 and Left Arrow
  USB_HID_KEY_KP5              = 0x5d, // Keypad 5
  USB_HID_KEY_KP6              = 0x5e, // Keypad 6 and Right Arrow
  USB_HID_KEY_KP7              = 0x5f, // Keypad 7 and Home
  USB_HID_KEY_KP8              = 0x60, // Keypad 8 and Up Arrow
  USB_HID_KEY_KP9              = 0x61, // Keypad 9 and Page Up
  USB_HID_KEY_KP0              = 0x62, // Keypad 0 and Insert
  USB_HID_KEY_KPDOT            = 0x63, // Keypad . and Delete

  USB_HID_KEY_EXECUTE          = 0x74, // Keyboard Execute
  USB_HID_KEY_HELP             = 0x75, // Keyboard Help
  USB_HID_KEY_MENU             = 0x76, // Keyboard Menu
  USB_HID_KEY_SELECT           = 0x77, // Keyboard Select
  USB_HID_KEY_STOP             = 0x78, // Keyboard Stop
  USB_HID_KEY_AGAIN            = 0x79, // Keyboard Again
  USB_HID_KEY_UNDO             = 0x7a, // Keyboard Undo
  USB_HID_KEY_CUT              = 0x7b, // Keyboard Cut
  USB_HID_KEY_COPY             = 0x7c, // Keyboard Copy
  USB_HID_KEY_PASTE            = 0x7d, // Keyboard Paste
  USB_HID_KEY_FIND             = 0x7e, // Keyboard Find
  USB_HID_KEY_MUTE             = 0x7f, // Keyboard Mute
  USB_HID_KEY_VOLUME_UP        = 0x80, // Keyboard Volume Up
  USB_HID_KEY_VOLUME_DOWN      = 0x81, // Keyboard Volume Down

  // Non-standard, not supported by all OS
  USB_HID_KEY_MEDIA_PLAY_PAUSE = 0xe8,
  USB_HID_KEY_MEDIA_STOP_CD    = 0xe9,
  USB_HID_KEY_MEDIA_PREV_SONG  = 0xea,
  USB_HID_KEY_MEDIA_NEXT_SONG  = 0xeb,
  USB_HID_KEY_MEDIA_EJECT_CD   = 0xec,
  USB_HID_KEY_MEDIA_VOLUME_UP  = 0xed,
  USB_HID_KEY_MEDIA_VOLUME_DOWN = 0xee,
  USB_HID_KEY_MEDIA_MUTE       = 0xef,
  USB_HID_KEY_MEDIA_WWW        = 0xf0,
  USB_HID_KEY_MEDIA_BACK       = 0xf1,
  USB_HID_KEY_MEDIA_FORWARD    = 0xf2,
  USB_HID_KEY_MEDIA_STOP       = 0xf3,
  USB_HID_KEY_MEDIA_FIND       = 0xf4,
  USB_HID_KEY_MEDIA_SCROLL_UP  = 0xf5,
  USB_HID_KEY_MEDIA_SCROLL_DOWN = 0xf6,
  USB_HID_KEY_MEDIA_EDIT       = 0xf7,
  USB_HID_KEY_MEDIA_SLEEP      = 0xf8,
  USB_HID_KEY_MEDIA_COFFEE     = 0xf9,
  USB_HID_KEY_MEDIA_REFRESH    = 0xfa,
  USB_HID_KEY_MEDIA_CALC       = 0xfb,
};

/*- Types -------------------------------------------------------------------*/
typedef struct USB_PACK
{
  uint8_t   bLength;
  uint8_t   bDescriptorType;
  uint16_t  bcdHID;
  uint8_t   bCountryCode;
  uint8_t   bNumDescriptors;
  uint8_t   bDescriptorType1;
  uint16_t  wDescriptorLength;
} usb_hid_descriptor_t;

/*- Prototypes --------------------------------------------------------------*/
void usb_hid_init(void);
void usb_hid_task(void);
void usb_hid_enable(bool state);
bool usb_hid_keyboard_ready(void);
bool usb_hid_mouse_ready(void);
void usb_hid_set_keyboard_report(uint8_t *report);
void usb_hid_set_mouse_report(uint8_t *report);
bool usb_hid_handle_request(usb_request_t *request);

void usb_hid_leds_callback(int leds);

#endif // _USB_HID_H_

