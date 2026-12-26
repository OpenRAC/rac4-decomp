#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 level_game_time[];

/* Returns 1 when the object is hidden, without collision or health, and more than its respawn
   delay has passed since the stored time. */
s32 node_vehicle_respawn_due(void *moby) {
    u8 *pvars;
    s32 result;
    s32 delay;
    s32 destroyed_time;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    result = 1;
    if ((((*(u64 *)((u8 *)moby + 0x30)) & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23)) || (*(s32 *)((u8 *)moby + 0x98) != 0)) {
        result = 0;
    }
    if (*(f32 *)(pvars + 0x50) > 0.0f) {
        result = 0;
    }
    delay = *(s32 *)(pvars + 0x23C);
    if (delay > 0) {
        destroyed_time = *(s32 *)(pvars + 0x240);
        if ((f32)destroyed_time > 0.0f) {
            if (delay >= level_game_time[0] - destroyed_time) {
                result = 0;
            }
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
