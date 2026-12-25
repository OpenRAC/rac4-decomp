/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef union Vec {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct Class {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 scale;
} Class;

typedef struct Moby Moby;

typedef struct Vars {
    vu0_q home;
    vu0_q goal;
    vu0_q speed;
    Vec turn;
    u8 pad40[0x10];
    f32 step;
    s32 f54;
    f32 radius;
    f32 height;
    u8 pad60[4];
    Moby *target;
} Vars;

struct Moby {
    u8 pad0[0x10];
    Vec pos;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[9];
    u8 f31;
    s16 f32_;
    u16 f34;
    u8 pad36[0x34];
    u16 time;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0x24];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x31];
    f32 rot[3];
};

typedef struct Player {
    u8 pad0[0x2EF0];
    Moby *moby;
} Player;

typedef struct Shake {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x440];
} Shake;

extern s32 D_00222518;
extern Shake D_0022CE80[];
extern Player *D_00362C38[10];

extern s32 func_004426C8(vu0_q *, f32, s32, s32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_004544C8(vu0_q *, f32);
extern s32 func_00472E40(s32);
extern f32 func_00472F10(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern Moby *func_L00_005DE130(void);
extern void explosion_spawn_full(Moby *, vu0_q, vu0_q *, s32, s32, s32, s32, s32, s32, s32, u8, s32, f32, f32, f32, f32, f32, f32, f32);
extern void ring_ribbon_draw(Moby *);
extern void func_L15_004CE410(Moby *);
extern void spinning_glow_draw(Moby *);

/* The length of a vector on the ground. */
static __inline__ f32 ground_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), ones), saved));
}

/* Whether a state has just begun; marks it as begun. */
static __inline__ s32 begins(Moby *moby) {
    s32 first = !(moby->fBE & 1);

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The direction from one point to another on the ground. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Adds a vector to a point. */
static __inline__ void add_to(vu0_q *point, vu0_q v) {
    *point = vu0_add_xyz(*point, v);
}

/* A vector brought to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* The slope over a distance from a height to the target of the missile. */
static __inline__ f32 slope(f32 far, f32 z, Vars *vars) {
    return func_00454208(far, vars->target->pos.f[2] - z);
}

/* Runs a missile that waits above the arena: it faces a player, flies to its goal, falls, blows up in a growing ring and goes back to where it began. */
void func_L15_004CD5A0(Moby *moby) {
    Vars *vars = moby->vars;
    f32 speed;
    f32 far;

    moby->scale = moby->class_->scale * 0.5f;
    switch (moby->state) {
    case 0:
        moby->f32_ = 0x200;
        vars->home = moby->pos.q;
        vars->home = vu0_set_w(vars->home, vu0_w_const(0x4000));
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (begins(moby)) {
            s32 i;
            Player *player;

            for (i = 0, player = D_00362C38[0]; i < 10; i++, player = D_00362C38[i]) {
                if (player != NULL && func_00472E40(2)) {
                    vars->target = player->moby;
                }
            }
            if (vars->target == NULL) {
                vars->target = func_L00_005DE130();
            }
        }
        moby->rot[2] = func_00454328(1.5707964f, heading(moby->pos.q, vars->target->pos.q));
        moby->rot[0] = -slope(ground_length(vu0_sub_xyz(moby->pos.q, vars->target->pos.q)), vu0_lane_z(moby->pos.q), vars);
        break;
    case 2: {
        vu0_q way = vu0_sub_xyz(vars->goal, moby->pos.q);

        far = length_of(way);

        func_00476080(&vars->step, 1.0000001f, 0.020000001f);
        vars->step = far < vars->step ? far : vars->step;
        add_to(&moby->pos.q, resized(way, vars->step));
        break;
    }
    case 3:
        if (begins(moby)) {
            vars->turn.q = vu0_set_x(vars->turn.q, vu0_const_x(0));
            speed = func_00472F10(0.06283186f, 0.14660767f);
            vars->turn.q = vu0_set_y(vars->turn.q, vu0_float_x(speed));
            speed = func_00472F10(0.03141593f, 0.12566371f);
            vars->turn.q = vu0_set_z(vars->turn.q, vu0_float_x(speed));
        }
        add_to(&moby->pos.q, vars->speed);
        vars->speed = vu0_add_z(vars->speed, vu0_const_x(0xBBC49BA6));
        moby->f98 = 0;
        moby->rot[0] = func_00454328(moby->rot[0], vu0_load_f(&vars->turn.f[0]));
        moby->rot[1] = func_00454328(moby->rot[1], vu0_load_f(&vars->turn.f[1]));
        moby->rot[2] = func_00454328(moby->rot[2], vu0_load_f(&vars->turn.f[2]));
        func_00449A28(&D_00222518, spinning_glow_draw, moby);
        if (moby->time >= 13 && func_004426C8(&moby->pos.q, 0.666f, 0, vars->f54)) {
            explosion_spawn_full(moby, vars->speed, NULL, 10, 3, 16, -1, 1, 1, -1, 0, 0x80801, 1.5f, 4.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f);
            func_004E2EF0(0, 0, moby);
            D_0022CE80[0].f20 = 0.4f;
            D_0022CE80[0].f28 = 21;
            D_0022CE80[0].f2C = 0;
            moby->f31 = 0;
            moby->pos.q = vu0_set_z(moby->pos.q, vu0_const_x(0x43FA8000));
            moby->f34 |= 1;
            moby->f98 = 0;
            func_00474368(moby, 4, -1);
        } else {
            moby->f98 = moby->class_->f10;
        }
        break;
    case 4:
        if (begins(moby)) {
            vars->radius = 1.0f;
            vars->height = 1.0f;
        }
        vars->radius += 0.40000004f;
        if (vars->radius > 20.0f) {
            func_00476080(&vars->height, 0.0f, 0.040000003f);
        }
        if (vars->height <= 0.0f) {
            func_00474368(moby, 5, -1);
        } else {
            func_L15_004CE410(moby);
            func_00449A28(&D_00222518, ring_ribbon_draw, moby);
        }
        break;
    case 5:
        if (moby->time >= 51 && func_004544C8(&vars->home, 512.0f) == -1) {
            moby->pos.q = vars->home;
            moby->f34 &= ~1;
            moby->f31 = 1;
            moby->f98 = moby->class_->f10;
            func_00474368(moby, 1, -1);
        }
        break;
    }
    moby->time++;
}
