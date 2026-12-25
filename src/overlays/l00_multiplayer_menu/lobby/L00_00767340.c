/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/lobby/L00_0076C350.c, with the US names. */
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
    u8 padding_0[0x440];
    u8 f440;
    u8 padding_441[0x7];
    u8 f448;
    u8 padding_449[0xB];
    s32 f454;
    L_006CD5F0 f458;
    L_006CD5F0 f464;
    s32 f470;
    u32 f474;
} Type1;
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the sent clan invite pool (0x114-byte records) in the buffer once, when the flag at
   0x440 is clear, and splits the pointer array into two empty pages. */
void func_L00_00767340(Type1 *clan, u32 base, s32 unused, s32 capacity) {
    u32 buf;
    u32 r;
    u32 align;
    L_006CD5F0 *a;
    L_006CD5F0 *b;
    if (clan->f440 == 0) {
        clan->f448 = 0;
        clan->f454 = capacity;
        clan->f440 = 1;
        buf = base;
        r = block_pool_bytes_needed(base, capacity * 2, 276, 4);
        clan->f470 = block_pool_create(buf, r, 276, 4);
        buf += r;
        align = 4;
        buf = (buf % align) ? buf + (align - buf % align) : buf;
        clan->f474 = buf;
        libc_memset((void *)buf, 0, clan->f454 * 8);
        a = &clan->f458;
        b = &clan->f464;
        a->f0 = 0;
        a->f8 = clan->f474;
        a->f4 = 0;
        b->f0 = 0;
        b->f8 = clan->f454 * 4 + clan->f474;
        b->f4 = 0;
    }
}
