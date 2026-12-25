#include "common.h"
#include "names/levels.h"

extern s32 block_pool_bytes_needed(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Returns the number of bytes the city list needs past arg0 for the given capacity: header,
   block pool of 100-byte entries and a pointer array. */
s32 mp_cities_bytes(s32 base, s32 capacity) {
    u32 t;
    u32 b;
    u32 m;
    u32 rem;
    u32 a;

    m = 4;
    t = base + 0x28;
    rem = t % m;
    if (rem != 0) {
        t += m - rem;
    }
    b = t;
    b = b + block_pool_bytes_needed(b, capacity, 100, 4);
    rem = b % m;
    a = b;
    if (rem != 0) {
        a = b + (m - rem);
    }
    b = a + capacity * 4;
    return (s32)b - base;
}
