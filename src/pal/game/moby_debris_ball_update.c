/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    Vector normal;
    vu0_q turn;
    union {
        Vector v;
        struct {
            f32 x, y, z, radius;
        } s;
    } ball;
    u8 pad30[0x2E];
    u8 sound;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern void moby_debris_ball_tumble_step(Moby *);
extern s32 moby_debris_ball_collide(Moby *);
extern void quat_add_limited_spin(Moby *, vu0_q *, vu0_q *);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern vu0_q quat_nlerp_shortest(vu0_q, vu0_q, f32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 sound_set_offset_pal(s32, const Vector *);
extern Vector coll_hit_normal;

/* Sets a vector to another one scaled to length 1; a zero vector stays zero. */
static __inline__ void set_unit(Vector *out, const Vector *v) {
    Vector r;

    r.q = v->q;
    vu0_normalize(&r.q);
    *out = r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector in the x lane. */
static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);
    s32 acc;

    product = vu0_sum_acc(product, vu0_ones(), acc);
    return vu0_sqrt_into(product, saved, product);
}


/* Moves a ball that touches the ground: it bounces, slows down and rolls. */
s32 moby_debris_ball_update(Moby *moby) {
    Vars *vars = moby->vars;

    moby_debris_ball_tumble_step(moby);
    if (moby_debris_ball_collide(moby)) {
        vu0_q side, ground, up;

        set_unit(&coll_hit_normal, &coll_hit_normal);
        side = vu0_cross_xyz(coll_hit_normal.q, vars->normal.q, coll_hit_normal.q);
        quat_add_limited_spin(moby, &vars->turn, &side);
        ground = gravity_get_direction(moby->position, 1);
        up = coll_hit_normal.q;
        if (0.7f < dot(ground, up)) {
            f32 fall = dot(vars->normal.q, up);
            f32 bounce = fall * 0.5f;
            vu0_q push;

            if (fabs_asm(bounce) < 0.040000003f) {
                bounce = 0.0f;
            }
            push = vu0_resize_at(&up, fall + bounce);
            vars->normal.q = vu0_sub_xyz(vars->normal.q, push);
            if (bounce == 0.0f) {
                f32 speed;
                vu0_q axis, spin, roll;
                s32 acc;

                vu0_store_x(&speed, length_xyz(vars->normal.q));
                func_00476080(&speed, 0.040000003f, 0.0028000001f);
                axis = vu0_resize_at(&vars->normal.q, speed);
                vars->normal.q = axis;
                vu0_cross_to(spin, coll_hit_normal.q, axis);
                axis = spin;
                vu0_square_self(spin);
                {
                    f32 sine = sqrt_asm(vec_x(vu0_to_quad(vu0_sum4_own(spin, acc)))) * -0.5f / vu0_load_f(&vars->ball.s.radius);
                    vu0_q w = vu0_w_float(sqrt_asm(1.0f - sine * sine));

                    vu0_resize4_to(roll, axis, sine, acc);
                    roll = vu0_set_w(roll, vu0_w_float(vec_w_r(w)));
                }
                vars->turn = quat_nlerp_shortest(vars->turn, roll, 0.1f);
            }
            if (0.040000003f <= fabs_asm(fall)) {
                s32 sound = -1;

                if (vars->sound != 0xFF) {
                    sound = sound_play_moby_pal(vars->sound, 0, moby);
                }
                if (sound != -1) {
                    sound_set_offset_pal(sound, &vars->ball.v);
                }
            }
        } else {
            vars->normal.q = vector_reflect_off_plane(vars->normal.q, coll_hit_normal.q);
        }
    }
    return 0;
}
