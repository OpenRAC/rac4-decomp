/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "common.h"
#include "vu0.h"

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

f32 D_002220C0 = 2.0f;
f32 D_002220C4 = 3.0f;
f32 D_002220C8 = 4.0f;
s32 D_002220CC = 0x258;
f32 D_002220D0 = 0.06981317f;
extern s32 *D_0021DDA4;
extern s32 D_0021DDB8[];
extern Hero *func_00510BE8(s32);
extern s32 func_00472560(s32);
extern void func_00473868(Moby *, s32, f32, s32);
extern void func_00473A88(Moby *, s32, s32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern f32 func_00453B10(f32, f32);

static __inline__ s32 enterState(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Hides the spectator unless a player faces it, then plays its idle, cheer and wave animations. */
void func_L08_004CF998(Moby *moby) {
    vu0_q dot[1];
    vu0_q centre;
    f32 wave_angle, heading;
    s32 watched = 0;
    s32 i;
    f32 threshold = 2.5f;

    for (i = 0; i < *D_0021DDA4; i++) {
        HeroBody *body = func_00510BE8(i)->body;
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
            if (moby->sequence != func_00472560(2)) {
                func_00473868(moby, func_00472560(2), 0.0f, 10);
            }
        }
        if (D_002220C8 < threshold && func_00472560(60) == 0) {
            func_00473A88(moby, 2, -1);
        } else if (threshold < D_002220C0 && func_00472560(60) == 0) {
            func_00473A88(moby, 3, -1);
        }
        break;
    case 2:
        if (enterState(moby)) {
            if (moby->sequence != func_00472560(2) + 2) {
                func_00473868(moby, func_00472560(2) + 2, 0.0f, 10);
            }
        } else if (threshold < D_002220C4 && func_00472560(60) == 0) {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 3:
        wave_angle = (f32)(D_0021DDB8[0] % D_002220CC) * -6.2831855f / (f32)D_002220CC + 3.1415927f;
        centre = vu0_pack(vu0_pair_const(0x43FA0000, 0x44160000), vu0_pair_const(0x43FA0000, 0x3F800000));
        heading = func_004539F0(vec_x(moby->position) - vec_x(centre), vec_y(moby->position) - vec_y(centre));
        if (func_00453BF8(heading, wave_angle) < D_002220D0
            || func_00453BF8(heading, func_00453B10(wave_angle, 3.1415927f)) < D_002220D0) {
            if (moby->sequence != 4) {
                func_00473868(moby, 4, 0.0f, 10);
            }
        } else if (moby->sequenceFlags & 2) {
            if (moby->sequence != func_00472560(2)) {
                func_00473868(moby, func_00472560(2), 0.0f, 10);
            }
        }
        if (D_002220C4 < threshold && func_00472560(60) == 0) {
            func_00473A88(moby, 1, -1);
        }
        break;
    }
}
