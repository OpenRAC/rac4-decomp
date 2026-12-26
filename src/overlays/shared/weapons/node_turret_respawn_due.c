#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 level_game_time[];
/* Returns 1 when the turret is hidden, without collision or health, and more than its respawn
   delay has passed since the stored time. */
s32 node_turret_respawn_due(u8 *moby) {
    s32 result = 1;
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 delay, destroyed_time;
    if ((*(u64 *)(moby + 0x30) & 0x104100000000ULL) != 0x4100000000ULL || *(s32 *)(moby + 0x98) != 0) {
        result = 0;
    }
    if (*(f32 *)(pvars + 0x50) > 0.0f) {
        result = 0;
    }
    delay = *(s32 *)(pvars + 0x360);
    if (delay > 0) {
        destroyed_time = *(s32 *)(pvars + 0x364);
        if ((f32)destroyed_time > 0.0f) {
            if (delay >= level_game_time[0] - destroyed_time) result = 0;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
