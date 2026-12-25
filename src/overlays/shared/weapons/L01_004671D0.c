/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q position;
    u8 pad010[0x380];
    vu0_q forward;
} Camera;

typedef struct {
    u8 pad0000[0x2EFC];
    Camera *camera;
} Hero;

typedef struct {
    Hero *hero;
    u8 count;
    u8 pad05[0x3B];
    vu0_q beam_end;
    vu0_q f50;
    u8 pad60[0x10];
    vu0_q f70;
    u8 pad80[0x30];
    vu0_q fB0;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

typedef struct {
    vu0_q f00;
    vu0_q f10;
    vu0_q f20;
} Hit;

extern Hit D_00242360;

extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void func_L01_00465EF0(Moby *, s32);
extern void func_L01_004669C8(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_005229E0(Hero *, s32, s32, u8 *);
extern s32 func_L00_006CB920(Hero *, s32);
extern void func_L01_00466FD8(Moby *, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_00466090(vu0_q, vu0_q);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_L01_00466F90(Moby *, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* Sets the flag that a moby has started; says whether it was not set before. */
static __inline__ s32 first_time(Moby *moby) {
    s32 first = !(moby->fBE & 1);

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The phase of the owner's weapon animation. */
static __inline__ s32 phase_of(Hero *hero) {
    u8 anim[0x50];

    return func_005229E0(hero, 0, 1, anim);
}

/* Empties the eight target slots. */
static __inline__ void clear(Moby *moby, Vars *vars) {
    s32 i;

    vars->count = 0;
    for (i = 0; i < 8; i++) {
        func_L01_00465EF0(moby, i);
    }
}

/* Runs the beam of a weapon: waits for the trigger, then follows what its owner looks at. */
void func_L01_004671D0(Moby *moby) {
    Vars *vars = moby->fAC;
    Hero *hero = vars->hero;
    vu0_q origin;

    moby_joint_world_position(moby, 0, &origin);
    switch (moby->f20) {
    case 0:
        hero_find_moby_owner(moby, &vars->hero);
        vars->beam_end = origin;
        hero = vars->hero;
        clear(moby, vars);
        func_L01_004669C8(moby);
        moby_set_state(moby, 1, -1);
    case 1: {
        s32 phase = phase_of(hero);

        if (func_L00_006CB920(hero, 0) || phase == 8) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2:
        if (!func_L00_006CB920(hero, 0)) {
            moby_set_state(moby, 1, -1);
        } else {
            Vector from; vu0_q to;

            phase_of(hero);
            func_L01_00466FD8(moby, origin);
            from.q = vars->hero->camera->position;
            to = vu0_add_xyz(from.q, vu0_scale_xyz(vars->hero->camera->forward, vu0_const_x(0x42200000)));
            if (coll_test_line(&from.q, &to, 0x82, 0, 0)) {
                vu0_q normal;

                to = D_00242360.f00;
                normal = unit_of(D_00242360.f20);
                func_L01_00466090(D_00242360.f00, normal);
            }
            vars->beam_end = vector_lerp(vars->beam_end, to, 0.15f);
            if (first_time(moby)) {
                vars->f70 = origin;
                vars->fB0 = origin;
                vars->f50 = origin;
            }
            func_L01_00466F90(moby, origin);
        }
        break;
    }
}
