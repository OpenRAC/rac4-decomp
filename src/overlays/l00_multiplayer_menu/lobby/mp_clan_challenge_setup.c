/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/lobby/mp_clan_challenge_setup.c, with the US names. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CD5F0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
typedef struct {
    s32 count;
    s32 f4;
    u32 items;
} L_006CD5F0;
typedef struct {
    u8 padding_0[0x4F8];
    u8 is_set_up;
    u8 padding_4F9[0x7];
    u8 f500;
    u8 padding_501[0xB];
    s32 capacity;
    L_006CD5F0 first_queue;
    L_006CD5F0 second_queue;
    s32 pool;
    u32 buffer;
} Type1;
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the clan challenge list once: stores the capacity, carves the entry pool (452-byte
   entries) and two pointer queues of that capacity out of the given buffer, and marks the list
   enabled. */
void mp_clan_challenge_setup(Type1 *clan, u32 buffer, s32 unused, s32 capacity) {
    u32 buf;
    u32 r;
    u32 align;
    L_006CD5F0 *a;
    L_006CD5F0 *b;
    if (clan->is_set_up == 0) {
        clan->f500 = 0;
        clan->capacity = capacity;
        clan->is_set_up = 1;
        buf = buffer;
        r = block_pool_bytes_needed(buffer, capacity * 2, 452, 4);
        clan->pool = block_pool_create(buf, r, 452, 4);
        buf += r;
        align = 4;
        buf = (buf % align) ? buf + (align - buf % align) : buf;
        clan->buffer = buf;
        libc_memset((void *)buf, 0, clan->capacity * 8);
        a = &clan->first_queue;
        b = &clan->second_queue;
        a->count = 0;
        a->items = clan->buffer;
        a->f4 = 0;
        b->count = 0;
        b->items = clan->capacity * 4 + clan->buffer;
        b->f4 = 0;
    }
}
