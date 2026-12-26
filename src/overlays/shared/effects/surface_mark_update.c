/* cflags: @divpad -fno-gcse -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q normal;
    u8 pad10[0xC];
    s32 f1C;
    u8 pad20[0x14];
    f32 progress;
} SurfaceMarkVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 timer;
    u8 pad6C[0x40];
    SurfaceMarkVars *vars;
    u8 padB0[0xE];
    u8 flags;
} Moby;

extern u8 draw_callbacks[4];
extern s32 D_002239D0;
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, s32, s32);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern void net_socket_send_call_mp(Moby *);
extern void surface_mark_spawn_scatter(vu0_q);
extern void surface_mark_throw_dirt(vu0_q);
extern void surface_mark_spawn_ring(vu0_q, vu0_q);
extern void surface_mark_draw_billboards(Moby *);
extern void surface_mark_advance_rings(Moby *);
extern void surface_mark_spawn_flash(Moby *);
extern void surface_mark_update_streaks(Moby *, SurfaceMarkVars *, s32, s32);
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);

/* A quaternion scaled to length 1. */
static __inline__ vu0_q unit_quat(vu0_q q) {
    s32 acc;
    vu0_q sum = vu0_sum4_acc(vu0_mul(q, q), vu0_ones(), acc);

    __asm__("vrsqrt Q, $vf0w, %1x\n\tvwaitq\n\tvmulq.xyzw %0, %0, Q" : "+j"(q) : "j"(sum));
    return q;
}

/* The quaternion of a turn around a unit axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

static __inline__ void copy(vu0_q *dst, vu0_q src) {
    *dst = src;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(const vu0_q *a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* 1 the first time it is asked in a state. */
static __inline__ s32 first_time(Moby *moby) {
    if ((moby->flags ^ 1) & 1) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* A mark on a surface: waits, then starts its rings turned along the surface and plays for two seconds. */
void surface_mark_update(Moby *moby) {
    SurfaceMarkVars *vars = moby->vars;

    switch (moby->state) {
    case 1:
        if (moby->timer == 0) {
            moby_set_state(moby, 2, -1);
        } else {
            moby->timer--;
        }
        break;
    case 2: {
        s32 done;

        if (first_time(moby)) {
            vu0_q way, turn, quat, a, b, out;
            f32 height;

            surface_mark_spawn_flash(moby);
            way = vu0_sub_xyz(vu0_zero_r(), moby->position);
            height = dot(&vars->normal, way);
            way = vu0_sub_xyz(vu0_zero_r(), vu0_add_xyz(vu0_scale_xyz(vars->normal, vu0_float_x(height)), moby->position));
            vu0_normalize(&way);
            surface_mark_throw_dirt(moby->position);
            turn = unit_quat(quaternion_half_turn_between(&D_002239D0, vars->normal, way, 1));
            quat = axis_quat(vars->normal, rand_angle());
            copy(&a, turn);
            copy(&b, quat);
            quat_multiply(&out, &a, &b);
            surface_mark_spawn_ring(moby->position, out);
        }
        vars->progress = (0x78 - moby->timer) / 120.0f;
        done = 0;
        if (moby->timer == 0xF) {
            surface_mark_spawn_scatter(moby->position);
        }
        if (++moby->timer >= 0x78) {
            done = 1;
        } else {
            surface_mark_update_streaks(moby, vars, vars->f1C, 0);
        }
        surface_mark_advance_rings(moby);
        callback_list_append(draw_callbacks, surface_mark_draw_billboards, moby);
        if (done) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
        net_socket_send_call_mp(moby);
        break;
    }
}
