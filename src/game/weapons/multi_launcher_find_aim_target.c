#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void *target_find_aim(vu0_q, vu0_q, f32, f32, f32, s32 *, void *, s32, void *, f32, f32, s32, s32 *, s16, s16, s16, s32);
extern s32 multi_launcher_aim_origin;
extern s32 multi_launcher_aim_search_frame;
extern s32 D_002210F0;
extern s32 game_frame_count;
extern u8 multi_launcher_aim_targets[];
extern s32 D_0021E918;
s32 multi_launcher_aim_class_list = 0x23F7;

/* Aims a search from the given point along the given direction and keeps the point and the time for later. */
void multi_launcher_find_aim_target(vu0_q from, vu0_q aim) {
    *(vu0_q *)&multi_launcher_aim_origin = from;
    multi_launcher_aim_search_frame = game_frame_count;
    D_0021E918 = 0;
    target_find_aim(from, aim, 4.712389f, 1.3962634f, 70.0f, &D_002210F0, multi_launcher_aim_targets, 0x1E, 0, 1.3962634f, 1.2217305f, 1, &multi_launcher_aim_class_list, 1, -1, 0, 0);
}
