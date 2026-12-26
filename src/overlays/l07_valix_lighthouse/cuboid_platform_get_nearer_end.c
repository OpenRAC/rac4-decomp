/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad0[0xA0];
    Vec pos;
} Hero;

typedef struct {
    u8 pad0[0x30];
    Vec pos;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0x90];
    Vec origin;
    u8 padA0[0x10];
    s32 cuboid;
    u8 padB4[0x18];
    f32 height;
} Vars;

typedef struct {
    u8 pad0[0x10];
    Vec pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern Hero *first_hero;
extern Cuboid *level_cuboids;

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Says which of the two points the hero is nearer to, or 2 when the moby has no second one. */
s32 cuboid_platform_get_nearer_end(Moby *moby) {
    Vars *vars = moby->vars;
    f32 a;
    f32 b;

    if (vars->cuboid != -1) {
        a = length(vu0_sub_xyz(first_hero->pos.q, vars->origin.q));
        b = length(vu0_sub_xyz(first_hero->pos.q, level_cuboids[vars->cuboid].pos.q));
        if (b < a) {
            return 0;
        }
        return 1;
    }
    if (vars->height == 0.0f) {
        return 2;
    }
    a = fabs_asm(vu0_lane_z(first_hero->pos.q) - vu0_lane_z(moby->pos.q));
    b = fabs_asm(vu0_lane_z(first_hero->pos.q) - (vu0_lane_z(moby->pos.q) + vars->height));
    if (b < a) {
        return 0;
    }
    return 1;
}
