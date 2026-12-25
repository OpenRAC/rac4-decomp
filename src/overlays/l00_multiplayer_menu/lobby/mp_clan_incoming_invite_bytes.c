#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CE3F0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
/* Returns the bytes needed for the incoming clan invite pool (0x118-byte records, twice the
   capacity) and two pages of pointers, including alignment from base. */
s32 mp_clan_incoming_invite_bytes(u32 base, s32 capacity) {
    u32 r = base;
    u32 m;
    u32 rem;
    u32 a;
    r += block_pool_bytes_needed(r, capacity * 2, 0x118, 4);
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
