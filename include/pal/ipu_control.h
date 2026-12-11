#ifndef PAL_IPU_CONTROL_H
#define PAL_IPU_CONTROL_H

#include "common.h"

extern void func_0013EAE0(void *);

/* Read IPU_CTRL once before deciding whether to dispatch. */
#define PAL_IPU_CAN_DISPATCH() \
    ((*(volatile u32 *)0x10002010 & 0x80004000u) == 0x80000000u)

#endif
