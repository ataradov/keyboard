// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

/*- Includes ----------------------------------------------------------------*/
#include "timer.h"

/*- Variables ---------------------------------------------------------------*/
static uint32_t g_timer_time;

/*- Implementations ---------------------------------------------------------*/

//-----------------------------------------------------------------------------
void timer_init(void)
{
}

//-----------------------------------------------------------------------------
void timer_tick(void)
{
  g_timer_time++;
}

//-----------------------------------------------------------------------------
void timer_start(Timer *timer, int timeout)
{
  timer->start   = g_timer_time;
  timer->timeout = timeout;
}

//-----------------------------------------------------------------------------
void timer_stop(Timer *timer)
{
  timer->timeout = 0;
}

//-----------------------------------------------------------------------------
void timer_restart(Timer *timer)
{
  timer->start = g_timer_time;
}

//-----------------------------------------------------------------------------
void timer_set_timeout(Timer *timer, int timeout)
{
  timer->timeout = timeout;
}

//-----------------------------------------------------------------------------
bool timer_started(Timer *timer)
{
  return (0 != timer->timeout);
}

//-----------------------------------------------------------------------------
bool timer_expired(Timer *timer, bool restart)
{
  if (0 == timer->timeout || timer_remaining(timer) > 0)
    return false;

  if (restart)
    timer->start = g_timer_time;
  else
    timer->timeout = 0;

  return true;
}

//-----------------------------------------------------------------------------
int timer_elapsed(Timer *timer)
{
  if (0 == timer->timeout)
    return 0;

  return g_timer_time - timer->start;
}

//-----------------------------------------------------------------------------
int timer_remaining(Timer *timer)
{
  if (0 == timer->timeout)
    return 0;

  int elapsed = g_timer_time - timer->start;
  int remaining = timer->timeout - elapsed;

  if (remaining < 0)
    return 0;

  return remaining;
}

