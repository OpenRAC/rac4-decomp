#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006DD4D0 (src/levels/39_multiplayer_menu/L39_006DC228.c, GPL-3.0), the same code in both games. */

void libc_memset(void *, s32, s32);
s32 block_pool_bytes_needed(s32, s32, s32, s32);
typedef struct {
    u8 *f0;
    s32 f4;
    s32 f8;
} S_006DD4D0_Q;
typedef struct {
    char _p0[0x2F88];
    u8 b2F88;
    u8 b2F89;
    char _p2F8A[0x2F98 - 0x2F8A];
    s32 n;
    S_006DD4D0_Q q0;
    S_006DD4D0_Q q1;
    s32 f2FB4;
    s32 buf;
} S_006DD4D0;
s32 block_pool_create(s32, s32, s32, s32);
/* Sets up the news record pool and the visible and incoming pointer pages on first use. */
void mp_news_setup(s32 news, s32 base, s32 bytes, s32 capacity) {
    S_006DD4D0 *s = (S_006DD4D0 *)news;
    u32 cursor;
    s32 pool_bytes;
    S_006DD4D0_Q *visible;
    S_006DD4D0_Q *incoming;
    if (s->b2F88 == 0) {
        cursor = base;
        s->b2F89 = 0;
        s->n = capacity;
        s->b2F88 = 1;
        pool_bytes = block_pool_bytes_needed(cursor, capacity * 2, 0x40C, 4);
        s->f2FB4 = block_pool_create(cursor, pool_bytes, 0x40C, 4);
        cursor += pool_bytes;
        {
            u32 x = cursor;
            u32 m = 4;
            u32 r = x % m;
            if (r != 0) {
                x += m - r;
            }
            cursor = x;
        }
        s->buf = cursor;
        libc_memset((void *)cursor, 0, s->n * 8);
        visible = &s->q0;
        incoming = &s->q1;
        visible->f0 = 0;
        visible->f8 = s->buf;
        visible->f4 = 0;
        incoming->f0 = 0;
        incoming->f8 = s->n * 4 + s->buf;
        incoming->f4 = 0;
    }
}
