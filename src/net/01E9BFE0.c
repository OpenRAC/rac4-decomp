/* cflags: @ee296 -O2 -G0 -falign-loops=5 -fno-strength-reduce */
#include "common.h"

extern s32 func_00155E10(void *a0, u32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
s32 func_01E9BFE0(void *a0, s32 a1, s32 a2, s32 a3)
{
    s32 r;
    s32 i;
    s32 end;
    if (a1 < 0x100) return -0x21F;
    if (a1 != ((a1 + 0x3F) & ~0x3F)) return -0x21F;
    goto call;
retry:
    end = -1;
    i = 0xFFFF;
    do { i -= 4; } while (i != end);
call:
    r = func_00155E10(a0, 0x80001201, 0, a1, a2, a3);
    if (r >= 0) {
        if (*(s32 *)((u8 *)a0 + 0x24) == 0) goto retry;
        return 0;
    }
    return -0x21C;
}
