#include "common.h"
#include "names/pal/levels.h"
/* Ported from rac3-decomp's func_L39_006CD588 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed_pal(s32, s32, s32, s32);
/* Returns the bytes needed from the given address for two pages of channel records: a pool of
   0x84-byte records plus, after 4-byte alignment, two pointer arrays. */
s32 mp_channel_list_bytes(u32 base, s32 capacity) {
    u32 r = base;
    u32 m;
    u32 rem;
    u32 a;
    r += block_pool_bytes_needed_pal(r, capacity * 2, 132, 4);
    m = 4;
    rem = r % m;
    a = r;
    if (rem != 0) {
        a = r + (m - rem);
    }
    r = a;
    r += capacity * 8;
    return r - base;
}
extern s32 block_pool_bytes_needed_pal(s32, s32, s32, s32);
