/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Form;

typedef struct {
    u8 pad0[0x2F14];
    s32 f2F14;
} Owner;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x30 - 0x20];
    Owner *f30;
    s8 f34;
    u8 f35;
    u8 pad36[4];
    u8 f3A;
    u8 pad3B;
    f32 f3C;
    u8 pad40[0x50 - 0x40];
    vu0_q f50;
    u8 pad60[0x80 - 0x60];
    s32 f80;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Form *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Hit;

extern Hit trace_result;
extern vu0_q D_00242360;
extern vu0_q coll_normal;

extern s32 func_00453568(void *);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_L01_003F1750(Moby *);

/* The distance from a to b. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Whether the object is alive and one of the two pods. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether the object is in this state. */
static __inline__ s32 in_state(Moby *m, u8 state) {
    return m->f20 == state;
}

/* Traces a line against everything; a pod in its third state that is hit goes to its fourth. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 flags, void *skip, s32 damage) {
    s32 hit;

    func_004EE000(-1);
    hit = coll_test_line(from, to, flags, skip, damage);
    if (hit) {
        if (is_pod(trace_result.f18) && in_state(trace_result.f18, 3)) {
            moby_set_state(trace_result.f18, 4, -1);
        }
    }
    func_004EE150();
    return hit;
}

/* Works out every few frames where the shot will land: the surface's place, its direction and the time to it. Objects
 * that it passes through are taken out of the collision for the search. */
void func_L01_003F17A0(Moby *moby) {
    Moby *passed[4];
    Vars *vars = moby->fAC;
    s32 count, i;

    if (vars->f3A != 0) {
        return;
    }
    count = 0;
    if (func_00453568(&vars->f35)) {
        vu0_q end;

        vars->f35 = 5;
        end = vu0_add_xyz(moby->f10, vu0_scale_xyz(vu0_scale_xyz(vu0_scale_xyz(vars->f0, vu0_load_x(vars->f3C)), vu0_float_x(vars->f80)), vu0_lit_x(0.2f)));
        if (vars->f3A == 0) {
            func_004EE000(vars->f30->f2F14);
        }
    again:
        if ((vars->f3A == 0 && coll_test_line(&moby->f10, &end, 2, 0, 0)) ||
            (vars->f3A != 0 && trace(&moby->f10, &end, 2, 0, 0))) {
            vu0_q normal;

            if (count < 4 && func_L01_003F1750(trace_result.f18)) {
                passed[count++] = trace_result.f18;
                trace_result.f18->f98 = 0;
                goto again;
            }
            normal = coll_normal;
            vu0_normalize(&normal);
            vars->f10 = normal;
            vars->f10 = vu0_set_w(vars->f10, vu0_w_bits(0));
            vars->f50 = D_00242360;
            vars->f34 = distance(moby->f10, vars->f50) / vars->f3C;
        }
        if (vars->f3A == 0) {
            func_004EE150();
        }
    }
    for (i = 0; i < count; i++) {
        passed[i]->f98 = passed[i]->f24->f10;
    }
}
