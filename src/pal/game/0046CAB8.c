#include "vu0.h"

void func_0046CAB8(u8 *m, s32 *value, s32 *bits)
{
    u8 *p = *(u8 **)(m + 0x24);
    s32 i = p[0x2C];
    if (i) {
        s32 offset = i << 4;
        s32 n = *(s16 *)(p + offset + 2);
        *value = n;
        *bits = 30 - plzcw_asm((u32)n << 1);
    } else {
        *value = 0;
        *bits = 0;
    }
}
