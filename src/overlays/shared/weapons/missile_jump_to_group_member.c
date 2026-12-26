/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    s16 n;
} Frames;

typedef struct {
    f32 speed;
    u8 pad4[0xC];
    s16 flight_frames;
    u8 pad12[0x2A];
    s32 f3C;
    Moby *jump_target;
    f32 jump_progress;
    f32 jump_step;
    u8 pad4C[0x54];
    vu0_q velocity;
} MissileVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 group_index;
    u8 pad22[0x8A];
    MissileVars *vars;
    u8 padB0[0x50];
};

extern s16 *moby_group_lists[];
extern Moby *moby_array;
extern s32 moby_group_last_index;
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
s32 missile_jump_to_group_member(Moby *moby, MissileVars *vars) {
    vu0_q heading;
    s16 *group;
    Moby *other;

    if (vars->jump_target != 0) {
        return 0;
    }
    if (vars->jump_progress > 0.0f) {
        return 0;
    }
    if (moby->group_index == 0xFF) {
        return 0;
    }
    heading = unit_of(vars->velocity);
    group = moby_group_lists[moby->group_index];
    for (; moby->group_index != 0xFF && moby_group_last_index >= moby->group_index && group != 0 && (group[-1] >= 0 || group == moby_group_lists[moby->group_index]); group++) {
        MissileVars *theirs;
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
        switch (other->state) {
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
        vars->jump_target = other;
        vars->f3C = 0;
        vars->flight_frames = sqrt_asm(distance) / vars->speed;
        in_range(&vars->flight_frames);
        vars->jump_progress = vars->jump_step = 1.0f / vars->flight_frames;
        theirs->flight_frames = 60;
        theirs->jump_progress += 1.0f;
        moby_set_state(moby, 6, -1);
        return 1;
    }
    return 0;
}
