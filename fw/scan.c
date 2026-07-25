// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "samd11.h"
#include "hal_gpio.h"
#include "usb_hid.h"
#include "debug.h"
#include "logic.h"
#include "scan.h"

/*- Definitions -------------------------------------------------------------*/
HAL_GPIO_PIN(SDA, A, 14)
HAL_GPIO_PIN(SCL, A, 15)

#define SCAN_COUNT           6
#define SCAN_SIZE            16

#define SCAN_I2C_ADDR        0x40

#define SCAN_REG_IN          0
#define SCAN_REG_OUT         2
#define SCAN_REG_POL         4
#define SCAN_REG_CONF        6

#define SCAN_AUX_INDEX       1
#define SCAN_AUX1_POS        9
#define SCAN_AUX2_POS        11

#define SCAN_CAPS_INDEX      2
#define SCAN_CAPS_POS        6

#define SCAN_DEBOUNCE_LOOPS  5

#define I2C_TRANSFER_WRITE   0
#define I2C_TRANSFER_READ    1

/*- Constants ---------------------------------------------------------------*/
static const uint16_t c_scan_conf[SCAN_COUNT] = { 0xffff, 0xf5ff, 0xffbf, 0xffff, 0xffff, 0xffff };

static const uint8_t c_scan_map[SCAN_SIZE * SCAN_COUNT] =
{
  USB_HID_KEY_3, USB_HID_KEY_2, USB_HID_KEY_1, USB_HID_KEY_GRAVE,
  USB_HID_KEY_ESC, USB_HID_KEY_F1, USB_HID_KEY_F2, USB_HID_KEY_F3,
  USB_HID_KEY_F4, USB_HID_KEY_F5, USB_HID_KEY_F6, USB_HID_KEY_F7,
  USB_HID_KEY_7, USB_HID_KEY_6, USB_HID_KEY_5, USB_HID_KEY_4,

  USB_HID_KEY_MINUS, USB_HID_KEY_0, USB_HID_KEY_9, USB_HID_KEY_8,
  USB_HID_KEY_F8, USB_HID_KEY_F9, USB_HID_KEY_F10, USB_HID_KEY_F11,
  USB_HID_KEY_F12, USB_HID_KEY_NONE, SCAN_KEY_AUX_1, USB_HID_KEY_NONE,
  SCAN_KEY_AUX_2, USB_HID_KEY_BACKSPACE, USB_HID_KEY_NONE, USB_HID_KEY_EQUAL,

  USB_HID_KEY_Z, SCAN_KEY_LEFT_ALT, SCAN_KEY_LEFT_GUI, SCAN_KEY_LEFT_SHIFT,
  SCAN_KEY_LEFT_CTRL, USB_HID_KEY_CAPS_LOCK, USB_HID_KEY_NONE, USB_HID_KEY_TAB,
  USB_HID_KEY_Q, USB_HID_KEY_W, USB_HID_KEY_E, USB_HID_KEY_R,
  USB_HID_KEY_D, USB_HID_KEY_S, USB_HID_KEY_X, USB_HID_KEY_A,

  USB_HID_KEY_B, USB_HID_KEY_H, USB_HID_KEY_V, USB_HID_KEY_G,
  USB_HID_KEY_C, USB_HID_KEY_F, USB_HID_KEY_T, USB_HID_KEY_Y,
  USB_HID_KEY_U, USB_HID_KEY_I, USB_HID_KEY_K, USB_HID_KEY_COMMA,
  USB_HID_KEY_M, USB_HID_KEY_N, USB_HID_KEY_J, USB_HID_KEY_SPACE,

  USB_HID_KEY_SEMICOLON, USB_HID_KEY_SLASH, SCAN_KEY_RIGHT_GUI, USB_HID_KEY_DOT,
  SCAN_KEY_RIGHT_ALT, USB_HID_KEY_L, USB_HID_KEY_O, USB_HID_KEY_P,
  USB_HID_KEY_LEFT_BRACE, USB_HID_KEY_RIGHT_BRACE, USB_HID_KEY_BACKSLASH, USB_HID_KEY_ENTER,
  SCAN_KEY_RIGHT_SHIFT, SCAN_KEY_RIGHT_CTRL, SCAN_KEY_FN, USB_HID_KEY_APOSTROPHE,

  USB_HID_KEY_DELETE, USB_HID_KEY_END, USB_HID_KEY_INSERT, USB_HID_KEY_PRINT_SCREEN,
  USB_HID_KEY_HOME, USB_HID_KEY_SCROLL_LOCK, USB_HID_KEY_PAUSE, USB_HID_KEY_PAGE_UP,
  USB_HID_KEY_PAGE_DOWN, USB_HID_KEY_RIGHT, USB_HID_KEY_DOWN, USB_HID_KEY_LEFT,
  USB_HID_KEY_UP, USB_HID_KEY_NONE, USB_HID_KEY_NONE, USB_HID_KEY_NONE,
};

