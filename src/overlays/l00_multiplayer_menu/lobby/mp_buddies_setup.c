#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CD5F0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
} L_006CD5F0;
typedef struct {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9[0x1B];
    s32 f24;
    L_006CD5F0 f28;
    L_006CD5F0 f34;
    s32 f40;
    u32 f44;
} Type1;
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the buddy pool in the buffer once, and splits the pointer array into two empty pages. */
void mp_buddies_setup(Type1 *buddies, u32 base, s32 unused, s32 capacity) {
    u32 buf;
    u32 r;
    u32 align;
    L_006CD5F0 *a;
    L_006CD5F0 *b;
    if (buddies->f0 == 0) {
        buddies->f8 = 0;
        buddies->f24 = capacity;
        buddies->f0 = 1;
        buf = base;
        r = block_pool_bytes_needed(base, capacity * 2, 0xD0, 4);
        buddies->f40 = block_pool_create(buf, r, 0xD0, 4);
        buf += r;
        align = 4;
        buf = (buf % align) ? buf + (align - buf % align) : buf;
        buddies->f44 = buf;
        libc_memset((void *)buf, 0, buddies->f24 * 8);
        a = &buddies->f28;
        b = &buddies->f34;
        a->f0 = 0;
        a->f8 = buddies->f44;
        a->f4 = 0;
        b->f0 = 0;
        b->f8 = buddies->f24 * 4 + buddies->f44;
        b->f4 = 0;
    }
}
