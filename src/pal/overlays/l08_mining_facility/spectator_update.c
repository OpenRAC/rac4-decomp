/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x390];
    vu0_q forward;
} HeroBody;

typedef struct {
    u8 pad0[0x2EFC];
    HeroBody *body;
} Hero;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 drawn;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x54 - 0x36];
    u8 sequence;
    u8 sequenceFlags;
    u8 pad56[0xBE - 0x56];
    u8 entered;
    u8 padBF[0xC0 - 0xBF];
    vu0_q matrix[3];
} Moby;

f32 D_L08_00222170 = 2.0f;
f32 D_00222174 = 3.0f;
f32 D_00222178 = 4.0f;
s32 D_0022217C = 0x258;
f32 D_00222180 = 0.06981317f;
extern s32 *hero_count_ptr;
extern s32 game_frame_count[];
extern Hero *func_00511CC0(s32);
extern s32 func_00472E40(s32);
extern void func_00474148(Moby *, s32, f32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_00454208(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 func_00454328(f32, f32);

static __inline__ s32 enterState(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Hides the spectator unless a player faces it, then plays its idle, cheer and wave animations. */
void spectator_update(Moby *moby) {
    vu0_q dot[1];
    vu0_q centre;
    f32 wave_angle, heading;
    s32 watched = 0;
    s32 i;
    f32 threshold = 2.5f;

    for (i = 0; i < *hero_count_ptr; i++) {
        HeroBody *body = func_00511CC0(i)->body;
        vu0_q *rows = moby->matrix;
        dot[0] = vu0_reduce_scheduled_xyz(vu0_mul(body->forward, rows[1]), vu0_ones());
        if (vec_x(dot[0]) <= 0.0f) {
            watched = 1;
        }
    }
    if (!watched) {
        moby->drawn = 0;
        moby->flags |= 1;
        return;
    }
    moby->drawn = 1;
    moby->flags &= ~1;

    switch (moby->state) {
    case 1:
        if (enterState(moby)) {
            if (moby->sequence != func_00472E40(2)) {
                func_00474148(moby, func_00472E40(2), 0.0f, 8);
            }
        }
        if (D_00222178 < threshold && func_00472E40(60) == 0) {
            func_00474368(moby, 2, -1);
        } else if (threshold < D_L08_00222170 && func_00472E40(60) == 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (enterState(moby)) {
            if (moby->sequence != func_00472E40(2) + 2) {
                func_00474148(moby, func_00472E40(2) + 2, 0.0f, 8);
            }
        } else if (threshold < D_00222174 && func_00472E40(60) == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        wave_angle = (f32)(game_frame_count[0] % D_0022217C) * -6.2831855f / (f32)D_0022217C + 3.1415927f;
        centre = vu0_pack(vu0_pair_const(0x43FA0000, 0x44160000), vu0_pair_const(0x43FA0000, 0x3F800000));
        heading = func_00454208(vec_x(moby->position) - vec_x(centre), vec_y(moby->position) - vec_y(centre));
        if (angle_distance(heading, wave_angle) < D_00222180
            || angle_distance(heading, func_00454328(wave_angle, 3.1415927f)) < D_00222180) {
            if (moby->sequence != 4) {
                func_00474148(moby, 4, 0.0f, 8);
            }
        } else if (moby->sequenceFlags & 2) {
            if (moby->sequence != func_00472E40(2)) {
                func_00474148(moby, func_00472E40(2), 0.0f, 8);
            }
        }
        if (D_00222174 < threshold && func_00472E40(60) == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
}
