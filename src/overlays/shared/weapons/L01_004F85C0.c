/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Moby Moby;

typedef struct {
    s16 n;
} Frames;

typedef struct {
    f32 f0;
    u8 pad4[0xC];
    s16 f10;
    u8 pad12[0x2A];
    s32 f3C;
    Moby *f40;
    f32 f44;
    f32 f48;
    u8 pad4C[0x54];
    vu0_q fA0;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 f21;
    u8 pad22[0x8A];
    Vars *vars;
    u8 padB0[0x50];
};

extern s16 *moby_group_lists[];
extern Moby *moby_array;
extern s32 D_00222D60;
extern void moby_set_state(Moby *, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* A number of frames kept from 2 to 45. */
static __inline__ void in_range(s16 *frames) {
    Frames most;

    most.n = *frames;
    if (most.n > 45) {
        most.n = 45;
    }
    if (most.n < 2) {
        most.n = 2;
    }
    *frames = most.n;
}

/* Looks through an object's group for one of its kind ahead of it that is near enough to jump to, and starts the jump. */
s32 func_L01_004F85C0(Moby *moby, Vars *vars) {
    vu0_q heading;
    s16 *group;
    Moby *other;

    if (vars->f40 != 0) {
        return 0;
    }
    if (vars->f44 > 0.0f) {
        return 0;
    }
    if (moby->f21 == 0xFF) {
        return 0;
    }
    heading = unit_of(vars->fA0);
    group = moby_group_lists[moby->f21];
    for (; moby->f21 != 0xFF && D_00222D60 >= moby->f21 && group != 0 && (group[-1] >= 0 || group == moby_group_lists[moby->f21]); group++) {
        Vars *theirs;
        vu0_q gap;
        f32 facing;
        f32 distance;
        f32 reach;

        other = &moby_array[*group & 0x7FFF];
        if (other == 0) {
            break;
        }
        if (other == moby) {
            continue;
        }
        switch (other->f20) {
        case 2:
        case 5:
        case 9:
            break;
        default:
            continue;
        }
        theirs = other->vars;
        if (vars->f3C != 0 && theirs->f3C != vars->f3C) {
            continue;
        }
        gap = vu0_sub_xyz(other->position, moby->position);
        facing = dot(unit_of(gap), heading);
        if (facing < 0.3f) {
            continue;
        }
        reach = facing * 8.0f + 4.0f;
        distance = dot(gap, gap);
        if (reach * reach < distance) {
            continue;
        }
        vars->f40 = other;
        vars->f3C = 0;
        vars->f10 = sqrt_asm(distance) / vars->f0;
        in_range(&vars->f10);
        vars->f44 = vars->f48 = 1.0f / vars->f10;
        theirs->f10 = 60;
        theirs->f44 += 1.0f;
        moby_set_state(moby, 6, -1);
        return 1;
    }
    return 0;
}
