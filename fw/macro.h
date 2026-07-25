// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _MACRO_H_
#define _MACRO_H_

/*- Prototypes --------------------------------------------------------------*/
void macro_init(void);
void macro_start(void);
void macro_stop(void);
void macro_key(int key, bool pressed);
void macro_str(char *str);
void macro_playback(void);
void macro_task(void);

#endif // _MACRO_H_

