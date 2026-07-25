// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include "usb.h"
#include "usb_std.h"
#include "usb_hid.h"
#include "usb_descriptors.h"
#include "timer.h"

/*- Definitions -------------------------------------------------------------*/
#define USB_HID_MAX_REPORT_SIZE  8

/*- Types -------------------------------------------------------------------*/
typedef struct
{
  uint8_t  *descriptor;
  int      descriptor_size;
  alignas(4) uint8_t report[USB_HID_MAX_REPORT_SIZE];
  int      report_size;
  int      endpoint;
  uint8_t  idle;
  uint8_t  protocol;
  bool     pending;
  bool     busy;
  Timer    timer;
} UsbHidDevice;

/*- Variables ---------------------------------------------------------------*/
static UsbHidDevice g_usb_hid_device[USB_INTF_COUNT];
static bool g_usb_hid_enabled;

/*- Prototypes --------------------------------------------------------------*/
#ifdef USB_HID_ENABLE_KEYBOARD
static void usb_hid_keyboard_send_callback(void);
#endif
#ifdef USB_HID_ENABLE_MOUSE
static void usb_hid_mouse_send_callback(void);
#endif
static void usb_hid_update_timers(void);

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
void usb_hid_init(void)
{
#ifdef USB_HID_ENABLE_KEYBOARD
  UsbHidDevice *k = &g_usb_hid_device[USB_INTF_KEYBOARD];

  k->descriptor      = (uint8_t *)usb_hid_keyboard_descriptor;
  k->descriptor_size = sizeof(usb_hid_keyboard_descriptor);
  k->report_size     = USB_HID_KEYBOARD_REPORT_SIZE;
  k->endpoint        = USB_HID_EP_KEYBOARD;
  k->idle            = 500 / USB_HID_IDLE_RESOLUTION;
  k->protocol        = USB_HID_PROCOTOL_REPORT;

  usb_set_send_callback(USB_HID_EP_KEYBOARD, usb_hid_keyboard_send_callback);
#endif

#ifdef USB_HID_ENABLE_MOUSE
  UsbHidDevice *m = &g_usb_hid_device[USB_INTF_MOUSE];

  m->descriptor      = (uint8_t *)usb_hid_mouse_descriptor;
  m->descriptor_size = sizeof(usb_hid_mouse_descriptor);
  m->report_size     = USB_HID_MOUSE_REPORT_SIZE;
  m->endpoint        = USB_HID_EP_MOUSE;
  m->idle            = 0;
  m->protocol        = USB_HID_PROCOTOL_REPORT;

  usb_set_send_callback(USB_HID_EP_MOUSE, usb_hid_mouse_send_callback);
#endif

  usb_hid_update_timers();
}

//-----------------------------------------------------------------------------
static void usb_hid_device_task(UsbHidDevice *device)
{
  if (timer_expired(&device->timer, true))
    device->pending = true;

  if (g_usb_hid_enabled && device->pending && !device->busy)
  {
    device->busy    = true;
    device->pending = false;
    usb_send(device->endpoint, device->report, device->report_size);
  }
}

//-----------------------------------------------------------------------------
void usb_hid_enable(bool state)
{
  g_usb_hid_enabled = state;

#ifdef USB_HID_ENABLE_KEYBOARD
  g_usb_hid_device[USB_INTF_KEYBOARD].busy    = false;
  g_usb_hid_device[USB_INTF_KEYBOARD].pending = false;
#endif

#ifdef USB_HID_ENABLE_MOUSE
  g_usb_hid_device[USB_INTF_MOUSE].busy    = false;
  g_usb_hid_device[USB_INTF_MOUSE].pending = false;
#endif
}

//-----------------------------------------------------------------------------
#ifdef USB_HID_ENABLE_KEYBOARD
bool usb_hid_keyboard_ready(void)
{
  return !(g_usb_hid_device[USB_INTF_KEYBOARD].busy || g_usb_hid_device[USB_INTF_KEYBOARD].pending);
}
#endif

//-----------------------------------------------------------------------------
#ifdef USB_HID_ENABLE_MOUSE
bool usb_hid_mouse_ready(void)
{
  return !(g_usb_hid_device[USB_INTF_MOUSE].busy || g_usb_hid_device[USB_INTF_MOUSE].pending);
}
#endif

//-----------------------------------------------------------------------------
#ifdef USB_HID_ENABLE_KEYBOARD
static void usb_hid_keyboard_send_callback(void)
{
  g_usb_hid_device[USB_INTF_KEYBOARD].busy = false;
}
#endif

//-----------------------------------------------------------------------------
#ifdef USB_HID_ENABLE_MOUSE
static void usb_hid_mouse_send_callback(void)
{
  g_usb_hid_device[USB_INTF_MOUSE].busy = false;
}
#endif

//-----------------------------------------------------------------------------
void usb_hid_task(void)
{
#ifdef USB_HID_ENABLE_KEYBOARD
  usb_hid_device_task(&g_usb_hid_device[USB_INTF_KEYBOARD]);
#endif
#ifdef USB_HID_ENABLE_MOUSE
  usb_hid_device_task(&g_usb_hid_device[USB_INTF_MOUSE]);
#endif
}

