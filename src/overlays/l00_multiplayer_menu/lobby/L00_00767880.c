/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/lobby/L00_0076C890.c, with the US names. */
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
    u8 padding_0[0x531];
    u8 f531;
    u8 padding_532[0x6];
    u8 f538;
    u8 padding_539[0xB];
    s32 f544;
    L_006CD5F0 f548;
    L_006CD5F0 f554;
    s32 f560;
    u32 f564;
} Type1;
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the clan challenge history list once: stores the capacity, carves the entry pool
   (40-byte entries) and two pointer queues out of the given buffer, and marks the list enabled. */
void func_L00_00767880(Type1 *clan, u32 buffer, s32 unused, s32 capacity) {
    u32 buf;
    u32 r;
    u32 align;
    L_006CD5F0 *a;
    L_006CD5F0 *b;
    if (clan->f531 == 0) {
        clan->f538 = 0;
        clan->f544 = capacity;
        clan->f531 = 1;
        buf = buffer;
        r = block_pool_bytes_needed(buffer, capacity * 2, 40, 4);
        clan->f560 = block_pool_create(buf, r, 40, 4);
        buf += r;
        align = 4;
        buf = (buf % align) ? buf + (align - buf % align) : buf;
        clan->f564 = buf;
        libc_memset((void *)buf, 0, clan->f544 * 8);
        a = &clan->f548;
        b = &clan->f554;
        a->f0 = 0;
        a->f8 = clan->f564;
        a->f4 = 0;
        b->f0 = 0;
        b->f8 = clan->f544 * 4 + clan->f564;
        b->f4 = 0;
    }
}
