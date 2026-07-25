// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _USB_DESCRIPTORS_H_
#define _USB_DESCRIPTORS_H_

/*- Includes ----------------------------------------------------------------*/
#include "usb_std.h"
#include "usb_hid.h"

/*- Definitions -------------------------------------------------------------*/
#define USB_BCD_VERSION      0x0200

#define USB_HID_ENABLE_KEYBOARD
#define USB_HID_ENABLE_MOUSE

enum
{
  USB_STR_ZERO,
  USB_STR_MANUFACTURER,
  USB_STR_PRODUCT,
  USB_STR_SERIAL_NUMBER,
#ifdef USB_HID_ENABLE_KEYBOARD
  USB_STR_KEYBOARD,
#endif
#ifdef USB_HID_ENABLE_MOUSE
  USB_STR_MOUSE,
#endif
  USB_STR_COUNT,
};

enum
{
  USB_HID_EP_KEYBOARD = 1,
  USB_HID_EP_MOUSE    = 2,
};

enum
{
  USB_HID_KEYBOARD_REPORT_SIZE = 8,
  USB_HID_MOUSE_REPORT_SIZE    = 4,
};

enum
{
#ifdef USB_HID_ENABLE_KEYBOARD
  USB_INTF_KEYBOARD,
#endif
#ifdef USB_HID_ENABLE_MOUSE
  USB_INTF_MOUSE,
#endif
  USB_INTF_COUNT,
};

/*- Types -------------------------------------------------------------------*/
typedef struct USB_PACK
{
  usb_configuration_descriptor_t                   configuration;

#ifdef USB_HID_ENABLE_KEYBOARD
  usb_interface_descriptor_t                       keyboard_interface;
  usb_hid_descriptor_t                             keyboard_hid;
  usb_endpoint_descriptor_t                        keyboard_ep_in;
#endif

#ifdef USB_HID_ENABLE_MOUSE
  usb_interface_descriptor_t                       mouse_interface;
  usb_hid_descriptor_t                             mouse_hid;
  usb_endpoint_descriptor_t                        mouse_ep_in;
#endif
} usb_configuration_hierarchy_t;

//-----------------------------------------------------------------------------
extern const usb_device_descriptor_t usb_device_descriptor;
extern const usb_configuration_hierarchy_t usb_configuration_hierarchy;
#ifdef USB_HID_ENABLE_KEYBOARD
extern const uint8_t usb_hid_keyboard_descriptor[63];
#endif
#ifdef USB_HID_ENABLE_MOUSE
extern const uint8_t usb_hid_mouse_descriptor[52];
#endif
extern const usb_string_descriptor_zero_t usb_string_descriptor_zero;
extern const char *usb_strings[];
extern const usb_class_handler_t usb_class_handlers[1];
extern char usb_serial_number[16];

#endif // _USB_DESCRIPTORS_H_

