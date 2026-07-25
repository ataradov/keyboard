// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "samd11.h"
#include "hal_gpio.h"
#include "debug.h"

#ifdef DEBUG_ENABLE

/*- Definitions -------------------------------------------------------------*/
HAL_GPIO_PIN(DBG_TX,   A, 8)

#define DEBUG_BAUD     115200

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
void debug_init(void)
{
  uint64_t br = (uint64_t)65536 * (F_CPU - 16 * DEBUG_BAUD) / F_CPU;

  HAL_GPIO_DBG_TX_out();
  HAL_GPIO_DBG_TX_pmuxen(PORT_PMUX_PMUXE_C_Val);

  PM->APBCMASK.reg |= PM_APBCMASK_SERCOM1;

  GCLK->CLKCTRL.reg = GCLK_CLKCTRL_ID(SERCOM1_GCLK_ID_CORE) |
      GCLK_CLKCTRL_CLKEN | GCLK_CLKCTRL_GEN(0);

  SERCOM1->USART.CTRLA.reg = SERCOM_USART_CTRLA_DORD | SERCOM_USART_CTRLA_MODE_USART_INT_CLK |
      SERCOM_USART_CTRLA_TXPO(1/*PAD2*/);
  SERCOM1->USART.CTRLB.reg = SERCOM_USART_CTRLB_TXEN | SERCOM_USART_CTRLB_CHSIZE(0/*8 bits*/);
  SERCOM1->USART.BAUD.reg = (uint16_t)br+1;
  SERCOM1->USART.CTRLA.reg |= SERCOM_USART_CTRLA_ENABLE;
}

//-----------------------------------------------------------------------------
void debug_putc(char c)
{
  while (!(SERCOM1->USART.INTFLAG.reg & SERCOM_USART_INTFLAG_DRE));
  SERCOM1->USART.DATA.reg = c;
}

//-----------------------------------------------------------------------------
void debug_puts(char *s)
{
  while (*s)
    debug_putc(*s++);
}

//-----------------------------------------------------------------------------
void debug_puthex(uint32_t v, int size)
{
  static const char hex[] = "0123456789abcdef";

  for (int i = 0; i < size; i++)
  {
    int offs = ((size - 1) - i) * 4;
    debug_putc(hex[(v >> offs) & 0xf]);
  }
}

//-----------------------------------------------------------------------------
void debug_value(char *label, uint32_t v, int size)
{
  debug_puts(label);

  if (size > 0)
  {
    debug_puts(": 0x");
    debug_puthex(v, size);
  }

  debug_puts("\r\n");
}

#endif // DEBUG_ENABLE

