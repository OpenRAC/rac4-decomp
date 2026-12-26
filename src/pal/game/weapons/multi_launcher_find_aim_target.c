#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 target_find_aim(u128, u128, void *, void *, s32, s32 *,
                         f32, f32, f32, f32, f32, s32, void *, s32, s32, s32, s32);
extern u32 game_frame_count;
extern u32 multi_launcher_aim_origin;
extern s32 D_002211F0__pal;
extern u32 multi_launcher_aim_search_frame;
extern u8 multi_launcher_aim_targets[];
s32 D_0021E998 = 0;
u64 multi_launcher_aim_class_list = 0;

/* Store a position and the current value of `game_frame_count`, then call `target_find_aim` with fixed settings. */
s32 multi_launcher_find_aim_target(u128 pos, u128 dir)
{
    *(u128 *)&multi_launcher_aim_origin = pos;
    multi_launcher_aim_search_frame = game_frame_count;
    D_0021E998 = 0;
    return target_find_aim(pos, dir, &D_002211F0__pal, multi_launcher_aim_targets, 30, NULL,
                         4.712389f, 1.39626336f, 70.0f, 1.39626336f, 1.22173047f,
                         1, &multi_launcher_aim_class_list, 1, -1, 0, 0);
}
