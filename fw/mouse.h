// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026, Alex Taradov <alex@taradov.com>. All rights reserved.

#ifndef _MOUSE_H_
#define _MOUSE_H_

/*- Prototypes --------------------------------------------------------------*/
void mouse_init(void);
void mouse_stop(void);
bool mouse_handler(int key, bool pressed);
void mouse_task(void);

#endif // _MOUSE_H_

