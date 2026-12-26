#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern char deci2_work_buffer[];
extern s32 deci2_call(s32, void *);

/* Opens a DECI2 debug channel for a protocol number, handing over the handler, its argument and
   an uncached work buffer. Returns the kernel call result. */
s32 sce_deci2_open(s32 protocol, s32 option, s32 handler) {
    struct {
        s32 a;
        s32 b;
        s32 c;
        s32 d;
    } args;
    args.a = protocol & 0xFFFF;
    args.b = option;
    args.c = handler;
    args.d = (s32)&deci2_work_buffer | 0x20000000;
    return deci2_call(1, &args);
}
