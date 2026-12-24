/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    u8 pad0[0x310];
    vu0_q f310;
    Point *f320;
    u8 pad324[0x30C];
    vu0_q f630;
} Target;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Target *fAC;
} Moby;

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The place the object's target is at: its own point (scaled by 1/1024) for kind 0x13, else one of two stored places. */
vu0_q func_L05_00462060(Moby *moby) {
    Target *target = moby->fAC;
    Point *point = target->f320;

    if (point != 0) {
        if (moby->f20 == 0x13) {
            return vu0_scale_xyz(join(vu0_load_xy(point->x, point->y), vu0_load_z(point->z)), vu0_const_x(0x3A800000));
        }
        return target->f310;
    }
    return target->f630;
}
