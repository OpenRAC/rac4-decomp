#include "common.h"
#include "names/game.h"

/* Returns byte 0xA3C of entry i (0x44 bytes each) of base, with i clamped to 0..0x1F. */
u8 weapon_get_omega_mod(s32 base, s32 i)
{
    s32 off;

    if (i >= 0x20) {
        i = 0x1F;
        off = 0;
    }
    if (i < 0) {
        i = 0;
    }
    off = i * 0x44;
    return *(u8 *)(base + off + 0xA3C);
}
