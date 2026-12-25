#include "common.h"

extern char D_001A5B40[];
extern s32 func_00126FD0(s32, void *);

/* Opens a DECI2 debug channel for a protocol number, handing over the handler, its argument and
   an uncached work buffer. Returns the kernel call result. */
s32 func_00127C70(s32 protocol, s32 option, s32 handler) {
    struct {
        s32 a;
        s32 b;
        s32 c;
        s32 d;
    } args;
    args.a = protocol & 0xFFFF;
    args.b = option;
    args.c = handler;
    args.d = (s32)&D_001A5B40 | 0x20000000;
    return func_00126FD0(1, &args);
}
