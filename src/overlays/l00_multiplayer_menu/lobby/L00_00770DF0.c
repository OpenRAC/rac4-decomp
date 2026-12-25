#include "common.h"
#include "names/levels.h"

extern s32 block_pool_bytes_needed(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* computes a size with three 4-byte-aligned sections */
s32 func_L00_00770DF0(u32 base, s32 capacity) {
    u32 p;
    u32 q;
    u32 m;
    u32 al;
    p = base + block_pool_bytes_needed(base, capacity * 2, 0x48, 4);
    al = 4;
    m = p % al;
    q = p;
    if (m != 0) {
        q = p + (al - m);
    }
    p = q + capacity * 4;
    m = p % al;
    q = p;
    if (m != 0) {
        q = p + (al - m);
    }
    p = q + capacity * 8;
    return p - base;
}
