// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _TIMER_H_
#define _TIMER_H_

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

/*- Types -------------------------------------------------------------------*/
typedef struct
{
  uint32_t start;
  int32_t  timeout;
} Timer;

/*- Prototypes --------------------------------------------------------------*/
void timer_init(void);
void timer_tick(void);
void timer_start(Timer *timer, int timeout);
void timer_stop(Timer *timer);
void timer_restart(Timer *timer);
void timer_set_timeout(Timer *timer, int timeout);
bool timer_started(Timer *timer);
bool timer_expired(Timer *timer, bool restart);
int timer_elapsed(Timer *timer);
int timer_remaining(Timer *timer);

#endif // _TIMER_H_

