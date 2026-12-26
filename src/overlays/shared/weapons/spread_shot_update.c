/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0000[0x2EF0];
    void *moby;
} Hero;

typedef struct {
    u8 pad00[0xF0];
    Hero *owner;
    u8 fF4[2];
    u8 fF6;
    u8 fire_pending;
    u8 padF8[4];
    s32 seeking;
    u8 pad100[0xA88 - 0x100];
    s32 target_count;
    s32 fA8C;
    s32 fA90;
    s32 fA94;
} SpreadShotVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    SpreadShotVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    void (*f0)(s32);
} Hook;

extern s32 multiplayer_match_mode;
extern s32 draw_callbacks;
extern vu0_q collision_hit_point;

extern void matrix_rotate_rows_by_quat(vu0_q *, const vu0_q *, vu0_q);
extern void matrix_normalize_rows_weapons(vu0_q *);
extern Hook *class_vtable_get(s32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void *spread_ray_spawn(vu0_q *, vu0_q *, vu0_q *, s32, f32);
extern void spread_shot_find_targets(Moby *);
extern void spread_shot_lay_curves(Moby *);
extern void spread_shot_trace_path(Moby *, s32);
extern void spread_shot_draw_lightning(Moby *);
extern void spread_shot_draw_fading_streaks(Moby *);
extern void charging_shot_queue_draw(Moby *);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_byte_unclamped(void *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_delete(Moby *);

/* The quaternion of a turn around a unit axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A frame turned around its second axis and moved to a point. */
static __inline__ void tilt(vu0_q *out, const vu0_q *in, f32 angle, const vu0_q *pos) {
    matrix_rotate_rows_by_quat(out, in, axis_quat(in[1], angle));
    matrix_normalize_rows_weapons(out);
    out[3] = *pos;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* Puts the quaternion of a turn around an axis. */
static __inline__ void set_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A quaternion times the root of 2; the word stays in its register over a loop. */
static __inline__ vu0_q scale_root2(vu0_q v) {
    return vu0_scale_by_word(v, vu0_root2_word());
}

/* A vector turned back around an axis. */
static __inline__ void turn(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    set_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, scale_root2(quat));
}

/* Something stands between two points. */
static __inline__ s32 blocked(vu0_q *from, vu0_q *to, Hero **hero) {
    return coll_test_line(from, to, 0x1000, (*hero)->moby, 0);
}

/* FAKEMATCH: the disc saves $s7, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void spread_shot_update(Moby *moby) __attribute__((register_precision(s7, 128)));

/* Starts the shots of a many-barrelled gun in a random spread, and goes through the gun's own states. */
void spread_shot_update(Moby *moby) {
    SpreadShotVars *vars = moby->vars;
    s32 i;

    if (vars->fire_pending) {
        vu0_q m[4];
        s32 shots, n;
        Hook *hook;

        tilt(m, moby->basis, 0.06981317f, &moby->position);
        shots = multiplayer_match_mode == 1 ? 0 : 20;
        if (vars->seeking) {
            shots -= vars->target_count * 2;
        }
        hook = class_vtable_get(0x260A, 0, 4);
        if (hook != 0) {
            hook->f0(0);
        }
        for (n = 0; n < shots; n++) {
            vu0_q dir, first, second, end, delta;
            f32 pitch = rand_range(0.0f, -18.5f) * 0.017453292f;
            f32 yaw;

            turn(&dir, m[0], m[1], pitch);
            yaw = rand_range(-110.0f, 110.0f) * 0.017453292f;
            turn(&dir, dir, m[0], yaw);
            dir = vu0_scale_lit(dir, 32.0f);
            end = vu0_add_xyz(moby->position, dir);
            delta = vu0_sub_xyz(end, moby->position);
            if (blocked(&moby->position, &end, &vars->owner)) {
                spread_ray_spawn(&moby->position, &delta, &collision_hit_point, 1, pitch);
            } else {
                spread_ray_spawn(&moby->position, &delta, &end, 1, pitch);
            }
        }
        vars->fire_pending = 0;
        if (hook != 0) {
            hook->f0(1);
        }
    }
    switch (moby->state) {
    case 0:
        if (vars->seeking) {
            if (moby->f67 == 0) {
                vars->fA8C = 0xF0;
                vars->fA94 = 0x80;
                spread_shot_find_targets(moby);
            } else if (moby->f67 == 1) {
                spread_shot_lay_curves(moby);
            } else if (moby->f67 == 2) {
                for (i = 0; i < 5; i++) {
                    spread_shot_trace_path(moby, i);
                }
            } else if (moby->f67 == 3) {
                for (i = 5; i < 10; i++) {
                    spread_shot_trace_path(moby, i);
                }
            }
            if (moby->f67 < 10) {
                moby->f67++;
            }
            if (moby->f67 >= 2) {
                vars->fA8C -= 12;
                if (vars->fA8C < 0) {
                    vars->fA8C = 0;
                }
                vars->fA94 -= 5;
                if (vars->fA94 < 0) {
                    vars->fA94 = 0;
                    moby_set_state(moby, 2, -1);
                    return;
                }
                callback_list_append(&draw_callbacks, spread_shot_draw_lightning, moby);
            }
        } else {
            charging_shot_queue_draw(moby);
        }
        timer_tick_byte_unclamped(vars->fF4);
        /* fall through */
    case 1:
        if (vars->seeking == 0) {
            callback_list_append(&draw_callbacks, spread_shot_draw_fading_streaks, moby);
            if (timer_tick_byte_unclamped(&vars->fF6)) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        moby_delete(moby);
        break;
    }
}
