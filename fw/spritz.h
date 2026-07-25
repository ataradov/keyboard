// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2017-2016, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _SPRITZ_H_
#define _SPRITZ_H_

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

/*- Definitions -------------------------------------------------------------*/
#define SPRITZ_N   256

/*- Types -------------------------------------------------------------------*/
typedef struct
{
  uint8_t  s[SPRITZ_N];
  uint8_t  i;
  uint8_t  j;
  uint8_t  k;
  uint8_t  z;
  uint8_t  a;
  uint8_t  w;
} spritz_state_t;

/*- Prototypes --------------------------------------------------------------*/
void spritz_initialize_state(spritz_state_t *state);
void spritz_absorb(spritz_state_t *state, uint8_t *data, uint32_t size);
void spritz_absorb_byte(spritz_state_t *state, int b);
void spritz_absorb_nibble(spritz_state_t *state, int x);
void spritz_absorb_stop(spritz_state_t *state);
void spritz_squeeze(spritz_state_t *state, uint8_t *data, uint32_t size);
uint8_t spritz_drip(spritz_state_t *state);

#endif // _SPRITZ_H_

