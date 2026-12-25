/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x10A];
    u8 point;
    u8 last;
    s32 *path;
} Follow;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x310 - 0x50 - sizeof(Follow)];
    vu0_q target;
    Moby *enemy;
    u8 pad324[4];
    s16 f328;
    u8 pad32A[0x334 - 0x32A];
    s32 f334;
    u8 pad338[0x3C0 - 0x338];
    void *f3C0;
    u8 pad3C4[0x40C - 0x3C4];
    s32 f40C;
    u8 pad410[0x418 - 0x410];
    s32 f418;
    s32 f41C;
    u8 pad420[0x540 - 0x420];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
    u8 pad570[4];
    Moby *aimed;
    u8 pad578[4];
    s16 timer;
    u8 pad57E[0x592 - 0x57E];
    u8 f592;
    u8 f593;
    u8 pad594[0x8AC - 0x594];
    s32 sound;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 charge;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF[0x39];
    f32 fF8;
};

typedef struct {
    u8 pad00[4];
    s32 flags;
} Anim;

extern s32 *level_splines[];
extern u8 D_L01_00223AD0;

extern s32 timer_tick_short(s16 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern Anim *func_00476ED0(void *);
extern s32 func_00481900(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 func_00483D08(void *);
extern s32 func_00483D30(void *);
extern void sound_stop_handle(s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern vu0_q func_004FF948(u8 *, f32, f32);
extern void func_L01_004C9C88(Moby *);
extern void func_L01_004C9FE8(Moby *);
extern void func_L01_004CA468(Moby *, f32);
extern s32 func_L01_0056F8A0(void *, Moby *, s32);
extern s32 func_L01_0056F988(Moby *);
extern vu0_q func_L01_005ACA38(Moby *, s32);
extern void func_L01_005AF830(Moby *, vu0_q, f32);
extern s32 func_L01_005AF8A8(Moby *, vu0_q, vu0_q, f32);
extern void func_L01_005AF970(Moby *, f32);
extern s32 func_L01_005AF998(Moby *, vu0_q);
extern s32 func_L01_005AFA00(Moby *, s32, f32);
extern void func_L01_005B9478(Moby *, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);

/* Whether this is the first run of the current state. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

static inline s32 near(vu0_q a, vu0_q b, f32 squaredRange) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());
    return vu0_read_x(sum[0]) < squaredRange;
}

static inline s32 isBelow(vu0_q v, f32 height) {
    return vec_z(v) - 3.8f < height;
}

static inline f32 part(f32 value, f32 whole) {
    return value / whole;
}

static inline f32 rest(f32 value, f32 whole) {
    return 1.0f - value / whole;
}

static inline f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

/* Runs the state of the moby. */
void func_L01_004C8CE0(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (enterState(moby)) {
            vars->timer = func_00472E70(0xD0, 0x21E);
            func_L01_005B9478(moby, 0);
        }
        func_L01_005AF970(moby, moby->fF8);
        if (func_00483D08(moby) == 0 && timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (enterState(moby)) {
            f32 range = func_00472EB8(0.0f, 10.0f);
            vu0_q offset = func_004FF948(&D_L01_00223AD0, range, func_00472EB8(-3.1415927f, 3.1415927f));

            vars->goal = vu0_add_xyz(vars->home, offset);
        }
        func_L01_005AF830(moby, vars->goal, 0.120000005f);
        if ((func_00476ED0(moby)->flags & 4) || (func_00476ED0(moby)->flags & 0x200)
            || (func_00476ED0(moby)->flags & 0x400)) {
            if (func_00472E40(5) == 0) {
                func_00481900(moby, 1, 0, 0, 0, 0, 0.0f);
            }
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (enterState(moby)) {
            vars->timer = 0xFA;
        }
        func_L01_005AF970(moby, moby->fF8);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 1, 0);
        }
        break;
    case 4:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = level_splines[vars->f40C];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AFA00(moby, vars->f40C, 0.120000005f) != 0 || (func_00476ED0(moby)->flags & 0x200)
            || (func_00476ED0(moby)->flags & 0x400)) {
            if (func_00472E40(3) == 0) {
                func_00481900(moby, 1, 0, 0, 0, 0, 0.0f);
            }
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (enterState(moby)) {
            vars->timer = func_00472E70(0x64, 0xA7);
        }
        func_L01_005AF970(moby, moby->fF8);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 6:
        if (enterState(moby)) {
            if (vars->f418 >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->f418];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (func_L01_005AFA00(moby, vars->f418, 0.22000001f) != 0 || (func_00476ED0(moby)->flags & 0x200)
            || (func_00476ED0(moby)->flags & 0x400)) {
            vars->home = moby->position;
            vars->goal = moby->position;
            vars->f592 = 1;
            func_00474368(moby, 7, 3);
        }
        break;
    case 7: {
        s32 there;

        if (enterState(moby)) {
            if (vars->f41C >= 0) {
                vars->goal = func_L01_005ACA38(moby, vars->f41C);
            } else {
                f32 range = func_00475FB0(15.0f, 25.0f, func_00472EB8(0.0f, 1.0f));
                f32 angle = func_00454208(vec_x(moby->position) - vec_x(vars->target), vec_y(moby->position) - vec_y(vars->target));
                vu0_q offset = func_004FF948(&D_L01_00223AD0, range, func_00454328(angle, func_00472EB8(-0.5235988f, 0.5235988f)));
                f32 height = collision_ground_height(offset, 0, 0, 0.5f, 32.0f);

                u8 below = isBelow(offset, height);

                if (below) {
                    offset = vu0_set_zf(offset, height + 3.8f);
                }
                vars->goal = vu0_add_xyz(vars->target, offset);
            }
        }
        there = near(vars->goal, moby->position, 4.0f);
        func_L01_005AF8A8(moby, vars->goal, vars->target, 0.22000001f);
        if ((func_00476ED0(moby)->flags & 0x200) || (func_00476ED0(moby)->flags & 0x400) || there) {
            if (func_L01_0056F8A0(vars->f3C0, moby, 0) != 0) {
                func_L01_005B9478(moby, 2);
                func_00481900(moby, 2, 0, 0, 0, 0, 0.0f);
                func_00474368(moby, 9, -1);
            }
        }
        break;
    }
    case 8:
        if (enterState(moby) || func_00483D30(moby) != 0) {
            vars->timer = 0x25;
        }
        func_L01_005AF998(moby, vars->target);
        if (timer_tick_short(&vars->timer) != 0) {
            func_L01_005B9478(moby, 2);
            func_00481900(moby, 2, 0, 0, 0, 0, 0.0f);
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        if (enterState(moby) || func_00483D30(moby) != 0) {
            vars->sound = func_004E2EF0(0xD, 4, moby);
            vars->timer = 0x64;
        }
        func_L01_004C9FE8(moby);
        func_L01_005AF8A8(moby, vars->goal, vars->target, 0.22000001f);
        if (vars->f328 == 0 && vars->f334 >= 0) {
            vars->timer = 0x64;
        }
        if (vars->timer < 0x4B || func_00483D08(moby) == 0) {
            func_L01_004CA468(moby, smaller(part(moby->charge, 100.0f), 1.0f));
        }
        if (timer_tick_short(&vars->timer) != 0 && func_00483D08(moby) == 0) {
            if (vars->sound != -1) {
                sound_stop_handle(vars->sound);
            }
            func_00481900(moby, 7, 0, 0, 0, 0, 0.0f);
            func_L01_005B9478(moby, 3);
            func_00474368(moby, 0xA, -1);
            vars->aimed = vars->enemy;
            vars->aim = vars->target;
        }
        break;
    case 10:
        if (vars->aimed == vars->enemy) {
            func_L01_004C9FE8(moby);
            vars->aim = vars->target;
        } else {
            vars->target = vars->aim;
        }
        func_L01_005AF998(moby, vars->target);
        func_L01_004CA468(moby, rest(moby->charge, 150.0f));
        if (func_00483D30(moby) != 0) {
            func_L01_005B9478(moby, 0);
            func_00474368(moby, 0xB, -1);
        } else if (vars->f593 != 0) {
            func_L01_005B9478(moby, 0);
            func_00481900(moby, 5, 0, 0, 0, 0, 0.0f);
            func_00474368(moby, 0xB, -1);
        } else if (func_00483D08(moby) == 7) {
            moby->charge = 0;
        } else {
            func_L01_004C9C88(moby);
            if (moby->charge > 0x96) {
                func_L01_005B9478(moby, 0);
                func_00481900(moby, 4, 0, 0, 0, 0, 0.0f);
                func_00474368(moby, 0xB, -1);
            }
        }
        break;
    case 11:
        if (enterState(moby)) {
            func_L01_0056F988(moby);
            vars->timer = 0x25;
        }
        func_L01_005AF998(moby, vars->target);
        if (func_00483D30(moby) != 0) {
            vars->timer = 0;
        } else if (vars->f593 != 0) {
            vars->timer = 0;
            func_00481900(moby, 5, 0, 0, 0, 0, 0.0f);
        } else if (func_00483D08(moby) == 0 && timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 7, -1);
        }
        break;
    case 12:
        func_L01_005AF970(moby, moby->fF8);
        if (func_00483D08(moby) == 0) {
            func_00474368(moby, 1, 0);
            vars->home = moby->position;
            vars->goal = moby->position;
        }
        break;
    case 13:
    case 14:
        break;
    }
}
