#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CE7E0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
/* Returns how many bytes the clan challenge history list needs for the given capacity: a pool of
   twice as many 40-byte entries, plus two pointer queues. */
s32 mp_clan_history_bytes(u32 base, s32 capacity) {
    u32 r = base;
    u32 m;
    u32 rem;
    u32 a;
    r += block_pool_bytes_needed(r, capacity * 2, 0x28, 4);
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
