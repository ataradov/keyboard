// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "timer.h"
#include "mouse.h"
#include "scan.h"
#include "usb.h"
#include "usb_hid.h"

/*- Definitions -------------------------------------------------------------*/
#define MOUSE_MOVE_DELAY       25  // ms
#define MOUSE_WHEEL_DELAY      125 // ms
#define MOUSE_WHEEL_REPEAT     25  // ms

/*- Variables ---------------------------------------------------------------*/
static bool g_mouse_u;
static bool g_mouse_d;
static bool g_mouse_l;
static bool g_mouse_r;
static bool g_mouse_wu;
static bool g_mouse_wd;

static int g_mouse_b;
static int g_mouse_x;
static int g_mouse_y;
static int g_mouse_w;

static int g_mouse_move_delay;
static Timer g_mouse_move_timer;
static Timer g_mouse_speed_timer;

static Timer g_mouse_wheel_timer;

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
void mouse_init(void)
{
}

//-----------------------------------------------------------------------------
static void mouse_send_report(int b, int x, int y, int w)
{
  uint8_t report[USB_HID_MOUSE_REPORT_SIZE] = { b, x, y, w };
  usb_hid_set_mouse_report(report);
}

//-----------------------------------------------------------------------------
void mouse_stop(void)
{
  timer_stop(&g_mouse_move_timer);

  g_mouse_u = false;
  g_mouse_d = false;
  g_mouse_l = false;
  g_mouse_r = false;
  g_mouse_wu = false;
  g_mouse_wd = false;

  g_mouse_b = 0;
  g_mouse_x = 0;
  g_mouse_y = 0;
  g_mouse_w = 0;

  mouse_send_report(0, 0, 0, 0);
}

//-----------------------------------------------------------------------------
static void mouse_button(int button, bool pressed)
{
  if (pressed)
    g_mouse_b |= button;
  else
    g_mouse_b &= ~button;

  mouse_send_report(g_mouse_b, 0, 0, 0);
}

//-----------------------------------------------------------------------------
bool mouse_handler(int key, bool pressed)
{
  bool new_move  = (0 == g_mouse_x && 0 == g_mouse_y);
  bool new_wheel = (0 == g_mouse_w);

  if (USB_HID_KEY_UP == key)
  {
    g_mouse_u = pressed;
    g_mouse_y = pressed ? -1 : g_mouse_d;
  }
  else if (USB_HID_KEY_DOWN == key)
  {
    g_mouse_d = pressed;
    g_mouse_y = pressed ? 1 : -g_mouse_u;
  }
  else if (USB_HID_KEY_LEFT == key)
  {
    g_mouse_l = pressed;
    g_mouse_x = pressed ? -1 : g_mouse_r;
  }
  else if (USB_HID_KEY_RIGHT == key)
  {
    g_mouse_r = pressed;
    g_mouse_x = pressed ? 1 : -g_mouse_l;
  }
  else if (USB_HID_KEY_PAGE_UP == key)
  {
    g_mouse_wu = pressed;
    g_mouse_w = pressed ? 1 : g_mouse_wd;
  }
  else if (USB_HID_KEY_PAGE_DOWN == key)
  {
    g_mouse_wd = pressed;
    g_mouse_w = pressed ? -1 : g_mouse_wu;
  }
  else if (SCAN_KEY_RIGHT_CTRL == key)
  {
    mouse_button(USB_HID_BUTTON_RIGHT, pressed);
  }
  else if (SCAN_KEY_RIGHT_ALT == key)
  {
    mouse_button(USB_HID_BUTTON_MIDDLE, pressed);
  }
  else if (SCAN_KEY_RIGHT_GUI == key)
  {
    mouse_button(USB_HID_BUTTON_LEFT, pressed);
  }
  else
    return false;

  if ((g_mouse_x || g_mouse_y) && new_move)
  {
    g_mouse_move_delay = MOUSE_MOVE_DELAY;
    timer_start(&g_mouse_move_timer, g_mouse_move_delay);
    timer_start(&g_mouse_speed_timer, 250);
    mouse_send_report(g_mouse_b, g_mouse_x, g_mouse_y, 0);
  }

  if (g_mouse_w && new_wheel)
  {
    timer_start(&g_mouse_wheel_timer, MOUSE_WHEEL_DELAY);
    mouse_send_report(g_mouse_b, 0, 0, g_mouse_w);
  }

  return true;
}

//-----------------------------------------------------------------------------
void mouse_task(void)
{
  if (timer_expired(&g_mouse_move_timer, false))
  {
    mouse_send_report(g_mouse_b, g_mouse_x, g_mouse_y, 0);

    if (g_mouse_x || g_mouse_y)
    {
      if (timer_expired(&g_mouse_speed_timer, true))
        g_mouse_move_delay = (g_mouse_move_delay / 2) + 1;

      timer_start(&g_mouse_move_timer, g_mouse_move_delay);
    }
    else
    {
      timer_stop(&g_mouse_speed_timer);
    }
  }

  if (timer_expired(&g_mouse_wheel_timer, false))
  {
    mouse_send_report(g_mouse_b, 0, 0, g_mouse_w);

    if (g_mouse_w)
      timer_start(&g_mouse_wheel_timer, MOUSE_WHEEL_REPEAT);
  }
}

