// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _BACKLIGHT_H_
#define _BACKLIGHT_H_

/*- Definitions -------------------------------------------------------------*/
#define BACKLIGHT_MAX_LEVEL    128

/*- Prototypes --------------------------------------------------------------*/
void backlight_init(void);
void backlight_set_level(int level);

#endif // _BACKLIGHT_H_

