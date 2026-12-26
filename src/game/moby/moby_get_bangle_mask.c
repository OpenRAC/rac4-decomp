#include "common.h"
#include "vu0.h"
#include "names/game.h"
/* Outputs the halfword of a class table entry chosen by the class byte at +0x2C, and the bit
   index of twice that value; both 0 when the byte is 0. */
void moby_get_bangle_mask(u8 *moby, s32 *value, s32 *shift) {
    u8 *t = *(u8 **)(moby + 0x24);
    s32 n = t[0x2C];
    if (n != 0) {
        s32 h = *(s16 *)(t + (n << 4) + 2);
        *value = h;
        *shift = 30 - plzcw_asm(h << 1);
    } else {
        *value = 0;
        *shift = 0;
    }
}
