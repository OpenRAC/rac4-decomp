/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[0x266D - 0xB0];
    u8 f266D;
    u8 pad266E[0x31F0 - 0x266E];
};

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23[5];
    s32 f28;
    f32 f2C;
    s32 f30;
    f32 f34;
    u8 pad38[0x18];
    vu0_q f50;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
};

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x470 - 0x30];
} Slot;

extern s32 *hero_count_ptr;
extern Hero D_00339500[];
extern Slot cameras[];
extern s32 D_L01_00222B98;
extern s32 D_00223220;
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_00453CB8(vu0_q *, vu0_q *, vu0_q *);
extern s32 func_00453CE8(s32 *);
extern s32 func_00453D80(u8 *);
extern void func_0046C6B0(Moby *);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void func_L01_004CB058(Moby *);
extern void func_L01_004CB158(vu0_q, vu0_q);
extern void func_L01_004CB1B0(vu0_q);
extern void func_L01_004CB3C0(Moby *, vu0_q, vu0_q);
extern void func_L01_004CB640(Moby *, vu0_q *);
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);

/* A point moved along an axis. */
static __inline__ vu0_q along(vu0_q from, const vu0_q *axis, f32 far) {
    return vu0_add_xyz(from, vu0_scale_xyz(*axis, vu0_float_x(far)));
}

static __inline__ void copy(vu0_q *to, vu0_q from) {
    *to = from;
}

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q delta = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones()), saved));
}

/* Runs a blast: throws up dirt, leaves a scorched mark and shakes the near players' views, then hurts what is near while it fades. */
void func_L01_004CBBE0(Moby *moby) {
    Vars *vars = moby->fAC;
    Hero *hero;
    s32 i;

    switch (moby->f20) {
    case 0:
        moby->f20 = 1;
        vars->f28 = 17;
        vars->f2C = 0.8000001f;
        vars->f30 = 0x7F;
        vars->f22 = 33;
        if (vars->f20 != 0) {
            vu0_q *axes;
            s32 k;
            vu0_q turn, spin, xy, zw, a, b, out;

            func_L01_004CB640(moby, &moby->f10);
            func_L01_004CB3C0(moby, 0, vars->f0);
            axes = moby->fC0;
            for (k = 0; k < 7; k++) {
                vu0_q place;
                f32 far = func_00472EB8(0.0f, 5.0f);

                place = along(moby->f10, &moby->fC0[0], far);
                far = func_00472EB8(0.0f, 5.0f);
                place = along(place, &axes[1], far);
                func_L01_004CB1B0(place);
            }
            xy = vu0_pair_const_q(0, 0);
            zw = vu0_pair_const_q(0x3F800000, 0);
            turn = quaternion_half_turn_between(&D_00223220, vars->f0, vu0_join(xy, zw), 1);
            spin = vu0_axis_quat(vars->f0, func_00472F70() * 0.5f);
            copy(&a, turn);
            copy(&b, spin);
            func_00453CB8(&out, &a, &b);
            vars->f10 = out;
            func_L01_004CB158(moby->f10, vars->f10);
        }
        hero = D_00339500;
        for (i = 0; i < *hero_count_ptr; i++, hero = &D_00339500[i]) {
            if (hero->f266D != 0 && distance(hero->fA0, moby->f10) < 15.0f) {
                Slot *slots = cameras;

                slots[hero->f14->f4C(hero)].f20 = 0.45f;
                slots[hero->f14->f4C(hero)].f28 = 33;
                slots[hero->f14->f4C(hero)].f2C = 0;
            }
        }
    case 1:
        vu0_resize_copy(vars->f50, (1.0f - vars->f28 / 17.0f) * 10.0f);
        moby_damage_sphere(moby, moby->f10, 1, 0, 9.0f, vars->f34, 1.0f, 1, 0);
        if (func_00453CE8(&vars->f28)) {
            func_00474368(moby, 2, -1);
        }
    case 2:
        func_00449A28(&D_L01_00222B98, func_L01_004CB058, moby);
        if (func_00453D80(&vars->f22)) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        func_0046C6B0(moby);
        break;
    }
}
