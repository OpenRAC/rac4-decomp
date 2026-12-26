/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 offset;
    s32 rate;
} Scroll;

typedef struct {
    s32 path;
    u8 pad4[0x18 - 0x4];
    f32 drift_x;
    f32 drift_y;
    u8 pad20[0x24 - 0x20];
    f32 period;
    u8 pad28[0x2C - 0x28];
    f32 scale_x;
    f32 scale_y;
    f32 direction;
    u8 pad38[0x40 - 0x38];
    Scroll scroll[4];
    vu0_q center;
} Vars;

typedef struct {
    u8 pad0[0x30];
    u8 draw;
} Moby;

static __inline__ f32 length_xyz(vu0_q v, vu0_q weight) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_scheduled_xyz(vu0_mul(v, v), weight), saved));
}

extern vu0_q *level_splines[];
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_00474368(Moby *, s32, s32);

/* Sets up a layered water volume: converts its scroll periods to per-frame rates and puts a
   bounding sphere round the points of its path. */
void water_volume_init(Moby *moby, Vars *vars) {
    vu0_q ones;
    vu0_q low;
    vu0_q high;
    vu0_q extent;
    vu0_q *path;
    vu0_q *point;
    s32 left;
    s32 i;
    f32 radius;

    moby->draw = 0xFF;
    ones = vu0_ones();
    for (i = 0; i < 4; i++) {
        vars->scroll[i].offset = 0;
        vars->scroll[i].rate = 0;
    }
    if (vars->period != 0.0f) {
        if (vars->period < 0.0f) {
            vars->period = -vars->period;
            vars->direction = -1.0f;
        } else {
            vars->direction = 1.0f;
        }
        vars->period = 360.0f / vars->period * 60.0f;
        vars->scale_x = 1.0f / vars->scale_x;
        vars->scale_y = 1.0f / vars->scale_y;
    }
    if (vars->drift_x != 0.0f) {
        vars->drift_x = vars->drift_x * 0.020000001f;
    }
    if (vars->drift_y != 0.0f) {
        vars->drift_y = vars->drift_y * 0.020000001f;
    }
    path = level_splines[vars->path];
    low = path[1];
    high = low;
    left = 1;
    if (left < *(s32 *)path) {
        point = path + 1;
        left = *(s32 *)path - 1;
        do {
            __asm__("vmax.xyz %0, %0, %2\n\tvmini.xyz %1, %1, %2" : "+j"(high), "+j"(low) : "j"(point[1]));
            point++;
        } while (--left != 0);
    }
    vars->center = vector_lerp(low, high, 0.5f);
    extent = vu0_sub_xyz(high, low);
    radius = length_xyz(extent, ones) * 0.5f;
    vars->center = vu0_set_w(vars->center, vu0_w_float(radius));
    func_00474368(moby, 1, -1);
}
