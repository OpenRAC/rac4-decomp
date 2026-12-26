#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
u8 *weather_controller_moby = 0;
extern s32 weather_opening_indices[];
extern u8 *level_areas;
extern u8 *level_cuboids;
extern void ribbon_strip_build_flat(s32, u128, u128, s32, s32, s32, s32, s32, s32 *, s32);
extern void ribbon_strip_build_cylinder(s32, u128, u128, s32, s32, s32, s32, s32, s32 *, s32);
/* Builds the ribbon points for opening index with the cylinder builder when the box's float at
   +0x3C is 0, else with the flat one; writes 0 to *out_count when the index is past the path's count. */
void weather_opening_build_ribbon(s32 index, u128 a1, u128 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 *out_count, s32 s8) {
    u8 *path;
    s32 idx;
    if (weather_controller_moby != 0) {
        idx = weather_opening_indices[index];
        path = level_areas + (*(s32 *)(*(u8 **)(weather_controller_moby + 0xAC) + 0x54) * 0x30 + 0x20);
        if (idx < *(s16 *)(path + 0x12)) {
            u8 *entry = level_cuboids;
            entry += (*(s32 **)(path + 0x20))[idx] * 128;
            if (*(f32 *)(entry + 0x3C) == 0.0f) {
                ribbon_strip_build_cylinder(index, a1, a2, a3, t0, t1, t2, t3, out_count, s8);
            } else {
                ribbon_strip_build_flat(index, a1, a2, a3, t0, t1, t2, t3, out_count, s8);
            }
        } else {
            *out_count = 0;
        }
    }
}
