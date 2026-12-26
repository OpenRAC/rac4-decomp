/* cflags: @divpad -ffast-math -fno-strict-aliasing -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

/* A place with its axes; the last row is the place. */
typedef struct {
    vu0_q rows[4];
    u8 pad40[0x40];
} Area;

typedef struct {
    u8 pad0[0x18];
    f32 yaw;
} Aim;

typedef struct {
    u8 pad0[0x2EFC];
    Aim *f2EFC;
} Rider;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Player;

/* The state of the flying machine. */
typedef struct {
    u8 pad0[0x108];
    Moby *body_moby;
    u8 pad10C[0x1C4 - 0x10C];
    Moby *target_moby;
    u8 pad1C8[0x1F0 - 0x1C8];
    s32 f1F0;
    s32 f1F4;
    s32 f1F8;
    s32 f1FC;
    u8 pad200[4];
    s32 f204;
    f32 f208;
    u8 pad20C[0x268 - 0x20C];
    s32 f268;
    u8 pad26C[0x280 - 0x26C];
    Rider *target_hero;
    u8 pad284[0x2F0 - 0x284];
    vu0_q fall_velocity;
    s16 move_state;
    s16 f302;
    f32 yaw_speed;
    f32 target_yaw;
    f32 flight_height;
    f32 turn_step;
    f32 turn_braking;
    f32 max_turn_speed;
    u8 pad31C[4];
    f32 fall_deceleration;
    u8 pad324[4];
    s16 offset_x;
    s16 offset_y;
    f32 f32C;
    s32 f330;
    s32 is_watched;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 state_type;
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    Vars *pvars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
};

/* The camera's shake. */
typedef struct {
    u8 pad0[0x20];
    f32 shake_strength;
    u8 pad24[4];
    s32 shake_frames;
    s32 f2C;
} View;

s32 D_L15_002221D0 = 0;

extern s32 D_002225A0[2];
extern Area *level_cuboids[2];
extern s32 D_00223450[2];
extern s32 control_boss_arena_center[2];
extern View view_cameras[];
extern Player *hero_list[];
extern u8 control_boss_arc_style[];

extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, Moby *, Moby *, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 view_contains_point(Area *, vu0_q *, vu0_q *);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern s32 cuboid_contains_point(void *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_approach_directed(f32 *, f32, f32, s32);
extern f32 angle_approach_accel_pal(f32 *, f32, f32 *, f32, f32, f32, s32);
extern vu0_q vector_level_from_angle(void *, f32, f32);

/* A lane of a vector, a number, a count and an object in memory. */
static __inline__ f32 number_at(const f32 *at) {
    return *at;
}

static __inline__ s32 state_at(const s16 *at) {
    return *at;
}

static __inline__ Moby *object_at(Moby *const *at) {
    return *at;
}

/* The vector of a length at an angle on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    f32 x, y;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    x = pair[0] * length;
    y = pair[1] * length;
    return vu0_join(vu0_quad_floats(y, x), vu0_pair_const_q(0, 0));
}

/* The heading from one place to another. */
static __inline__ f32 heading_between(const vu0_q *from, const vu0_q *to) {
    return math_atan2_pal(vec_x(*to) - vec_x(*from), vec_y(*to) - vec_y(*from));
}

/* Moves a place. */
static __inline__ void add_to(vu0_q *place, vu0_q way) {
    *place = vu0_add_xyz(*place, way);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector on the ground, as the x lane of a vector. */
static __inline__ vu0_q ground_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
}

/* The square of the distance between two places on the ground. */
static __inline__ f32 ground_square(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(saved[0]);
}

/* The dot product of two vectors on the ground. */
static __inline__ f32 ground_dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(a, b));
    return vu0_read_x(saved[0]);
}

/* An area of a table. */
static __inline__ Area *area_at(Area *areas, s32 index) {
    return &areas[index];
}

/* A place of an area's own axes in the world. */
static __inline__ vu0_q to_world(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    return saved[0];
}

/* Finds the middle of all players; at gets the address of sum. */
#define FIND_MIDDLE(sum, at)                                                       \
    {                                                                              \
        s32 count = 0;                                                             \
        s32 i;                                                                     \
        Player *player;                                                            \
                                                                                   \
        sum = 0;                                                                   \
        for (i = 0, player = D_00362C38[0]; i < 10; i++, player = D_00362C38[i]) { \
            at = &sum;                                                             \
            if (player != NULL) {                                                  \
                add_to(&sum, player->position);                                         \
                count++;                                                           \
            }                                                                      \
        }                                                                          \
        sum = vu0_scale_xyz(sum, vu0_float_x(1.0f / (f32)count));                  \
    }

/* A number, but not more than a limit. */
static __inline__ f32 at_most(f32 x, f32 limit) {
    return x > limit ? limit : x;
}

/* A number divided by another. */
static __inline__ f32 part_of(f32 all, f32 parts) {
    return all / parts;
}

/* Whether a place is below a height. */
static __inline__ s32 is_below(f32 z, f32 height) {
    s32 below = z < height;

    return (u8)below;
}

