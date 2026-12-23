#include "common.h"
#include "vu0.h"
void func_0046C1D8(u8 *o, s32 *a, s32 *b) {
    u8 *t = *(u8 **)(o + 0x24);
    s32 n = t[0x2C];
    if (n != 0) {
        s32 h = *(s16 *)(t + (n << 4) + 2);
        *a = h;
        *b = 30 - plzcw_asm(h << 1);
    } else {
        *a = 0;
        *b = 0;
    }
}
