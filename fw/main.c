// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "samd11.h"
#include "hal_gpio.h"
#include "nvm_data.h"
#include "usb.h"
#include "scan.h"
#include "debug.h"
#include "timer.h"
#include "logic.h"
#include "mouse.h"
#include "macro.h"
#include "spritz.h"
#include "backlight.h"

/*- Definitions -------------------------------------------------------------*/
HAL_GPIO_PIN(BOOT, A, 31);

/*- Variables ---------------------------------------------------------------*/
static spritz_state_t g_spritz_state;
static bool g_configured;

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
static void sys_init(void)
{
  uint32_t coarse, fine;

  NVMCTRL->CTRLB.reg = NVMCTRL_CTRLB_RWS(1);

  SYSCTRL->INTFLAG.reg = SYSCTRL_INTFLAG_BOD33RDY | SYSCTRL_INTFLAG_BOD33DET |
      SYSCTRL_INTFLAG_DFLLRDY;

  coarse = NVM_READ_CAL(NVM_DFLL48M_COARSE_CAL);
  fine = NVM_READ_CAL(NVM_DFLL48M_FINE_CAL);

  SYSCTRL->DFLLCTRL.reg = 0; // See Errata 9905
  while (0 == (SYSCTRL->PCLKSR.reg & SYSCTRL_PCLKSR_DFLLRDY));

  SYSCTRL->DFLLMUL.reg = SYSCTRL_DFLLMUL_MUL(48000);
  SYSCTRL->DFLLVAL.reg = SYSCTRL_DFLLVAL_COARSE(coarse) | SYSCTRL_DFLLVAL_FINE(fine);

  SYSCTRL->DFLLCTRL.reg = SYSCTRL_DFLLCTRL_ENABLE | SYSCTRL_DFLLCTRL_USBCRM |
      SYSCTRL_DFLLCTRL_MODE | SYSCTRL_DFLLCTRL_CCDIS;

  while (0 == (SYSCTRL->PCLKSR.reg & SYSCTRL_PCLKSR_DFLLRDY));

  GCLK->GENCTRL.reg = GCLK_GENCTRL_ID(0) | GCLK_GENCTRL_SRC(GCLK_SOURCE_DFLL48M) |
      GCLK_GENCTRL_RUNSTDBY | GCLK_GENCTRL_GENEN;
  while (GCLK->STATUS.reg & GCLK_STATUS_SYNCBUSY);
}

//-----------------------------------------------------------------------------
static void adc_init(void)
{
  PM->APBCMASK.reg |= PM_APBCMASK_ADC;

  GCLK->CLKCTRL.reg = GCLK_CLKCTRL_ID(ADC_GCLK_ID) |
      GCLK_CLKCTRL_CLKEN | GCLK_CLKCTRL_GEN(0);

  ADC->REFCTRL.reg = ADC_REFCTRL_REFSEL_INTVCC1 | ADC_REFCTRL_REFCOMP;
  ADC->CTRLB.reg = ADC_CTRLB_RESSEL_12BIT | ADC_CTRLB_PRESCALER_DIV4 | ADC_CTRLB_FREERUN;
  ADC->AVGCTRL.reg = ADC_AVGCTRL_SAMPLENUM_1;
  ADC->INPUTCTRL.reg = ADC_INPUTCTRL_MUXPOS_SCALEDCOREVCC | ADC_INPUTCTRL_MUXNEG_GND |
      ADC_INPUTCTRL_GAIN_4X;
  ADC->CTRLA.reg = ADC_CTRLA_ENABLE;

  ADC->SWTRIG.reg = ADC_SWTRIG_START;
}

//-----------------------------------------------------------------------------
static void adc_task(void)
{
  if (ADC->INTFLAG.reg & ADC_INTFLAG_RESRDY)
  {
    int value = ADC->RESULT.reg;
    spritz_absorb_nibble(&g_spritz_state, value >> 1);
  }
}

//-----------------------------------------------------------------------------
int rand_8(void)
{
  return spritz_drip(&g_spritz_state);
}

//-----------------------------------------------------------------------------
uint32_t rand_32(void)
{
  uint32_t v;
  spritz_squeeze(&g_spritz_state, (uint8_t *)&v, sizeof(uint32_t));
  return v;
}

//-----------------------------------------------------------------------------
void run_bootloader(void)
{
  volatile uint32_t *ram = (volatile uint32_t *)HMCRAMC0_ADDR;

  ram[0] = 0x78656c41;
  ram[1] = 0x78656c41;
  ram[2] = 0x78656c41;
  ram[3] = 0x78656c41;

  NVIC_SystemReset();
}

//-----------------------------------------------------------------------------
static void systick_init(void)
{
  SysTick->LOAD = (F_CPU / 1000) - 1;
  SysTick->VAL  = 0;
  SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
}

//-----------------------------------------------------------------------------
static void systick_task(void)
{
  if (SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)
    timer_tick();
}

//-----------------------------------------------------------------------------
static void serial_number_init(void)
{
  uint32_t wuid[4];
  uint8_t *uid = (uint8_t *)wuid;
  uint32_t sn = 5381;

  wuid[0] = *(volatile uint32_t *)0x0080a00c;
  wuid[1] = *(volatile uint32_t *)0x0080a040;
  wuid[2] = *(volatile uint32_t *)0x0080a044;
  wuid[3] = *(volatile uint32_t *)0x0080a048;

  for (int i = 0; i < 16; i++)
    sn = ((sn << 5) + sn) ^ uid[i];

  for (int i = 0; i < 8; i++)
    usb_serial_number[i] = "0123456789ABCDEF"[(sn >> (i * 4)) & 0xf];

  usb_serial_number[8] = 0;
}

//-----------------------------------------------------------------------------
void usb_configuration_callback(int config)
{
  usb_hid_enable(true);
  g_configured = true;
  (void)config;
}

//-----------------------------------------------------------------------------
void usb_hid_leds_callback(int leds)
{
  scan_led(SCAN_LED_CAPS_LOCK, leds & USB_HID_LED_CAPS_LOCK);
}

//-----------------------------------------------------------------------------
int main(void)
{
  sys_init();
  adc_init();
  systick_init();
  serial_number_init();
  backlight_init();
  debug_init();
  timer_init();
  scan_init();
  usb_init();
  usb_hid_init();
  mouse_init();
  macro_init();
  logic_init();

  spritz_initialize_state(&g_spritz_state);

  HAL_GPIO_BOOT_in();
  HAL_GPIO_BOOT_pullup();

  while (1)
  {
    adc_task();
    usb_task();
    usb_hid_task();
    scan_task();
    logic_task();
    mouse_task();
    macro_task();
    systick_task();

    if (0 == HAL_GPIO_BOOT_read())
      NVIC_SystemReset();
  }

  return 0;
}

