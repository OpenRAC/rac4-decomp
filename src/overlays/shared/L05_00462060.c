/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    u8 pad0[0x310];
    vu0_q f310;
    Point *point;
    u8 pad324[0x30C];
    vu0_q f630;
} TargetInfo;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    TargetInfo *vars;
} Moby;

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Returns the place the moby's target is at: the target's point scaled by 1/1024 when the moby's
   state is 0x13, its stored vector otherwise, or a second stored vector when it has no point. */
vu0_q func_L05_00462060(Moby *moby) {
    TargetInfo *target = moby->vars;
    Point *point = target->point;

    if (point != 0) {
        if (moby->state == 0x13) {
            return vu0_scale_xyz(join(vu0_load_xy(point->x, point->y), vu0_load_z(point->z)), vu0_const_x(0x3A800000));
        }
        return target->f310;
    }
    return target->f630;
}
