// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "samd11.h"
#include "backlight.h"
#include "hal_gpio.h"
#include "scan.h"

/*- Definitions -------------------------------------------------------------*/
HAL_GPIO_PIN(BL_PWM,   A, 5)
HAL_GPIO_PIN(BL_EN,    A, 4)
HAL_GPIO_PIN(BL_LEVEL, A, 2)

#define BL_PERIOD      48000

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
void backlight_init(void)
{
  HAL_GPIO_BL_PWM_out();
  HAL_GPIO_BL_PWM_pmuxen(PORT_PMUX_PMUXE_F_Val);

  PM->APBCMASK.reg |= PM_APBCMASK_TCC0;

  GCLK->CLKCTRL.reg = GCLK_CLKCTRL_ID(TCC0_GCLK_ID) |
      GCLK_CLKCTRL_CLKEN | GCLK_CLKCTRL_GEN(0);

  TCC0->CTRLA.reg =
      TCC_CTRLA_PRESCALER(TCC_CTRLA_PRESCALER_DIV1_Val) |
      TCC_CTRLA_PRESCSYNC(TCC_CTRLA_PRESCSYNC_PRESC_Val);
  TCC0->WAVE.reg  = TCC_WAVE_WAVEGEN(TCC_WAVE_WAVEGEN_NPWM_Val);
  TCC0->PER.reg   = BL_PERIOD;
  TCC0->CC[1].reg = BL_PERIOD / 2;
  TCC0->CTRLA.reg |= TCC_CTRLA_ENABLE;
}

//-----------------------------------------------------------------------------
void backlight_set_level(int level)
{
  if (level <= 0)
  {
    HAL_GPIO_BL_PWM_pmuxdis();
    HAL_GPIO_BL_PWM_clr();
  }
  else if (level >= BACKLIGHT_MAX_LEVEL)
  {
    HAL_GPIO_BL_PWM_pmuxdis();
    HAL_GPIO_BL_PWM_set();
  }
  else
  {
    HAL_GPIO_BL_PWM_pmuxen(PORT_PMUX_PMUXE_F_Val);

    TCC0->CTRLA.reg &= ~TCC_CTRLA_ENABLE;
    TCC0->COUNT.reg = 0;
    TCC0->CC[1].reg = (level * BL_PERIOD) / BACKLIGHT_MAX_LEVEL;
    TCC0->CTRLA.reg |= TCC_CTRLA_ENABLE;
  }
}

