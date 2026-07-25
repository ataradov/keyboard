// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _SCAN_H_
#define _SCAN_H_

/*- Definitions -------------------------------------------------------------*/
enum
{
  SCAN_LED_CAPS_LOCK = (1 << 0),
  SCAN_LED_AUX_1     = (1 << 1),
  SCAN_LED_AUX_2     = (1 << 2),
};

// Values must not conflict with USB_HID_KEY values.
// Order must match USB_HID_MODIFIER values.
enum
{
  SCAN_KEY_LEFT_CTRL = 0xa0,
  SCAN_KEY_LEFT_SHIFT,
  SCAN_KEY_LEFT_ALT,
  SCAN_KEY_LEFT_GUI,
  SCAN_KEY_RIGHT_CTRL,
  SCAN_KEY_RIGHT_SHIFT,
  SCAN_KEY_RIGHT_ALT,
  SCAN_KEY_RIGHT_GUI,
  SCAN_KEY_FN,
  SCAN_KEY_AUX_1,
  SCAN_KEY_AUX_2,
};

/*- Prototypes --------------------------------------------------------------*/
void scan_init(void);
void scan_led(int led, bool value);
void scan_task(void);

#endif // _SCAN_H_

