/* cflags: -mvu0-use-vf0-vf3 @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q velocity;
    vu0_q target;
    vu0_q last_position;
    f32 f30;
    f32 damage;
    u32 last_trace_time;
    s16 timer;
    u8 stuck;
    u8 pad3F;
    Moby *stuck_to;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Model;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Model *f24;
    u8 pad28[0x70 - 0x28];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Vars *fAC;
    u8 padB0[8];
    void *fB8;
    s16 fBC;
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
    f32 fF0[3];
};

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Hit;

typedef struct {
    u8 pad0[0x5C];
    u8 *f5C;
} Sprites;

extern Hit trace_result;
extern vu0_q D_00239860;
extern Sprites D_00298A58;
extern s32 game_frame_count;
extern s32 D_L00_00222390[2];
extern s32 timer_tick_short(s16 *);
extern void func_L01_00498BF0(Moby *);
extern void func_0046C6B0(Moby *);
typedef struct { vu0_q q; } Vec;
extern void vector_spring_toward(vu0_q, vu0_q *, vu0_q, f32 *, vu0_q, s32, f32, f32, f32, f32);
extern f32 func_00454208(f32, f32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 math_ease_cosine(f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_00479EB8(Moby *, s32);
extern f32 func_00475FB0(f32, f32, f32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern s32 func_004730F8(Moby *);

static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_dot_xyz(delta, delta);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ s32 is_kind(Moby *o) {
    s32 r = 0;

    if (o != 0 && o->f20 != 0xFE && o->f20 != 0xFD && (o->fBC == 0x186D || o->fBC == 0x10A9)) {
        r = 1;
    }
    return r;
}

static __inline__ s32 is_open(Moby *o) {
    return o->f20 == 3;
}

static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mask, void *skip, void *damage) {
    s32 found;

    func_004EF038(-1);
    found = coll_test_line(from, to, mask, skip, damage);
    if (found) {
        u8 kind = is_kind(trace_result.f18);

        if (kind && is_open(trace_result.f18)) {
            func_00474368(trace_result.f18, 4, -1);
        }
    }
    func_004EF188();
    return found;
}

static __inline__ void burst(Moby *moby) {
    func_L01_00498BF0(moby);
    func_004E2F98(0x12, 0, moby, 0x2570);
    func_0046C6B0(moby);
}

static __inline__ void add_to(vu0_q *sum, vu0_q v) {
    *sum = vu0_add_xyz(*sum, v);
}

static __inline__ void copy(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

static __inline__ f32 share(f32 a, f32 b) {
    return a / b;
}

/* Moves a homing charge: it steers to its target and looks for a hit now and then, and once it is stuck it swells, reddens and goes off. */
void func_L01_004984A8(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 0: {
        vu0_q drift, start;
        f32 wait;

        if (first_frame(moby)) {
            vars->timer = 250;
        }
        if (timer_tick_short(&vars->timer)) {
            func_L01_00498BF0(moby);
            func_0046C6B0(moby);
            return;
        }
        vector_spring_toward(moby->f10, &vars->velocity, vars->target, &vars->f30, vu0_zero_q_apart(), 0, 0.028800001f, 0.43200004f, 0.25132743f, 5.0f);
        moby->fF0[1] = -func_00454208(length_xy(vars->velocity), vu0_lane_z(vars->velocity));
        moby->fF0[2] = func_00454208(vec_x(vars->velocity), vec_y(vars->velocity));
        add_to(&moby->f10, vars->velocity);
        wait = (s32)(distance_squared(moby->f10, vars->target) * 0.35f) + 1;
        wait = wait < 15.0f ? wait : 15.0f;
        wait = wait > 2.0f ? wait : 2.0f;
        if (game_frame_count > vars->last_trace_time + wait) {
            if (trace(&vars->last_position, &moby->f10, 2, moby->fB8, 0)) {
                Moby *other;

                func_004E2F98(0x13, 0, moby, 0x2570);
                other = trace_result.f18;
                if (other != 0 && other->f20 != 0xFE && other->f20 != 0xFD && (other->fBC == 0x10A9 || other->fBC == 0x263B)) {
                    vars->stuck_to = other;
                    vars->stuck = 1;
                }
                moby->f10 = D_00239860;
                func_00474368(moby, 1, -1);
            }
            copy(&vars->last_position, &moby->f10);
            vars->last_trace_time = game_frame_count;
        }
        if ((game_frame_count & 1) == (((s32)moby >> 8) & 1)) {
            u8 *spark;

            func_00473078(&drift, 0.05f, 0.075f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, vu0_const_x(0x41200000)), moby->f10);
            spark = func_L00_0061AB40(&start, (vu0_q *)D_L00_00222390, (func_00472E70(10, 30) * 5 + 2) / 6, 0x102080, func_00472E70(-1, -3), 0x70, 0, 0, 105000.0f, 210000.0f, 0.0024f);
            if (spark != 0) {
                spark[3] = func_00472E40(2) ? 0x48 : 0x44;
                spark[2] = *D_00298A58.f5C;
            }
        }
        break;
    }
    case 1: {
        f32 t;

        if (first_frame(moby)) {
            vars->timer = 37;
        }
        t = share(vars->timer, 37.0f);
        t = math_ease_cosine(t);
        func_00479EB8(moby, func_00454480(0x800000FF, 0x80103080, t));
        moby->f70 = moby->f24->f24 * func_00475FB0(6.0f, 5.0f, t);
        if (timer_tick_short(&vars->timer) && vars->stuck == 0) {
            moby_damage_sphere(moby, vu0_add_xyz(moby->f10, vu0_scale_xyz(moby->fC0[0], vu0_const_x(0xBF000000))), 1, 0, 0.75f, vars->damage, 1.0f, 1, 0);
            burst(moby);
        }
        if (vars->stuck != 0 && (func_004730F8(vars->stuck_to) || vars->stuck_to->fBC != 0x10A9 || vars->stuck_to->f20 == 5)) {
            burst(moby);
        }
        break;
    }
    }
}
