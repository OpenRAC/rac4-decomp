/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/lobby/L00_0076C5F0.c, with the US names. */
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
    u8 padding_0[0x4B8];
    u8 f4B8;
    u8 padding_4B9[0x7];
    u8 f4C0;
    u8 padding_4C1[0xB];
    s32 f4CC;
    L_006CD5F0 f4D0;
    L_006CD5F0 f4DC;
    s32 f4E8;
    u32 f4EC;
} Type1;
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the clan ladder pool (0x48-byte records) in the buffer once, when the flag at 0x4B8 is
   clear, and splits the pointer array into two empty pages. */
void func_L00_007675E0(Type1 *clan, u32 base, s32 unused, s32 capacity) {
    u32 buf;
    u32 r;
    u32 align;
    L_006CD5F0 *a;
    L_006CD5F0 *b;
    if (clan->f4B8 == 0) {
        clan->f4C0 = 0;
        clan->f4CC = capacity;
        clan->f4B8 = 1;
        buf = base;
        r = block_pool_bytes_needed(base, capacity * 2, 72, 4);
        clan->f4E8 = block_pool_create(buf, r, 72, 4);
        buf += r;
        align = 4;
        buf = (buf % align) ? buf + (align - buf % align) : buf;
        clan->f4EC = buf;
        libc_memset((void *)buf, 0, clan->f4CC * 8);
        a = &clan->f4D0;
        b = &clan->f4DC;
        a->f0 = 0;
        a->f8 = clan->f4EC;
        a->f4 = 0;
        b->f0 = 0;
        b->f8 = clan->f4CC * 4 + clan->f4EC;
        b->f4 = 0;
    }
}
