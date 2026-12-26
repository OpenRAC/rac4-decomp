#include "common.h"
#include "names/levels.h"

extern s32 block_pool_bytes_needed(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

static inline u32 align(u32 x, u32 a) {
    u32 hi = x % a;
    if (hi != 0) {
        x += a - hi;
    }
    return x;
}

// Aligns base + 0x50 up to 4, reserves an allocation of capacity * 2 bytes, aligns again and returns the offset past capacity * 8 bytes.
s32 mp_game_list_bytes(s32 base, s32 capacity) {
    u32 end;

    end = align(base + 0x50, 4);
    end += block_pool_bytes_needed(end, capacity * 2, 0x1A4, 4);
    end = align(end, 4);
    end += capacity * 8;
    return end - base;
}
