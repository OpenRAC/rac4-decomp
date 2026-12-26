#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CD5F0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
} PageQueue;
typedef struct {
    u8 is_set_up;
    u8 pad1[7];
    u8 f8;
    u8 pad9[0x1B];
    s32 capacity;
    PageQueue f28;
    PageQueue f34;
    s32 record_pool;
    u32 f44;
} BuddyList;
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the buddy pool in the buffer once, and splits the pointer array into two empty pages. */
void mp_buddies_setup(BuddyList *buddies, u32 base, s32 unused, s32 capacity) {
    u32 buf;
    u32 r;
    u32 align;
    PageQueue *a;
    PageQueue *b;
    if (buddies->is_set_up == 0) {
        buddies->f8 = 0;
        buddies->capacity = capacity;
        buddies->is_set_up = 1;
        buf = base;
        r = block_pool_bytes_needed(base, capacity * 2, 0xD0, 4);
        buddies->record_pool = block_pool_create(buf, r, 0xD0, 4);
        buf += r;
        align = 4;
        buf = (buf % align) ? buf + (align - buf % align) : buf;
        buddies->f44 = buf;
        libc_memset((void *)buf, 0, buddies->capacity * 8);
        a = &buddies->f28;
        b = &buddies->f34;
        a->f0 = 0;
        a->f8 = buddies->f44;
        a->f4 = 0;
        b->f0 = 0;
        b->f8 = buddies->capacity * 4 + buddies->f44;
        b->f4 = 0;
    }
}
