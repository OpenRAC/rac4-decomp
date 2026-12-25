#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006D65D0 (src/levels/39_multiplayer_menu/L39_006D4ED8.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void libc_memset(s32 *, s32, s32);
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} PriorityQueue;
/* On first use lays out the ladder's block pool and two queues in the given buffer for the given
   capacity. */
void mp_ladder_setup(s32 ladder, s32 buffer, s32 arg2, s32 capacity) {
    u8 *s = (u8 *)ladder;
    u32 r;
    u32 m;
    u32 rem;
    u32 a;
    s32 n;
    PriorityQueue *p;
    PriorityQueue *q;
    if (*s == 0) {
        r = buffer;
        s[8] = 0;
        *(s32 *)(s + 0x64) = capacity;
        *s = 1;
        n = block_pool_bytes_needed(r, capacity * 2, 0x1D8, 4);
        *(s32 *)(s + 0x80) = block_pool_create(r, n, 0x1D8, 4);
        r += n;
        m = 4;
        rem = r % m;
        a = r;
        if (rem != 0) {
            a = r + (m - rem);
        }
        r = a;
        *(s32 *)(s + 0x84) = r;
        libc_memset((s32 *)r, 0, *(s32 *)(s + 0x64) * 8);
        p = (PriorityQueue *)(s + 0x68);
        p->compare = 0;
        p->entries = *(s32 *)(s + 0x84);
        p->count = 0;
        q = (PriorityQueue *)(s + 0x74);
        q->compare = 0;
        q->entries = *(s32 *)(s + 0x64) * 4 + *(s32 *)(s + 0x84);
        q->count = 0;
    }
}
void mp_ladder_setup(s32, s32, s32, s32);
