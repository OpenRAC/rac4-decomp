#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern void effect_pieces_randomize_motion(s32, s32 *, s32, s32, s32);

/* Records the frame count in a ribbon group, rebuilds each of its up to 32 ribbons and flags
   their first point so the plain ribbon draw skips it. A nonzero reset also restores the group
   scales. */
void ribbon_group_update(s32 arg0, s32 *group, s32 point_count, s32 arg3, s32 arg4, s32 reset)
{
    s32 i;
    s32 *points;
    group[0xA8 / 4] = game_frame_count;
    group[0xAC / 4] = 0;
    for (i = 0; i < 32 && group[i + 4] != 0; i++) {
        points = (s32 *)group[i + 4];
        effect_pieces_randomize_motion(arg0, points, point_count, arg3, arg4);
        *(u8 *)((u8 *)points + 0xB) = 1;
    }
    group[0xA4 / 4] = i;
    if (reset != 0) {
        *(f32 *)((u8 *)group + 0x90) = 1.0f;
        *(f32 *)((u8 *)group + 0x94) = 1.0f;
        group[0x98 / 4] = 0;
        group[0x9C / 4] = 0;
        *(f32 *)((u8 *)group + 0xA0) = 1.0f;
    }
}
