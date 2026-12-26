#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 level_game_time_pal[];

// Decides whether object moby is moving toward its target and within range.
s32 node_turret_respawn_due(void *moby) {
    u8 *obj;
    s32 r;
    s32 n;
    s32 m;

    obj = *(u8 **)((u8 *)moby + 0xAC);
    r = 1;
    if ((((*(u64 *)((u8 *)moby + 0x30)) & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23)) || (*(s32 *)((u8 *)moby + 0x98) != 0)) {
        r = 0;
    }
    if (*(f32 *)(obj + 0x50) > 0.0f) {
        r = 0;
    }
    n = *(s32 *)(obj + 864);
    if (n > 0) {
        m = *(s32 *)(obj + 868);
        if ((f32)m > 0.0f) {
            if (n >= level_game_time_pal[0] - m) {
                r = 0;
            }
        } else {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}