/*- Variables ---------------------------------------------------------------*/
static int g_scan_index;
static bool g_scan_led_caps;
static bool g_scan_led_aux1;
static bool g_scan_led_aux2;
static int g_scan_value[SCAN_COUNT];
static int g_scan_state[SCAN_COUNT];
static uint8_t g_scan_count[SCAN_SIZE * SCAN_COUNT];

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
static void i2c_init(void)
{
  PM->APBCMASK.reg |= PM_APBCMASK_SERCOM0;

  GCLK->CLKCTRL.reg = GCLK_CLKCTRL_ID(SERCOM0_GCLK_ID_CORE) |
      GCLK_CLKCTRL_CLKEN | GCLK_CLKCTRL_GEN(0);

  SERCOM0->I2CM.CTRLA.reg = SERCOM_I2CM_CTRLA_SWRST;
  while (SERCOM0->I2CM.CTRLA.reg & SERCOM_I2CM_CTRLA_SWRST);

  SERCOM0->I2CM.CTRLB.reg = SERCOM_I2CM_CTRLB_SMEN;
  while (SERCOM0->I2CM.SYNCBUSY.reg);

  // 100 kHz - 230, 400 kHz - 50, 500 kHz - 38, 600 kHz - 40
  SERCOM0->I2CM.BAUD.reg = SERCOM_I2CM_BAUD_BAUD(50);
  while (SERCOM0->I2CM.SYNCBUSY.reg);

  SERCOM0->I2CM.CTRLA.reg = SERCOM_I2CM_CTRLA_ENABLE |
      SERCOM_I2CM_CTRLA_MODE_I2C_MASTER |
      SERCOM_I2CM_CTRLA_SDAHOLD(3);
  while (SERCOM0->I2CM.SYNCBUSY.reg);

  SERCOM0->I2CM.STATUS.reg |= SERCOM_I2CM_STATUS_BUSSTATE(1);

  HAL_GPIO_SDA_pmuxen(PORT_PMUX_PMUXE_C_Val);
  HAL_GPIO_SCL_pmuxen(PORT_PMUX_PMUXE_C_Val);
}

//-----------------------------------------------------------------------------
static bool i2c_start(int addr)
{
  SERCOM0->I2CM.INTFLAG.reg = SERCOM_I2CM_INTFLAG_ERROR;

  SERCOM0->I2CM.ADDR.reg = addr;

  while (0 == (SERCOM0->I2CM.INTFLAG.reg & SERCOM_I2CM_INTFLAG_MB) &&
         0 == (SERCOM0->I2CM.INTFLAG.reg & SERCOM_I2CM_INTFLAG_SB));

  if (SERCOM0->I2CM.STATUS.reg & SERCOM_I2CM_STATUS_RXNACK ||
      SERCOM0->I2CM.INTFLAG.reg & SERCOM_I2CM_INTFLAG_ERROR)
  {
    SERCOM0->I2CM.CTRLB.reg |= SERCOM_I2CM_CTRLB_CMD(3);
    return false;
  }

  return true;
}

//-----------------------------------------------------------------------------
static void i2c_stop(void)
{
  if ((SERCOM0->I2CM.INTFLAG.reg & SERCOM_I2CM_INTFLAG_MB) ||
      (SERCOM0->I2CM.INTFLAG.reg & SERCOM_I2CM_INTFLAG_SB))
  {
    SERCOM0->I2CM.CTRLB.reg |= SERCOM_I2CM_CTRLB_CMD(3);
  }
}

