// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "backlight.h"
#include "debug.h"
#include "timer.h"
#include "logic.h"
#include "mouse.h"
#include "macro.h"
#include "scan.h"
#include "main.h"
#include "usb.h"
#include "usb_hid.h"

/*- Definitions -------------------------------------------------------------*/
#define LOGIC_ROLLOVER                 (USB_HID_KEYBOARD_REPORT_SIZE-2)
#define LOGIC_MACRO_BLINK_INTERVAL     250 // ms

#define LOGIC_DEC_LEN          10
#define LOGIC_HEX_LEN          16
#define LOGIC_ALPHA_LEN        26
#define LOGIC_SYM_LEN          33

/*- Constants ---------------------------------------------------------------*/
static uint8_t c_logic_bl_level[12] = { 0, 11, 23, 35, 46, 58, 70, 81, 93, 105, 116, 128 };

static const char c_logic_hex[LOGIC_HEX_LEN] = "0123456789ABCDEF";
static const char c_logic_all[LOGIC_DEC_LEN + LOGIC_ALPHA_LEN*2 + LOGIC_SYM_LEN] =
    "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ`~!@#$%^&*()_+-=[]{}\\|;':\",./<>?";

/*- Variables ---------------------------------------------------------------*/
static uint8_t g_logic_keys[LOGIC_ROLLOVER];
static int g_logic_mod;
static bool g_logic_fn;
static bool g_logic_fn_latch;
static bool g_logic_fn_alt;
static bool g_logic_fn_shift;
static Timer g_logic_blink_timer;
static bool g_logic_blink_state;
static bool g_logic_macro_recording;
static int g_logic_arg = 8;

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
void logic_init(void)
{
  backlight_set_level(c_logic_bl_level[1]);
}

//-----------------------------------------------------------------------------
static int logic_key_to_mod(int key)
{
  if (key >= SCAN_KEY_LEFT_CTRL && key <= SCAN_KEY_RIGHT_GUI)
    return (1 << (key - SCAN_KEY_LEFT_CTRL));
  else
    return 0;
}

//-----------------------------------------------------------------------------
static void logic_keyboard_report_add(int key)
{
  int mod = logic_key_to_mod(key);

  if (mod)
  {
    g_logic_mod |= mod;
    return;
  }

  for (int i = 0; i < LOGIC_ROLLOVER; i++)
  {
    if (g_logic_keys[i] == key)
      return;
  }

  for (int i = LOGIC_ROLLOVER-1; i > 0; i--)
    g_logic_keys[i] = g_logic_keys[i-1];

  g_logic_keys[0] = key;
}

//-----------------------------------------------------------------------------
static void logic_keyboard_report_remove(int key)
{
  int mod = logic_key_to_mod(key);

  if (mod)
  {
    g_logic_mod &= ~mod;
    return;
  }

  for (int i = 0; i < LOGIC_ROLLOVER; i++)
  {
    if (g_logic_keys[i] != key)
      continue;

    for (; i < LOGIC_ROLLOVER-1; i++)
      g_logic_keys[i] = g_logic_keys[i+1];

    g_logic_keys[LOGIC_ROLLOVER-1] = USB_HID_KEY_NONE;
  }
}

//-----------------------------------------------------------------------------
static void logic_send_keyboard_report(void)
{
  uint8_t report[USB_HID_KEYBOARD_REPORT_SIZE];

  report[0] = g_logic_mod;
  report[1] = 0;

  for (int i = 0; i < LOGIC_ROLLOVER; i++)
    report[i+2] = g_logic_keys[i];

  usb_hid_set_keyboard_report(report);
}

//-----------------------------------------------------------------------------
static void logic_blink(int interval)
{
  if (interval > 0)
  {
    g_logic_blink_state = false;
    scan_led(SCAN_LED_AUX_1, false);
    timer_start(&g_logic_blink_timer, interval);
  }
  else
  {
    scan_led(SCAN_LED_AUX_1, g_logic_fn_latch);
    timer_stop(&g_logic_blink_timer);
  }
}

//-----------------------------------------------------------------------------
static void logic_send_rand(const char *set, int size)
{
  char str[16];

  for (int i = 0; i < g_logic_arg; i++)
    str[i] = set[rand_8() % size];

  str[g_logic_arg] = 0;

  macro_str(str);
}

