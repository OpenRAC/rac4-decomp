#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void net_set_ignore_list(s32 a, s32 b);
extern s32 block_pool_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 block_pool_bytes_needed(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* On first use lays out the ignore list's block pool, pointer arrays and two queues in the
   buffer at base, then calls `net_set_ignore_list`. */
void mp_ignore_setup(u8 *ignore, u32 base, s32 unused, s32 capacity) {
    u32 p;
    u32 q;
    u32 m;
    u32 al;
    s32 size;
    s32 end;
    u8 *a;
    u8 *b;
    if (ignore[0] == 0) {
        ignore[8] = 0;
        *(s32 *)(ignore + 0x2C) = capacity;
        ignore[0] = 1;
        p = base;
        size = block_pool_bytes_needed(p, capacity * 2, 0x48, 4);
        *(s32 *)(ignore + 0x48) = block_pool_create(p, size, 0x48, 4);
        p += size;
        al = 4;
        m = p % al;
        q = p;
        if (m != 0) {
            q = p + (al - m);
        }
        p = q;
        *(u32 *)(ignore + 0x18) = p;
        p = p + capacity * 4;
        m = p % al;
        q = p;
        if (m != 0) {
            q = p + (al - m);
        }
        p = q;
        *(u32 *)(ignore + 0x4C) = p;
        libc_memset((void *)p, 0, *(s32 *)(ignore + 0x2C) * 8);
        a = ignore + 0x30;
        *(s32 *)(ignore + 0x30) = 0;
        *(s32 *)(a + 8) = *(s32 *)(ignore + 0x4C);
        *(s32 *)(a + 4) = 0;
        b = ignore + 0x3C;
        *(s32 *)(ignore + 0x3C) = 0;
        end = *(s32 *)(ignore + 0x2C) * 4 + *(s32 *)(ignore + 0x4C);
        *(s32 *)(b + 4) = 0;
        *(s32 *)(b + 8) = end;
    }
    net_set_ignore_list((s32)(ignore + 0x14), *(s32 *)(ignore + 0x18));
}
