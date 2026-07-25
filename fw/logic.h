// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _LOGIC_H_
#define _LOGIC_H_

/*- Prototypes --------------------------------------------------------------*/
void logic_init(void);
void logic_key(int key, bool pressed);
void logic_sim_key(int key, bool pressed);
void logic_task(void);

#endif // _LOGIC_H_

