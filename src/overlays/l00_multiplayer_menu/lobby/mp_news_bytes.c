#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006DD468 (src/levels/39_multiplayer_menu/L39_006DC228.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
/* Returns the bytes needed from the given address for two pages of news records (0x40C bytes
   each) plus their aligned pointer arrays. */
s32 mp_news_bytes(void *base, s32 capacity) {
    u32 end = (u32)base + block_pool_bytes_needed((s32)base, capacity * 2, 0x40C, 4);
    u32 aligned;
    {
        u32 x = end;
        u32 a = 4;
        u32 r = x % a;
        if (r != 0) {
            x += a - r;
        }
        aligned = x;
    }
    end = aligned + capacity * 8;
    return end - (u32)base;
}
