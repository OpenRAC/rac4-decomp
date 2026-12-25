/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Moby {
    vu0_q f0;
    vu0_q pos;
    u8 pad20[0x9C];
    s16 fBC;
} Moby;

typedef struct Data {
    vu0_q pos;
    s32 f10;
} Data;

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q fA0;
} Player;

typedef struct Hook {
    f32 *(*f0)(Moby *);
} Hook;

extern vu0_q camera_position[];
Data *func_0047BBD8(Moby *);
Player *local_hero_get(s32);
s32 text_id_remap(s32);
Hook *class_vtable_get(s32, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Whether the angle between two unit vectors is larger than a given one (the cosine comes from the program at 0xC78). */
static __inline__ s32 is_outside(vu0_q a, vu0_q b, f32 angle) {
    vu0_q saved[1];
    s32 acc, vf15;
    f32 facing;
    s32 outside = 1;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    facing = vu0_read_x(saved[0]);
    if (!(facing < vec_x(vu0_call_c78(angle, vf15, acc)))) {
        outside = 0;
    }
    return outside;
}

/* Whether an object lies outside the cone that the camera sees around a target, a quarter turn wide or as its class says. */
s32 func_L01_00569CB0(Moby *moby, Moby *target) {
    f32 angle = 1.5707964f;
    Data *data;
    vu0_q pos;
    Hook *hook;

    if (moby == 0) {
        return 0;
    }
    data = func_0047BBD8(moby);
    if (data == 0) {
        return 0;
    }
    if (target != 0) {
        pos = target->pos;
    } else {
        pos = *(data->f10 != 0 ? &data->pos : &local_hero_get(0)->fA0);
    }
    hook = class_vtable_get(text_id_remap(moby->fBC), 0xE, 0x1C);
    if (hook != 0 && hook->f0 != 0) {
        f32 *width = hook->f0(moby);

        if (width != 0) {
            angle = *width;
        }
    }
    {
        vu0_q a = unit_of(vu0_sub_xyz(pos, camera_position[0]));
        vu0_q b = unit_of(vu0_sub_xyz(moby->pos, camera_position[0]));

        return is_outside(a, b, angle);
    }
}