//-----------------------------------------------------------------------------
static bool i2c_read_byte(uint8_t *byte, bool last)
{
  while (1)
  {
    int flags = SERCOM0->I2CM.INTFLAG.reg;

    if (flags & SERCOM_I2CM_INTFLAG_SB)
      break;

    if (flags & (SERCOM_I2CM_INTFLAG_MB | SERCOM_I2CM_INTFLAG_ERROR))
      return false;
  }

  if (last)
    SERCOM0->I2CM.CTRLB.reg |= SERCOM_I2CM_CTRLB_ACKACT | SERCOM_I2CM_CTRLB_CMD(3);
  else
    SERCOM0->I2CM.CTRLB.reg &= ~SERCOM_I2CM_CTRLB_ACKACT;

  *byte = SERCOM0->I2CM.DATA.reg;

  return true;
}

//-----------------------------------------------------------------------------
static bool i2c_write_byte(uint8_t byte)
{
  SERCOM0->I2CM.DATA.reg = byte;

  while (1)
  {
    int flags = SERCOM0->I2CM.INTFLAG.reg;

    if (flags & SERCOM_I2CM_INTFLAG_MB)
      break;

    if (flags & (SERCOM_I2CM_INTFLAG_SB | SERCOM_I2CM_INTFLAG_ERROR))
      return false;
  }

  if (SERCOM0->I2CM.STATUS.reg & SERCOM_I2CM_STATUS_RXNACK)
  {
    SERCOM0->I2CM.CTRLB.reg |= SERCOM_I2CM_CTRLB_CMD(3);
    return false;
  }

  return true;
}

//-----------------------------------------------------------------------------
static void scan_write_reg(int index, int reg, int value)
{
  i2c_start(SCAN_I2C_ADDR | (index << 1) | I2C_TRANSFER_WRITE);
  i2c_write_byte(reg);
  i2c_write_byte(value);
  i2c_write_byte(value >> 8);
  i2c_stop();
}

//-----------------------------------------------------------------------------
static int scan_read_reg(int index, int reg)
{
  uint8_t b0, b1;

  i2c_start(SCAN_I2C_ADDR | (index << 1) | I2C_TRANSFER_WRITE);
  i2c_write_byte(reg);

  i2c_start(SCAN_I2C_ADDR | (index << 1) | I2C_TRANSFER_READ);
  i2c_read_byte(&b0, false);
  i2c_read_byte(&b1, true);
  i2c_stop();

  return (b1 << 8) | b0;
}

//-----------------------------------------------------------------------------
void scan_init(void)
{
  i2c_init();

  for (int i = 0; i < SCAN_COUNT; i++)
  {
    scan_write_reg(i, SCAN_REG_POL,  0xffff);
    scan_write_reg(i, SCAN_REG_CONF, c_scan_conf[i]);
    scan_write_reg(i, SCAN_REG_OUT,  0);
  }
}

//-----------------------------------------------------------------------------
void scan_led(int led, bool value)
{
  if (SCAN_LED_CAPS_LOCK == led)
    g_scan_led_caps = value;
  else if (SCAN_LED_AUX_1 == led)
    g_scan_led_aux1 = value;
  else if (SCAN_LED_AUX_2 == led)
    g_scan_led_aux2 = value;

  scan_write_reg(SCAN_AUX_INDEX, SCAN_REG_OUT,
      (g_scan_led_aux1 << SCAN_AUX1_POS) | (g_scan_led_aux2 << SCAN_AUX2_POS));

  scan_write_reg(SCAN_CAPS_INDEX, SCAN_REG_OUT, (g_scan_led_caps << SCAN_CAPS_POS));
}

//-----------------------------------------------------------------------------
void scan_task(void)
{
  if ((SCAN_COUNT-1) == g_scan_index)
    g_scan_index = 0;
  else
    g_scan_index++;

  int value   = scan_read_reg(g_scan_index, SCAN_REG_IN) & c_scan_conf[g_scan_index];
  int changed = g_scan_value[g_scan_index] ^ value;
  int diff    = g_scan_state[g_scan_index] ^ value;
  int index   = g_scan_index * SCAN_SIZE;

  g_scan_value[g_scan_index] = value;

  for (int bit = 1; diff; bit <<= 1)
  {
    if (changed & bit)
      g_scan_count[index] = 0;
    else if (diff & bit)
      g_scan_count[index]++;

    if (SCAN_DEBOUNCE_LOOPS == g_scan_count[index])
    {
      if (value & bit)
      {
        g_scan_state[g_scan_index] |= bit;
        logic_key(c_scan_map[index], true);
      }
      else
      {
        g_scan_state[g_scan_index] &= ~bit;
        logic_key(c_scan_map[index], false);
      }

      g_scan_count[index] = 0;
    }

    index++;
    diff &= ~bit;
  }
}

