/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    f32 swing;
    f32 swing_speed;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 hit;
    u8 pad2D[0x70 - 0x2D];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    f32 angle[3];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
} Target;

typedef struct {
    u8 pad0[0x10];
    vu0_q way;
    u8 pad20[0x29 - 0x20];
    u8 power;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    void *moby;
} Record;

typedef struct {
    u8 pad0[0xC];
    void (*fC)(Moby *);
} BlastHooks;

extern Record damage_queue[];
extern vu0_q D_0023EF00[];
extern s32 zero_vector[2];
extern f32 D_0022260C;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 vector_bounce_off_surface(vu0_q *, vu0_q *, vu0_q *, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 math_atan2(f32, f32);
extern void moby_delete(void *);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern BlastHooks *class_vtable_get(s32, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void explosion_small_spawn(Moby *, vu0_q, s32, f32, f32);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern f32 hero_find_nearest(const vu0_q *, Target **);
extern void moby_position_sine_bob(Moby *, f32 *, f32 *, f32, f32, f32);
extern void fire_burst_spawn_effects(vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern f32 angle_lerp(f32, f32, f32);
extern vu0_q moby_local_to_world(void *, vu0_q, f32, f32, f32);
extern vu0_q moby_get_gravity_direction(void *, s32);

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f ||
        vec_z(p) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

/* The angle from one point to another. */
static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The distance of two points on the ground; the sum of the squares and the root are kept in the slots of the caller. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b, vu0_q *sum, vu0_q *root) {
    vu0_q way = vu0_sub_xyz(a, b);
    vu0_q squares = vu0_sum_xy(vu0_mul(way, way));
    vu0_q length;

    *sum = squares;
    length = vu0_root(squares);
    *root = length;
    return vu0_read_x(length);
}

/* The vector turned round. */
static __inline__ vu0_q reversed(vu0_q v) {
    f32 x = -vec_x(v);
    f32 y = -vec_y(v);
    f32 z = -vec_z(v);

    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Lowers a vector. */
static __inline__ void sink(vu0_q *v, vu0_q amount) {
    *v = vu0_sub_z(*v, amount);
}

/* A hanging object that swings and faces its target; once hit it falls, trailing smoke, and blows up where it lands.
 * point is read before it is set, as on the disc: lq $a1, 0xD0($sp) in front of `moby_local_to_world`. */

void hanging_object_update(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q saved[2];
    vu0_q point[1];
    vu0_q vector;

    switch (moby->state) {
    case 0:
        vars->velocity = *(vu0_q *)zero_vector;
        vars->swing = 0.0f;
        vars->swing_speed = 0.0f;
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        Target *target;
        Hit *hit;
        f32 distance;

        moby_position_sine_bob(moby, &vars->swing, &vars->swing_speed, 0.45f, 0.025000002f, -1.0f);
        distance = hero_find_nearest(&moby->pos, &target);
        if (target != 0 && distance < 2500.0f) {
            moby->angle[2] = angle_lerp(moby->angle[2], heading(target->pos, moby->pos) + 1.5707964f, 0.1f);
            moby->angle[0] = angle_lerp(
                moby->angle[0],
                -math_atan2(ground_distance(moby->pos, target->pos, saved, &saved[1]),
                               vu0_lane_z(target->pos) - vu0_lane_z(moby->pos)), 0.1f);
        }
        if (moby->hit == 0xFF || (&damage_queue[0] + moby->hit)->moby != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            f32 power;
            f32 speed;
            vu0_q way;

            vars->velocity = hit->way;
            power = (f32)hit->power * 5.0f;
            speed = rand_range(power - power * 0.25f, power + power * 0.25f);
            way = vu0_resize_copy_in(hit->way, speed * 0.016666668f, saved);
            vars->velocity = way;
            vars->velocity = vector_limit_length(way, 0.36666667f);
            vector = moby_local_to_world(moby, point[0], moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
            point[0] = vector;
            explosion_small_spawn(moby, point[0], -1, moby->scale * 12.0f, 13.0f);
            sound_play_moby(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2:
        if (is_outside(moby->pos)) {
            moby_delete(moby);
        } else {
            vu0_q ahead;
            vu0_q *pos = &moby->pos;
            s32 color;
            s32 other;
            vu0_q normal;
            vu0_q way;
            vu0_q up;
            vu0_q next;
            vu0_q back;

            sink(&vars->velocity, vu0_const_x(0x3B888889));
            next = *pos;
            next = vu0_add_xyz(next, vars->velocity);
            ahead = vu0_add_xyz(*pos, vu0_scale_xyz(vars->velocity, vu0_const_x(0x40800000)));
            if (D_0022260C < 0.9f) {
                back = vu0_set_xyz(back, reversed(vars->velocity));
                back = vu0_scale_xyz(back, vu0_const_x(0x3EB33333));
                vector = moby_local_to_world(moby, point[0], moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
                point[0] = vector;
                /* FAKEMATCH: vector is set again only so that cse1 takes point[0] below from $v0, where the call left it, and not from vector: the disc
                 * schedules the arguments that way. */
                vector = back;
                fire_burst_spawn_effects(point[0], vector, -100000.0f, moby->scale * 25.0f, -5.0f, 0x1E, 7, 5, 2, 0x40, 0);
            }
            if (coll_test_line(pos, &ahead, 0x82, 0, 0)) {
                BlastHooks *hook;

                moby_get_bangle_mask(moby, &color, &other);
                normal = D_0023EF00[0];
                vu0_normalize_apart(&normal, saved, &saved[1]);
                way = vars->velocity;
                up = moby_get_gravity_direction(moby, 1);
                vector_bounce_off_surface(&way, &normal, &up, 0.4f, 0.2f);
                moby_spawn_particles(moby, color, way, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)rand_range(2.0f, 4.0f),
                              moby->scale * 13.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, way);
                hook = class_vtable_get(0x2682, 0, 0x28);
                if (hook != 0 && hook->fC != 0) {
                    hook->fC(moby);
                }
                sound_play_moby(1, 0, moby);
                moby_delete(moby);
            } else {
                moby->pos = next;
            }
        }
        break;
    }
}