//-----------------------------------------------------------------------------
void usb_hid_set_report(UsbHidDevice *device, uint8_t *report)
{
  for (int i = 0; i < device->report_size; i++)
  {
    device->pending |= (device->report[i] != report[i]);
    device->report[i] = report[i];
  }
}

//-----------------------------------------------------------------------------
#ifdef USB_HID_ENABLE_KEYBOARD
void usb_hid_set_keyboard_report(uint8_t *report)
{
  usb_hid_set_report(&g_usb_hid_device[USB_INTF_KEYBOARD], report);
}
#endif

//-----------------------------------------------------------------------------
#ifdef USB_HID_ENABLE_MOUSE
void usb_hid_set_mouse_report(uint8_t *report)
{
  g_usb_hid_device[USB_INTF_MOUSE].pending = true;

  usb_hid_set_report(&g_usb_hid_device[USB_INTF_MOUSE], report);
}
#endif

//-----------------------------------------------------------------------------
static void usb_hid_set_report_handler(uint8_t *data, int size)
{
  if (size == sizeof(uint8_t))
    usb_hid_leds_callback(data[0]);
}

//-----------------------------------------------------------------------------
static void usb_hid_update_timer(UsbHidDevice *device)
{
  if (device->idle > 0)
  {
    int timeout = device->idle * USB_HID_IDLE_RESOLUTION;

    if (timer_started(&device->timer))
    {
      if (timer_remaining(&device->timer) < USB_HID_IDLE_RESOLUTION)
      {
        timer_start(&device->timer, timeout);
        device->pending = true;
      }
      else
      {
        timer_set_timeout(&device->timer, timeout);
      }
    }
    else
    {
      timer_start(&device->timer, timeout);
    }
  }
  else
  {
    timer_stop(&device->timer);
  }
}

//-----------------------------------------------------------------------------
static void usb_hid_update_timers(void)
{
#ifdef USB_HID_ENABLE_KEYBOARD
  usb_hid_update_timer(&g_usb_hid_device[USB_INTF_KEYBOARD]);
#endif
#ifdef USB_HID_ENABLE_MOUSE
  usb_hid_update_timer(&g_usb_hid_device[USB_INTF_MOUSE]);
#endif
}

//-----------------------------------------------------------------------------
bool usb_hid_handle_request(usb_request_t *request)
{
  int length = request->wLength;

  switch (USB_CMD_VALUE(request))
  {
    case USB_CMD(IN, INTERFACE, STANDARD, GET_DESCRIPTOR):
    {
      int type = request->wValue >> 8;

      if (request->wIndex < USB_INTF_COUNT && USB_HID_REPORT_DESCRIPTOR == type)
      {
        length = USB_LIMIT(length, g_usb_hid_device[request->wIndex].descriptor_size);
        usb_control_send(g_usb_hid_device[request->wIndex].descriptor, length);
      }
      else
      {
        return false;
      }
    } break;

    case USB_CMD(OUT, INTERFACE, CLASS, HID_SET_IDLE):
    {
      int idle = request->wValue >> 8;
      int id   = request->wValue & 0xff;

      if (request->wIndex < USB_INTF_COUNT && 0 == request->wLength && 0 == id)
      {
        g_usb_hid_device[request->wIndex].idle = idle;
        usb_hid_update_timers();
        usb_control_send_zlp();
      }
      else
      {
        return false;
      }
    } break;

    case USB_CMD(IN, INTERFACE, CLASS, HID_GET_IDLE):
    {
      if (request->wIndex < USB_INTF_COUNT && request->wLength == sizeof(uint8_t))
        usb_control_send(&g_usb_hid_device[request->wIndex].idle, sizeof(uint8_t));
      else
        return false;
    } break;

    case USB_CMD(OUT, INTERFACE, CLASS, HID_SET_REPORT):
    {
      int type = request->wValue >> 8;
      int id   = request->wValue & 0xff;

      if (USB_INTF_KEYBOARD == request->wIndex && USB_HID_REPORT_TYPE_OUTPUT == type &&
          0 == id && request->wLength == sizeof(uint8_t))
      {
        usb_control_recv(usb_hid_set_report_handler);
      }
      else
      {
        return false;
      }
    } break;

    case USB_CMD(IN, INTERFACE, CLASS, HID_GET_REPORT):
    {
      int type = request->wValue >> 8;
      int id   = request->wValue & 0xff;

      if (request->wIndex < USB_INTF_COUNT && USB_HID_REPORT_TYPE_INPUT == type && id == 0)
      {
        length = USB_LIMIT(length, g_usb_hid_device[request->wIndex].report_size);
        usb_control_send(g_usb_hid_device[request->wIndex].report, length);
      }
      else
      {
        return false;
      }
    } break;

    case USB_CMD(OUT, INTERFACE, CLASS, HID_SET_PROTOCOL):
    {
      if (request->wIndex < USB_INTF_COUNT)
      {
        g_usb_hid_device[request->wIndex].protocol = request->wValue;
        usb_control_send_zlp();
      }
      else
      {
        return false;
      }
    } break;

    case USB_CMD(IN, INTERFACE, CLASS, HID_GET_PROTOCOL):
    {
      if (request->wIndex < USB_INTF_COUNT && request->wLength == sizeof(uint8_t))
        usb_control_send(&g_usb_hid_device[request->wIndex].protocol, sizeof(uint8_t));
      else
        return false;
    } break;

    default:
      return false;
  }

  return true;
}

