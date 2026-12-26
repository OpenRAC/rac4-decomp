/* cflags: -mvu0-use-vf0-vf4 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 side;
    f32 rise;
    f32 back;
    f32 speed;
    f32 carry;
    f32 stretch;
    s32 pad18;
    f32 width;
    f32 endWidth;
    s32 fadeIn;
    s32 lifeMin;
    s32 lifeMax;
    s32 fadeOut;
    s32 colorFrom;
    s32 colorTo;
} Spray;

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
    u8 pad260[8];
    f32 turn;
    u8 pad26C[0x84];
    f32 throttle;
} Drive;

typedef struct {
    u8 pad000[0x2D0];
    Drive *drive;
    u8 pad2D4[0xC];
    f32 lean;
    u8 pad2E4[0x2F];
    u8 wheels;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q m[4];
} Moby;

extern s32 game_frame_count;
extern s32 is_multiplayer;
s32 thruster_hip_joints_l04[2] = {4, 5};
s32 thruster_leg_joints[2] = {6, 7};
extern vu0_q hover_vehicle_wheel_spray_points[];
vu0_q *hover_vehicle_wheel_spray_points_ptr = hover_vehicle_wheel_spray_points;
extern Spray hover_vehicle_wheel_spray_settings[];

extern s32 color_mix_pal(s32, s32, f32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 func_004F9738(void);
extern void particle_spawn_blended_class_2(vu0_q *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* Makes a vector longer or shorter. */
static inline void scaleBy(vu0_q *v, f32 scale) {
    *v = vu0_scale_xyz(*v, vu0_float_x(scale));
}

/* A part of a limit. */
static inline f32 part(f32 value, f32 limit) {
    return value / limit;
}

/* Sets the last lane of a vector. */
static inline void setW(vu0_q *v, const f32 *w) {
    *v = vu0_set_w(*v, vu0_load_w(*w));
}

/* Throws up spray behind the wheels of one side that touch the ground, more the faster the vehicle drives, leans and turns. */
void hover_vehicle_spawn_wheel_spray(Moby *moby) {
    Vars *vars = moby->vars;
    Drive *drive = vars->drive;
    s32 wheels = vars->wheels & 0xF;
    f32 drift, speed, strength;
    s32 level, set, side;
    Spray *spray;
    vu0_q point;

    if (wheels == 0) {
        return;
    }
    level = func_004F9738();
    drift = part(fabs_asm(drive->throttle), 0.40000004f);
    speed = drift + fabs_asm(vars->lean) * 150.0f;
    speed = speed < 1.0f ? speed : 1.0f;
    speed = speed > 0.0f ? speed : 0.0f;
    strength = speed + fabs_asm(drive->turn) * 20.0f;
    drift = drift < 1.0f ? drift : 1.0f;
    drift = drift > 0.0f ? drift : 0.0f;
    if (strength < 0.01f) {
        return;
    }
    strength = strength < 1.0f ? strength : 1.0f;
    switch (level) {
    case 2:
    case 3:
        return;
    case 1:
        set = 1;
        break;
    default:
        set = 0;
        break;
    }
    spray = &hover_vehicle_wheel_spray_settings[set];
    if (is_multiplayer == 1) {
        if (game_frame_count & 1) {
            return;
        }
        side = (game_frame_count & 2) >> 1;
    } else {
        side = game_frame_count & 1;
    }
    if ((wheels >> side) & 1) {
        if ((wheels >> (side + 2)) & 1) {
            vu0_q front;
            vu0_q rear;

            moby_joint_world_position_pal(moby, thruster_hip_joints_l04[side], &front);
            moby_joint_world_position_pal(moby, thruster_leg_joints[side], &rear);
            rear = vu0_turn_point(hover_vehicle_wheel_spray_points_ptr[side], moby->m, rear);
            point = vector_lerp(rear, front, drift);
        } else {
            moby_joint_world_position_pal(moby, thruster_hip_joints_l04[side], &point);
        }
    } else if ((wheels >> (side + 2)) & 1) {
        moby_joint_world_position_pal(moby, thruster_leg_joints[side], &point);
    } else {
        return;
    }
    {
        vu0_q *m = moby->m;
        vu0_q shift;
        vu0_q base;
        f32 rate;
        vu0_q velocity;
        vu0_q end;
        vu0_q place;
        s32 color;

        shift = vu0_scale_xyz(m[1], vu0_float_x(rand_range_pal(-spray->side, spray->side)));
        place = vu0_add_xyz(point, shift);
        base = vu0_add_xyz(vu0_neg_xyz(moby->m[0]), vu0_scale_xyz(m[2], vu0_load_x(spray->back)));
        velocity = vu0_add_xyz(base, vu0_scale_xyz(m[1], vu0_float_x(rand_range_pal(-spray->rise, spray->rise))));
        rate = spray->speed * 0.020000001f;
        scaleBy(&velocity, rate * speed);
        velocity = vu0_add_xyz(velocity, vu0_scale_xyz(drive->velocity, vu0_load_x(spray->carry)));
        end = vu0_scale_xyz(velocity, vu0_load_x(spray->stretch));
        color = color_mix_pal(spray->colorFrom, spray->colorTo, rand_range_pal(0.0f, 1.0f));
        color = color_mix_pal((color & 0xFFFFFF) | 0xF, color, strength);
        setW(&velocity, &spray->width);
        setW(&end, &spray->endWidth);
        particle_spawn_blended_class_2(&place, &velocity, &end, color, (color & 0xFFFFFF) | 0xF, (spray->fadeIn * 5 + 2) / 6, rand_int_pal((spray->lifeMin * 5 + 2) / 6, (spray->lifeMax * 5 + 2) / 6), (spray->fadeOut * 5 + 2) / 6, -1);
    }
}
