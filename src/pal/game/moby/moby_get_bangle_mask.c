#include "vu0.h"
#include "names/pal/game.h"

/* Outputs the halfword of a class table entry chosen by the class byte at +0x2C, and the bit
   index of twice that value; both 0 when the byte is 0. */
void moby_get_bangle_mask(u8 *m, s32 *value, s32 *bits)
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
