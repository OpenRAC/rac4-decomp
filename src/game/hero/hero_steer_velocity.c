/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0000[0x130];
    vu0_q velocity;
    u8 pad0140[0x1B4 - 0x140];
    f32 f1B4;
    f32 forward_speed;
    u8 pad01BC[0x226 - 0x1BC];
    u8 f226;
    u8 pad0227[0x2FA - 0x227];
    s16 f2FA;
    u8 pad02FC[0x5F4 - 0x2FC];
    s16 strafe_timer;
    u8 pad05F6[0x1780 - 0x5F6];
    f32 target_speed;
    f32 speed;
    u8 pad1788[0x1790 - 0x1788];
    vu0_q direction;
    f32 heading;
    u8 pad17A4[0x1AE0 - 0x17A4];
    s32 view_mode;
    u8 pad1AE4[0x1D94 - 0x1AE4];
    s16 jump_wall_ahead;
    u8 pad1D96[0x1E60 - 0x1D96];
    vu0_q push_velocity;
    u8 pad1E70[0x25C4 - 0x1E70];
    f32 scale;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 gravity_mode;
    u8 pad265A[0x2F00 - 0x265A];
    s32 pad;
} Hero;

extern f32 seconds_per_frame;

extern f32 hero_dot_facing(Hero *, vu0_q);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern void hero_set_ground_length(Hero *, vu0_q *, vu0_q *, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 func_00515718(Hero *);

/* The length of a vector on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The dot product of two vectors over x and y. */
static __inline__ f32 dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(a, b));
    return vu0_read_x(saved[0]);
}

/* The dot product of two vectors over x, y and z. */
static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* A vector of the given length along an angle on the ground plane. */
static __inline__ vu0_q flat(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* While strafing, and unless the state is 16, sets the speed to the value at 0x1B4. */
static __inline__ void use_air_speed(Hero *hero) {
    if (hero->strafe_timer != 0 || (hero->view_mode == 1 && pad_pressed_within(40, 2, 0, hero->pad) != 0 && func_00515718(hero) != 1
                            && func_00515718(hero) != 15)) {
        if (hero->state != 16) hero->speed = hero->f1B4;
    }
}

/* Steers the hero's velocity to the speed and the direction he should have, by at most max_change a frame and up to three
 * times that when he turns round. Under tilted gravity it works in the plane he stands on. */
void hero_steer_velocity(Hero *hero, f32 max_change) {
    vu0_q goal, direction, current;
    switch (hero->gravity_mode) {
    case 0: {
        f32 angle = hero->heading;
        f32 turn, speed, goal_length, length;

        speed = hero->target_speed;
        if (hero->state_type == 4 && hero->jump_wall_ahead != 0 && hero->f226 != 0) {
            f32 step = seconds_per_frame * 5.0f;

            speed = step * hero->scale;
        }
        if (hero->f2FA != 0 && hero->state == 14) speed = fmin_asm(speed, seconds_per_frame * hero->scale);
        goal = vu0_set_xyz(goal, flat(angle, speed));
        goal = vu0_copy_z(goal, hero->velocity);
        turn = -dot_xy(hero->velocity, goal);
        goal_length = length_xy(goal);
        length = length_xy(hero->velocity);
        if (goal_length == 0.0f || length == 0.0f) {
            turn = 0.0f;
        } else {
            turn /= goal_length;
            turn /= length;
        }
        if (hero->state == 143) {
            turn += 0.5f;
        } else {
            turn += 1.0f;
            turn *= 1.5f;
        }
        turn = turn < 3.0f ? turn : 3.0f;
        turn = turn > 1.0f ? turn : 1.0f;
        goal = vu0_sub_xyz(goal, hero->velocity);
        max_change *= turn;
        if (max_change < length_xy(goal)) goal = vu0_resize_xy(&goal, max_change);
        hero->velocity = vu0_add_xyz(hero->velocity, goal);
        hero->speed = hero->forward_speed - hero_dot_facing(hero, hero->push_velocity);
        use_air_speed(hero);
        break;
    }
    case 1:
    case 2: {
        f32 turn, speed, goal_length, length;
        direction = hero->direction;
        speed = hero->target_speed;
        hero_set_point_height(hero, &goal, &direction, 0.0f);
        goal = vu0_resize_at(&goal, speed);
        hero_set_point_height(hero, &current, &hero->velocity, 0.0f);
        turn = -dot_xyz(current, goal);
        goal_length = hero_get_ground_speed(hero, &goal);
        length = hero_get_ground_speed(hero, &hero->velocity);
        if (goal_length == 0.0f || length == 0.0f) {
            turn = 0.0f;
        } else {
            turn /= goal_length;
            turn /= length;
        }
        turn += 1.0f;
        turn *= 1.5f;
        turn = turn < 3.0f ? turn : 3.0f;
        turn = turn > 1.0f ? turn : 1.0f;
        goal = vu0_sub_xyz(goal, hero->velocity);
        hero_set_point_height(hero, &goal, &goal, 0.0f);
        max_change *= turn;
        if (max_change < hero_get_ground_speed(hero, &goal)) hero_set_ground_length(hero, &goal, &goal, max_change);
        hero->velocity = vu0_add_xyz(hero->velocity, goal);
        hero->speed = hero->forward_speed;
        use_air_speed(hero);
        break;
    }
    default:
        return;
    }
}
