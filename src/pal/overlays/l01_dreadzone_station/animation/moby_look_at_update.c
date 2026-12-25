/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0xF8 - 0x36];
    f32 heading;
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0xF0 - 0xB0];
    vu0_q aim;
    u8 pad100[0x150 - 0x100];
    vu0_q velocity;
} Player;

typedef struct {
    vu0_q target;
    u8 joint0[0x74 - 0x10];
    f32 joint0_pitch;
    f32 joint0_yaw;
    u8 pad7C[0x90 - 0x7C];
    u8 joint1[0xF4 - 0x90];
    f32 joint1_pitch;
    f32 joint1_yaw;
    u8 padFC[0x110 - 0xFC];
    f32 pitch_min;
    f32 pitch_max;
    f32 yaw_min;
    f32 yaw_max;
    f32 gain;
    f32 damping;
    f32 height;
    s32 split;
    u8 pad130[0x138 - 0x130];
    f32 scale0;
    f32 scale1;
    f32 view_angle;
    f32 range;
    s32 hold_time;
    u8 flags;
    s32 wait_min;
    s32 wait_max;
    s32 timer;
    s32 hold;
    f32 pitch;
    f32 yaw;
} Look;

extern s32 D_00222C50;
extern Player *hero_pointers[];
extern s32 func_L01_005600E8(void *, void *, s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 func_00453CE8(s32 *);
extern f32 func_00472EB8(f32, f32);
extern Player *func_L00_00508A18(void);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    return length_xy(vu0_sub_xyz(*a, *b));
}

static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A turn, the other way round for a mirrored object. */
static __inline__ f32 mirrored(Moby *moby, f32 x) {
    if (moby->flags & 0x8000) {
        x = -x;
    }
    return x;
}

/* A number of frames at 60 Hz, scaled to 50 Hz. */
static __inline__ f32 pal_frames(f32 frames, f32 rate) {
    return (frames * 5.0f + 2.0f) / rate;
}

/* Turns two joint layers so a moby looks at the set point, at the hero when he is near and in view,
   or in a random direction; the angles are clamped and the point is cleared for the next frame. */
void moby_look_at_update(Moby *moby, Look *look, s32 first_joint, s32 second_joint, s32 split, s32 hero_index) {
    vu0_q delta;
    f32 yaw, pitch;
    f32 gain;
    f32 damping;

    look->split = split;
    gain = look->gain;
    damping = look->damping;
    if (!func_L01_005600E8(((u8 *)&D_00222C50), look, 16)) {
        delta = vu0_sub_xyz(look->target, moby->position);
        yaw = func_00454370(func_00454208(vec_x(delta), vec_y(delta)), moby->heading);
        pitch = -func_00454208(length_xy(delta), vec_z(delta));
    } else {
        if (((look->flags ^ 1) & 1) &&
            distance_xy(&moby->position, &func_L00_00508A18()->position) < look->range &&
            (u8)below(angle_distance(moby->heading, func_00454208(vec_x(hero_pointers[hero_index]->aim) - vec_x(moby->position), vec_y(hero_pointers[hero_index]->aim) - vec_y(moby->position))), look->view_angle)) {
            if (length(hero_pointers[hero_index]->velocity) > 0.01f) {
                look->hold = look->hold_time;
            } else {
                func_00453CE8(&look->hold);
            }
        } else if (look->hold) {
            look->hold = 0;
        }
        if (func_00453CE8(&look->timer)) {
            look->timer = (s32)pal_frames(func_00472EB8((f32)look->wait_min, (f32)look->wait_max), 6.0f);
            look->yaw = func_00472EB8(look->yaw_min, look->yaw_max);
            look->pitch = func_00472EB8(look->pitch_min, look->pitch_max);
        }
        if (look->hold && ((look->flags ^ 1) & 1)) {
            Player *player = hero_pointers[hero_index];
            f32 ground = vu0_lane_z(player->position);
            vu0_q pos = vu0_add_z(moby->position, vu0_load_x(look->height));
            vu0_q target = player->aim;
            target = vu0_add_z(target, vu0_float_x(vec_z(target) - ground));
            delta = vu0_sub_xyz(target, pos);
            yaw = func_00454370(func_00454208(vec_x(delta), vec_y(delta)), moby->heading);
            pitch = -func_00454208(length_xy(delta), vec_z(delta));
            look->yaw = yaw;
            look->pitch = pitch;
            gain *= 3.0f;
            damping *= 3.0f;
        } else {
            yaw = look->yaw;
            pitch = look->pitch;
            if ((*(s32 *)&look->flags & 2) == 0) {
                yaw = pitch = 0.0f;
            }
        }
    }
    yaw = yaw > look->yaw_max ? look->yaw_max : yaw;
    yaw = yaw < look->yaw_min ? look->yaw_min : yaw;
    pitch = pitch > -look->pitch_min ? -look->pitch_min : pitch;
    pitch = pitch < -look->pitch_max ? -look->pitch_max : pitch;
    if (look->split) {
        look->joint0_yaw = mirrored(moby, yaw * look->scale0);
        look->joint1_yaw = mirrored(moby, yaw * look->scale1);
        look->joint0_pitch = pitch * look->scale0;
        look->joint1_pitch = pitch * look->scale1;
    }
    joint_layer_update(moby, look->joint0, first_joint, gain * 1.44f, damping * 1.44f);
    joint_layer_update(moby, look->joint1, second_joint, gain * 1.44f, damping * 1.44f);
    qzero_r(&look->target);
}
