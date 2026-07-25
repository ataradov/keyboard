// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _DEBUG_H_
#define _DEBUG_H_

/*- Definitions -------------------------------------------------------------*/
//#define DEBUG_ENABLE

/*- Prototypes --------------------------------------------------------------*/
#ifdef DEBUG_ENABLE
void debug_init(void);
void debug_putc(char c);
void debug_puts(char *s);
void debug_puthex(uint32_t v, int size);
void debug_value(char *label, uint32_t v, int size);
#else
#define debug_init()                   do {} while (0)
#define debug_putc(c)                  do {} while (0)
#define debug_puts(s)                  do {} while (0)
#define debug_puthex(v, size)          do {} while (0)
#define debug_value(label, v, size)    do {} while (0)
#endif

#endif // _DEBUG_H_

