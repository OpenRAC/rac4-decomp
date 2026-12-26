#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
/* Ported from rac3-decomp's func_L39_006CD5F0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed_pal(s32, s32, s32, s32);
typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
} L_006CD5F0;
typedef struct {
    u8 padding_0[0x3D0];
    u8 f3D0;
    u8 padding_3D1[0x7];
    u8 f3D8;
    u8 padding_3D9[0xB];
    s32 f3E4;
    L_006CD5F0 f3E8;
    L_006CD5F0 f3F4;
    s32 f400;
    u32 f404;
} Type1;
extern s32 block_pool_bytes_needed_pal(s32, s32, s32, s32);
extern s32 block_pool_create_pal(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the clan member pool (0x1DC-byte records) in the buffer once, when the flag at 0x3D0
   is clear, and splits the pointer array into two empty pages. */
void mp_clan_member_setup(Type1 *s, u32 base, s32 unused, s32 n) {
    u32 buf;
    u32 r;
    u32 align;
    L_006CD5F0 *a;
    L_006CD5F0 *b;
    if (s->f3D0 == 0) {
        s->f3D8 = 0;
        s->f3E4 = n;
        s->f3D0 = 1;
        buf = base;
        r = block_pool_bytes_needed_pal(base, n * 2, 476, 4);
        s->f400 = block_pool_create_pal(buf, r, 476, 4);
        buf += r;
        align = 4;
        buf = (buf % align) ? buf + (align - buf % align) : buf;
        s->f404 = buf;
        libc_memset((void *)buf, 0, s->f3E4 * 8);
        a = &s->f3E8;
        b = &s->f3F4;
        a->f0 = 0;
        a->f8 = s->f404;
        a->f4 = 0;
        b->f0 = 0;
        b->f8 = s->f3E4 * 4 + s->f404;
        b->f4 = 0;
    }
}