//-----------------------------------------------------------------------------
static void logic_fn_handler(int key, bool pressed)
{
  if (SCAN_KEY_LEFT_ALT == key || SCAN_KEY_RIGHT_ALT == key)
    g_logic_fn_alt = pressed;
  else if (SCAN_KEY_LEFT_SHIFT == key || SCAN_KEY_RIGHT_SHIFT == key)
    g_logic_fn_shift = pressed;

  if (!pressed)
    return;

  if (USB_HID_KEY_D == key)
  {
    logic_send_rand(c_logic_all, LOGIC_DEC_LEN);
  }
  else if (USB_HID_KEY_X == key)
  {
    if (g_logic_fn_shift)
      logic_send_rand(c_logic_hex, LOGIC_HEX_LEN);
    else
      logic_send_rand(c_logic_all, LOGIC_HEX_LEN);
  }
  else if (USB_HID_KEY_A == key)
  {
    if (g_logic_fn_alt)
      logic_send_rand(&c_logic_all[LOGIC_DEC_LEN], LOGIC_ALPHA_LEN*2);
    else if (g_logic_fn_shift)
      logic_send_rand(&c_logic_all[LOGIC_DEC_LEN + LOGIC_ALPHA_LEN], LOGIC_ALPHA_LEN);
    else
      logic_send_rand(&c_logic_all[LOGIC_DEC_LEN], LOGIC_ALPHA_LEN);
  }
  else if (USB_HID_KEY_N == key)
  {
    logic_send_rand(c_logic_all, LOGIC_DEC_LEN + LOGIC_ALPHA_LEN);
  }
  else if (USB_HID_KEY_S == key)
  {
    logic_send_rand(&c_logic_all[LOGIC_DEC_LEN + LOGIC_ALPHA_LEN*2], LOGIC_SYM_LEN);
  }
  else if (USB_HID_KEY_R == key)
  {
    logic_send_rand(c_logic_all, sizeof(c_logic_all));
  }
  else if (key >= USB_HID_KEY_1 && key <= USB_HID_KEY_0)
  {
    g_logic_arg = (USB_HID_KEY_0 == key) ? 0 : (key - USB_HID_KEY_1 + 1);
  }
  else if (key >= USB_HID_KEY_F1 && key <= USB_HID_KEY_F12)
  {
    backlight_set_level(c_logic_bl_level[key - USB_HID_KEY_F1]);
  }
  else if (USB_HID_KEY_B == key && g_logic_fn_latch)
  {
    run_bootloader();
  }
}

//-----------------------------------------------------------------------------
static bool logic_macro_handler(int key, bool pressed)
{
  if (!pressed)
    return false;

  if (SCAN_KEY_AUX_1 == key && g_logic_fn)
  {
    g_logic_macro_recording = true;
    logic_blink(LOGIC_MACRO_BLINK_INTERVAL);
    macro_start();
  }
  else if (SCAN_KEY_AUX_1 == key)
  {
    if (g_logic_macro_recording)
    {
      g_logic_macro_recording = false;
      logic_blink(0);
      macro_stop();
    }
    else
    {
      macro_playback();
    }
  }
  else
    return false;

  return true;
}

//-----------------------------------------------------------------------------
void logic_sim_key(int key, bool pressed)
{
  if (pressed)
    logic_keyboard_report_add(key);
  else
    logic_keyboard_report_remove(key);

  logic_send_keyboard_report();
}

//-----------------------------------------------------------------------------
void logic_key(int key, bool pressed)
{
  if (SCAN_KEY_FN == key)
  {
    g_logic_fn       = pressed;
    g_logic_fn_alt   = false;
    g_logic_fn_shift = false;

    if (!pressed)
      mouse_stop();

    return;
  }
  else if (SCAN_KEY_AUX_2 == key)
  {
    if (pressed)
    {
      g_logic_fn_latch = !g_logic_fn_latch;
      scan_led(SCAN_LED_AUX_2, g_logic_fn_latch);
    }

    if (!g_logic_fn_latch)
      mouse_stop();

    return;
  }

  if (logic_macro_handler(key, pressed))
    return;

  if (g_logic_fn)
  {
    if (mouse_handler(key, pressed))
      return;

    logic_fn_handler(key, pressed);

    return;
  }

  if (g_logic_fn_latch)
  {
    if (mouse_handler(key, pressed))
      return;
  }

  macro_key(key, pressed);

  logic_sim_key(key, pressed);
}

//-----------------------------------------------------------------------------
void logic_task(void)
{
  if (timer_expired(&g_logic_blink_timer, true))
  {
    g_logic_blink_state = !g_logic_blink_state;
    scan_led(SCAN_LED_AUX_1, g_logic_blink_state);
  }
}

