#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *func_00595D00(void);
extern f32 func_L00_005BCEC8(f32, f32);
extern s32 moby_follow_path(void *, void *, f32, f32);
extern void *level_splines_short[];

/* Calls `moby_follow_path` with the spline numbered spline_index and the yaw from the object to
   the spline point the record is at; returns its result, or 0 when the index is -1. */
s32 moby_follow_spline_by_index(u8 *moby, s32 spline_index, f32 arg2) {
    s32 result;

    if (spline_index != -1) {
        u8 *spline = level_splines_short[spline_index];
        u8 *record = func_00595D00();
        vu0_q position = *(vu0_q *)(moby + 0x10);
        vu0_q point = *(vu0_q *)((record[0x10A] << 4) + (u32)spline + 0x10);
        result = moby_follow_path(moby, spline, arg2, func_L00_005BCEC8(vec_x(point) - vec_x(position), vec_y(point) - vec_y(position)));
    } else {
        result = 0;
    }
    return result;
}
