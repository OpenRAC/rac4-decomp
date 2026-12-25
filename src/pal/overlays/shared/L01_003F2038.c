/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 value;
} Class;

typedef struct {
    u8 pad00[0x2F14];
    s32 id;
} Owner;

typedef struct {
    vu0_q direction;
    vu0_q normal;
    u8 pad20[0x30 - 0x20];
    Owner *owner;
    s8 distance;
    s8 timer;
    u8 pad36[0x3A - 0x36];
    u8 own;
    u8 pad3B;
    f32 speed;
    u8 pad40[0x50 - 0x40];
    vu0_q point;
    u8 pad60[0x80 - 0x60];
    s32 frames;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[0x98 - 0x28];
    s32 field98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 type;
};

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Hit;

extern Hit trace_result;
extern vu0_q D_00239860;
extern vu0_q coll_normal;

extern s32 coll_test_line(vu0_q *from, vu0_q *to, s32 flags, void *ignored, s32 out);
extern s32 func_00453D80(s8 *timer);
extern void func_00474368(Moby *moby, s32 state, s32 type);
extern void func_004EF038(s32 owner);
extern void func_004EF188(void);
extern s32 func_L01_003F1FE8(Moby *moby);

static __inline__ s32 in_state(Moby *moby, s32 state) {
    return moby->state == state;
}

/* Wakes the object that was hit when it is one that can be. */
static __inline__ void wake(u8 targetable) {
    if (targetable && in_state(trace_result.moby, 3)) {
        func_00474368(trace_result.moby, 4, -1);
    }
}

/* A line test for no owner. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to) {
    s32 hit;
    s32 found;
    Moby *moby;

    func_004EF038(-1);
    hit = coll_test_line(from, to, 2, 0, 0);
    if (hit != 0) {
        found = 0;
        moby = trace_result.moby;
        if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD &&
            (moby->type == 0x186D || moby->type == 0x10A9)) {
            found = 1;
        }
        wake(found);
    }
    func_004EF188();
    return hit;
}

/* Looks ahead along the flight for the wall that will be hit, through at most four objects that do not count. */
void func_L01_003F2038(Moby *moby) {
    Moby *passed[4];
    vu0_q saved[2];
    vu0_q to;
    vu0_q normal;
    vu0_q offset;
    vu0_q length;
    vu0_q *from;
    s32 acc;
    s32 count;
    s32 i;
    Vars *vars = moby->vars;

    if (vars->own) {
        return;
    }
    count = 0;
    if (func_00453D80(&vars->timer)) {
        vars->timer = 4;
        to = vu0_add_xyz(moby->position,
                         vu0_scale_xyz(vu0_scale_xyz(vu0_scale_xyz(vars->direction, vu0_load_x(vars->speed)),
                                                     vu0_float_x((f32)((vars->frames * 5 + 2) / 6))),
                                       vu0_lit_x(0.25f)));
        from = &moby->position;
        if (!vars->own) {
            func_004EF038(vars->owner->id);
        }
    again:
        if ((!vars->own && coll_test_line(from, &to, 2, 0, 0)) || (vars->own && trace(from, &to))) {
            if (count < 4 && func_L01_003F1FE8(trace_result.moby)) {
                passed[count++] = trace_result.moby;
                trace_result.moby->field98 = 0;
                goto again;
            }
            normal = coll_normal;
            vu0_normalize_apart(&normal, &saved[0], &saved[1]);
            vars->normal = normal;
            vars->normal = vu0_set_w(vars->normal, vu0_w_bits(0));
            vars->point = D_00239860;
            offset = vu0_sub_xyz(moby->position, vars->point);
            offset = vu0_mul(offset, offset);
            length = vu0_sqrt(vu0_sum_acc(offset, vu0_ones(), acc), saved);
            vars->distance = (s32)(vu0_read_x(length) / vars->speed);
        }
        if (!vars->own) {
            func_004EF188();
        }
    }
    for (i = 0; i < count; i++) {
        passed[i]->field98 = passed[i]->class->value;
    }
}
