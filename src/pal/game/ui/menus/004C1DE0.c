#include "common.h"

typedef struct Ent {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 id;
    s32 done;
} Ent;

s32 func_004C1DE0(Ent *flags, s32 mode)
{
    if (flags->b0) return 30024;
    if (mode) return 30062;
    if (flags->b2) return 30022;
    if (flags->b1) return 30026;
    return 0;
}
