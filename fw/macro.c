// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "scan.h"
#include "timer.h"
#include "logic.h"
#include "macro.h"
#include "usb_hid.h"

/*- Definitions -------------------------------------------------------------*/
#define MACRO_BUFFER_SIZE      512
#define MACRO_INT_BUFFER_SIZE  128
#define MACRO_INT_BUFFER_OVR   4
#define MACRO_INTERVAL         3 // ms

/*- Variables ---------------------------------------------------------------*/
static uint16_t g_macro_buffer[MACRO_BUFFER_SIZE];
static int g_macro_size;

static uint16_t g_macro_int_buffer[MACRO_INT_BUFFER_SIZE + MACRO_INT_BUFFER_OVR];

static Timer g_macro_timer;
static uint16_t *g_macro_playback_ptr;
static int g_macro_playback_size;

static bool g_macro_recording;

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
void macro_init(void)
{
}

//-----------------------------------------------------------------------------
void macro_start(void)
{
  g_macro_size          = 0;
  g_macro_playback_size = 0;
  g_macro_recording     = true;
}

//-----------------------------------------------------------------------------
void macro_stop(void)
{
  g_macro_recording = false;
}

//-----------------------------------------------------------------------------
void macro_key(int key, bool pressed)
{
  if (g_macro_recording && g_macro_size < MACRO_BUFFER_SIZE)
    g_macro_buffer[g_macro_size++] = (pressed << 8) | key;
}

//-----------------------------------------------------------------------------
static void macro_playback_start(uint16_t *buf, int size)
{
  g_macro_recording     = false;
  g_macro_playback_ptr  = buf;
  g_macro_playback_size = size;

  if (size)
    timer_start(&g_macro_timer, MACRO_INTERVAL);
}

//-----------------------------------------------------------------------------
void macro_str(char *str)
{
  static const struct
  {
    uint8_t ch;
    uint8_t key;
    bool    shift;
  } c_key_map[] =
  {
    { ' ',  USB_HID_KEY_SPACE, false },
    { '\n', USB_HID_KEY_ENTER, false },
    { '\t', USB_HID_KEY_TAB, false },
    { '!',  USB_HID_KEY_1, true },
    { '@',  USB_HID_KEY_2, true },
    { '#',  USB_HID_KEY_3, true },
    { '$',  USB_HID_KEY_4, true },
    { '%',  USB_HID_KEY_5, true },
    { '^',  USB_HID_KEY_6, true },
    { '&',  USB_HID_KEY_7, true },
    { '*',  USB_HID_KEY_8, true },
    { '(',  USB_HID_KEY_9, true },
    { ')',  USB_HID_KEY_0, true },
    { '-',  USB_HID_KEY_MINUS, false },
    { '_',  USB_HID_KEY_MINUS, true },
    { '=',  USB_HID_KEY_EQUAL, false },
    { '+',  USB_HID_KEY_EQUAL, true },
    { '[',  USB_HID_KEY_LEFT_BRACE, false },
    { '{',  USB_HID_KEY_LEFT_BRACE, true },
    { ']',  USB_HID_KEY_RIGHT_BRACE, false },
    { '}',  USB_HID_KEY_RIGHT_BRACE, true },
    { '\\', USB_HID_KEY_BACKSLASH, false },
    { '|',  USB_HID_KEY_BACKSLASH, true },
    { '`',  USB_HID_KEY_GRAVE, false },
    { '~',  USB_HID_KEY_GRAVE, true },
    { ';',  USB_HID_KEY_SEMICOLON, false },
    { ':',  USB_HID_KEY_SEMICOLON, true },
    { '\'', USB_HID_KEY_APOSTROPHE, false },
    { '"',  USB_HID_KEY_APOSTROPHE, true },
    { ',',  USB_HID_KEY_COMMA, false },
    { '<',  USB_HID_KEY_COMMA, true },
    { '.',  USB_HID_KEY_DOT, false },
    { '>',  USB_HID_KEY_DOT, true },
    { '/',  USB_HID_KEY_SLASH, false },
    { '?',  USB_HID_KEY_SLASH, true },
    { 0, 0, 0 },
  };
  bool shift_state = false;
  int size = 0;

  for (int i = 0; str[i]; i++)
  {
    int key    = USB_HID_KEY_NONE;
    bool shift = false;
    int v      = str[i];

    if ('a' <= v && v <= 'z')
    {
      key = USB_HID_KEY_A + (v-'a');
    }
    else if ('A' <= v && v <= 'Z')
    {
      key   = USB_HID_KEY_A + (v-'A');
      shift = true;
    }
    else if ('0' <= v && v <= '9')
    {
      key = ('0' == v) ? USB_HID_KEY_0 : USB_HID_KEY_1 + (v-'0'-1);
    }
    else
    {
      for (int j = 0; c_key_map[j].ch; j++)
      {
        if (c_key_map[j].ch == v)
        {
          key   = c_key_map[j].key;
          shift = c_key_map[j].shift;
          break;
        }
      }
    }

    if (USB_HID_KEY_NONE == key)
      continue;

    if (shift != shift_state)
    {
      g_macro_int_buffer[size++] = (shift << 8) | SCAN_KEY_LEFT_SHIFT;
      shift_state = shift;
    }

    g_macro_int_buffer[size++] = (1 << 8) | key;
    g_macro_int_buffer[size++] = key;

    if (size >= MACRO_INT_BUFFER_SIZE)
      break;
  }

  if (shift_state)
    g_macro_int_buffer[size++] = SCAN_KEY_LEFT_SHIFT;

  macro_playback_start(g_macro_int_buffer, size);
}

//-----------------------------------------------------------------------------
void macro_playback(void)
{
  macro_playback_start(g_macro_buffer, g_macro_size);
}

//-----------------------------------------------------------------------------
void macro_task(void)
{
  if (NULL == g_macro_playback_ptr || 0 == g_macro_playback_size)
    return;

  if (!timer_expired(&g_macro_timer, false))
    return;

  int v = g_macro_playback_ptr[0];

  logic_sim_key(v & 0xff, v >> 8);

  g_macro_playback_ptr++;
  g_macro_playback_size--;

  if (g_macro_playback_size)
    timer_start(&g_macro_timer, MACRO_INTERVAL);
}