/* Lets a bolt of lightning run from the machine to the place it falls to. */
static __inline__ void strike(Moby *moby, Vars *vars, const vu0_q *target, f32 near, f32 far, s32 size) {
    f32 angle = rand_angle_pal();
    vu0_q from, to, offset;

    offset = vector_level_from_angle(D_00223450, near, angle);
    from = vu0_add_xyz(moby->position, offset);
    offset = vector_level_from_angle(D_00223450, far, angle_add_pal(angle, rand_range_pal(-1.5707964f, 1.5707964f)));
    to = vu0_add_xyz(*target, offset);
    ribbon_moby_request_spawn(D_002225A0, &from, &to, size, 4, 1, control_boss_arc_style, moby, object_at(&vars->body_moby), 0x7F7F2000);
}

/* Moves the boss's flying body: picks a destination by its movement state, follows it with
   limited speed and turns toward a heading; in the wreck state it falls, bounces once and shakes
   the camera. */
void control_boss_fly(Moby *moby) {
    Vars *vars = moby->pvars;
    s32 small = moby->state_type < 3;
    Moby *body = moby;
    f32 height;
    vu0_q target;

    if (!small) {
        body = vars->body_moby;
    }
    height = 4.0f;
    if (!small) {
        height = 7.0f;
    }
    target = body->position;

    switch (state_at(&vars->move_state)) {
    case 0:
    default:
        if (object_at(&vars->target_moby) != NULL) {
            vu0_q local;
            f32 reach = moby->state_type == 3 ? 18.0f : 12.0f;

            if (vars->f330) {
                f32 facing, bearing, turn;

                facing = vars->target_hero->f2EFC->yaw;
                bearing = heading_between(&object_at(&vars->target_moby)->position, &body->position);
                vars->is_watched = angle_distance(bearing, facing) < 0.5235988f;
                angle_approach_directed(&facing, bearing, 0.34906585f, 0);
                turn = angle_add_pal(angle_sub_pal(bearing, facing) * 0.333f, facing);
                target = vu0_set_xyz(target, at_angle(turn, reach));
            } else {
                target = vu0_sub_xyz(body->position, vars->target_moby->position);
                target = vu0_resize_copy_xy(target, reach);
            }
            add_to(&target, vars->target_moby->position);
            view_contains_point(&level_cuboids[0][vars->f268], &target, &local);
            if (vec_x(local) > 1.0f) {
                local = vu0_set_x(local, vu0_const_x(0x3F800000));
            }
            if (vec_x(local) < -1.0f) {
                local = vu0_set_x(local, vu0_const_x(0xBF800000));
            }
            if (vec_y(local) > 1.0f) {
                local = vu0_set_y(local, vu0_const_x(0x3F800000));
            }
            if (vec_y(local) < -1.0f) {
                local = vu0_set_y(local, vu0_const_x(0xBF800000));
            }
            local = vu0_set_w(local, vu0_w_bits(0x3F800000));
            target = to_world(local, area_at(level_cuboids[0], vars->f268)->rows);
            target = vu0_set_z(target, vu0_float_x(vars->flight_height + vu0_lane_z(*(vu0_q *)control_boss_arena_center) + height));
        }
        break;
    case 1: {
        vu0_q local = vu0_join(vu0_quad_floats(vars->offset_x * 0.7f, vars->offset_y * 0.7f), vu0_pair_const_q(0, 0x3F800000));

        target = to_world(local, area_at(level_cuboids[0], vars->f268)->rows);
        target = vu0_set_z(target, vu0_float_x(vars->flight_height + vu0_lane_z(*(vu0_q *)control_boss_arena_center) + height));
        break;
    }
    case 6: {
        s32 index = vars->f1F0;
        vu0_q middle;
        vu0_q *at;

        FIND_MIDDLE(middle, at);
        if (moby->state_type == 3 && cuboid_contains_point(at, vars->f204, 0)) {
            index = vars->f1F8;
        }
        target = level_cuboids[0][index].rows[3];
        target = vu0_set_z(target, vu0_float_x(vars->flight_height + vu0_lane_z(*(vu0_q *)control_boss_arena_center) + height));
        break;
    }
    case 5: {
        s32 index = vars->f1F4;
        vu0_q middle;
        vu0_q *at;

        FIND_MIDDLE(middle, at);
        if (moby->state_type == 3 && cuboid_contains_point(at, vars->f204, 0)) {
            index = vars->f1FC;
        }
        if (vars->f208 > -2.0f) {
            vu0_q step = vu0_scale_xyz(level_cuboids[0][index].rows[1], vu0_float_x(vars->f208));

            target = vu0_add_xyz(level_cuboids[0][index].rows[3], step);
        } else {

            if (ground_dot(level_cuboids[0][index].rows[1], vu0_sub_xyz(middle, level_cuboids[0][index].rows[3])) > 0.0f) {
                vu0_q step = level_cuboids[0][index].rows[1];

                target = vu0_sub_xyz(level_cuboids[0][index].rows[3], step);
            } else {
                vu0_q step = level_cuboids[0][index].rows[1];

                target = vu0_add_xyz(level_cuboids[0][index].rows[3], step);
            }
        }
        target = vu0_set_z(target, vu0_float_x(vars->flight_height + vu0_lane_z(*(vu0_q *)control_boss_arena_center) + height));
        break;
    }
    case 2:
        target = level_cuboids[0][vars->f268].rows[3];
        target = vu0_set_z(target, vu0_float_x(vars->flight_height + vu0_lane_z(*(vu0_q *)control_boss_arena_center) + height));
        break;
    case 3: {
        vu0_q rows[4];

        moby_joint_world_matrix_pal(vars->body_moby, 0, rows);
        vars->target_yaw = math_atan2_pal(vec_x(rows[0]), vec_y(rows[0]));
        switch (vars->f302) {
        case 0:
            target = rows[3];
            target = vu0_add_z(target, vu0_const_x(0x40000000));
            if (ground_square(moby->position, target) < 1.0f) {
                vars->f302 = 1;
                moby->state_frames = 0;
            }
            break;
        case 1: {
            f32 share;

            target = rows[3];
            share = part_of(moby->state_frames, 250.33333f);
            if (D_L15_002221D0) {
                share = 1.0f;
            }
            share = share > 1.0f ? 1.0f : share;
            share = share < 0.0f ? 0.0f : share;
            target = vu0_add_z(target, vu0_float_x((1.0f - share) * 2.0f));
            moby->position = vector_lerp(moby->position, target, share);
            if (moby->state_frames == 25) {
                strike(moby, vars, &target, 1.0f, 1.1f, 167);
            } else if (moby->state_frames == 50) {
                strike(moby, vars, &target, 0.2f, 0.8f, 200);
            } else if (moby->state_frames == 67) {
                strike(moby, vars, &target, 1.3f, 0.1f, 183);
            } else if (moby->state_frames == 133) {
                f32 half = 0.5f;

                strike(moby, vars, &target, half, half, 117);
            } else if (moby->state_frames == 183) {
                strike(moby, vars, &target, 0.4f, 0.7f, 67);
            }
            if (share >= 1.0f) {
                vars->f32C = 1.0f;
            }
            return;
        }
        }
        break;
    }
    case 4: {
        f32 fall = vec_z(vars->fall_velocity);
        f32 speed;
        f32 ground;
        f32 raise;

        vu0_store_x_star(&speed, ground_length(vars->fall_velocity));
        math_approach(&speed, 0.0f, number_at(&vars->fall_deceleration));
        vars->fall_velocity = vu0_resize_copy_xy(vars->fall_velocity, speed);
        vars->fall_velocity = vu0_set_z(vars->fall_velocity, vu0_float_x(fall - 0.006f));
        body->position = vu0_add_xyz(body->position, vars->fall_velocity);
        ground = collision_ground_height(body->position, 0, 0, 0.5f, 32.0f);
        /* FAKEMATCH: raise is 0.0f. The disc adds it to the ground, but it also has the min.s and max.s that GCC makes only
         * under -ffast-math, and under that flag cse and combine fold ground + 0.0f. The empty asm hides the value. */
        __asm__("" : "=f"(raise) : "0"(0.0f));
        ground += raise;
        if (is_below(vu0_lane_z(body->position), ground)) {
            view_cameras[0].shake_strength = 0.1f;
            view_cameras[0].shake_frames = (vars->f302 + 1) * 17;
            view_cameras[0].f2C = 0;
            if (vars->f302 == 0) {
                vars->f302 = 1;
                vars->fall_velocity = vu0_set_z(vars->fall_velocity, vu0_float_x(-vec_z(vars->fall_velocity) * 0.25f));
            } else {
                vars->fall_velocity = vu0_set_z(vars->fall_velocity, vu0_const_x(0));
                vars->f32C = 1.0f;
            }
            body->position = vu0_set_z(body->position, vu0_float_x(ground));
        }
        return;
    }
    }
    {
        vu0_q way = vu0_sub_xyz(target, body->position);
        f32 distance = length_of(way);
        f32 speed = distance * 60.0f;

        way = vu0_resize_own(way, at_most(sqrt_asm(speed), 40.0f) * 0.020000001f);
        vars->fall_velocity = vu0_scale_xyz(vars->fall_velocity, vu0_const_x(0x3F7AE148));
        way = vu0_sub_xyz(way, vars->fall_velocity);
        way = vu0_resize_own(way, 0.012f);
        vars->fall_velocity = vu0_add_xyz(vars->fall_velocity, way);
        body->position = vu0_add_xyz(body->position, vars->fall_velocity);
        if (vars->move_state != 3) {
            if (distance < 1.0f) {
                vars->f32C = 1.0f;
            } else {
                vars->f32C = 0.0f;
            }
        }
        angle_approach_accel_pal(&body->yaw, vars->target_yaw, &vars->yaw_speed, vars->turn_step, vars->turn_braking, vars->max_turn_speed, 0);
    }
}
