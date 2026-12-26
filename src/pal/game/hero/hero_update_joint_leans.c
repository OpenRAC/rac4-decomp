/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 x, y, z;
    u8 padC[0x44 - 0xC];
    f32 gain;
    f32 damping;
    u8 pad4C[0xB0 - 0x4C];
} JointSpring;

typedef struct {
    JointSpring root;
    JointSpring waist;
    JointSpring chest;
    JointSpring neck;
    JointSpring others[4];
    JointSpring leftClavicle;
    JointSpring rightClavicle;
} JointSprings;

typedef struct {
    u8 pad0[0xB8];
    f32 yaw;
    u8 padBC[0x150 - 0xBC];
    vu0_q velocity;
    u8 pad160[0x1B4 - 0x160];
    f32 ownSpeed;
    u8 pad1B8[0x370 - 0x1B8];
    s32 stateTimer;
    u8 pad374[0x5E0 - 0x374];
    f32 strafeDirection[4];
    u8 pad5F0[4];
    s16 strafing;
    u8 strafingBack;
    u8 pad5F7;
    f32 strafeHeading;
    u8 pad5FC[0x880 - 0x5FC];
    JointSprings joints;
    u8 padF60[0x17A0 - 0xF60];
    f32 moveAngle;
    f32 yawRate;
    f32 turnLeft;
    u8 pad17AC[0x1AE0 - 0x17AC];
    s32 cameraMode;
    u8 pad1AE4[0x1C8F - 0x1AE4];
    u8 skidding;
    u8 pad1C90[0x25C4 - 0x1C90];
    f32 timeScale;
    u8 pad25C8[4];
    s32 state;
    s32 substate;
    s32 stateType;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 onSurface;
    u8 pad265A[0x2671 - 0x265A];
    u8 holdType;
    u8 pad2672[0x2E08 - 0x2672];
    f32 stickLength;
    u8 pad2E0C[0x2F00 - 0x2E0C];
    s32 pad;
} Hero;

typedef struct {
    f32 value;
} Rate;

extern Rate hero_motion_rate_scale;
extern Rate seconds_per_frame;
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_get_held_weapon_id(Hero *);
extern f32 hero_local_heading(Hero *, const f32 *, s32);

/* A rate times a factor, for the length of the frame. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 timeScale) {
    return rate * factor * timeScale;
}

/* A value kept between two limits. */
static __inline__ f32 clamp(f32 value, f32 low, f32 high) {
    value = value > high ? high : value;
    return value < low ? low : value;
}

/* Sets how hard the root is pulled to its target and how much it is damped. */
static __inline__ void set_root_gains(Hero *hero, f32 gain, f32 damping) {
    hero->joints.root.gain = gain;
    hero->joints.root.damping = damping;
}

/* The same for the waist. */
static __inline__ void set_waist_gains(Hero *hero, f32 gain, f32 damping) {
    hero->joints.waist.gain = gain;
    hero->joints.waist.damping = damping;
}

/* The same for the chest. */
static __inline__ void set_chest_gains(Hero *hero, f32 gain, f32 damping) {
    hero->joints.chest.gain = gain;
    hero->joints.chest.damping = damping;
}

/* The same for the neck. */
static __inline__ void set_neck_gains(Hero *hero, f32 gain, f32 damping) {
    hero->joints.neck.gain = gain;
    hero->joints.neck.damping = damping;
}

/* The same for the left clavicle. */
static __inline__ void set_left_clavicle_gains(Hero *hero, f32 gain, f32 damping) {
    hero->joints.leftClavicle.gain = gain;
    hero->joints.leftClavicle.damping = damping;
}

/* The same for the right clavicle. */
static __inline__ void set_right_clavicle_gains(Hero *hero, f32 gain, f32 damping) {
    hero->joints.rightClavicle.gain = gain;
    hero->joints.rightClavicle.damping = damping;
}

/* Turns the hero's joints on top of the animation: the strafe turns the root to its heading, and the walk, the glide and the jumps lean the body by the turn. */
void hero_update_joint_leans(Hero *hero) {
    if ((hero->strafing != 0 || (hero->cameraMode == 1 && pad_pressed_within(40, 2, 0, hero->pad) != 0
            && hero_get_held_weapon_id(hero) != 1 && hero_get_held_weapon_id(hero) != 15))
        && hero->state != 16 && hero->stickLength > 0.15f && hero->state != 11 && hero->state != 100 && hero->state != 103
        && hero->strafingBack == 0) {
        f32 lean;

        hero->joints.root.gain = paced(hero_motion_rate_scale.value, 0.037f, hero->timeScale);
        hero->joints.root.damping = paced(hero_motion_rate_scale.value, 0.27f, hero->timeScale);
        hero->joints.waist.gain = paced(hero_motion_rate_scale.value, 0.025f, hero->timeScale);
        hero->joints.waist.damping = paced(hero_motion_rate_scale.value, 0.27f, hero->timeScale);
        if (hero->onSurface != 0) {
            lean = hero_local_heading(hero, hero->strafeDirection, 0);
        } else {
            lean = angle_sub_pal(hero->strafeHeading, hero->yaw);
        }
        hero->joints.root.z = lean;
        hero->joints.waist.z = -lean;
        return;
    }
    if (hero->state == 2) {
        set_root_gains(hero, 0.04f, 0.2f);
        set_waist_gains(hero, 0.04f, 0.2f);
        set_chest_gains(hero, 0.04f, 0.2f);
        set_neck_gains(hero, 0.02f, 0.2f);
        if (hero->substate == 1) {
            f32 limit;
            f32 lean = hero->yawRate * 17.0f;
            f32 size;

            limit = fabs_asm(hero->turnLeft);
            lean = lean > 1.4f ? 1.4f : lean;
            lean = lean < -1.4f ? -1.4f : lean;
            lean = lean > limit * 3.0f ? limit * 3.0f : lean;
            lean = lean < -limit * 3.0f ? -limit * 3.0f : lean;
            if (hero->skidding != 0) {
                lean = lean > 1.1f ? 1.1f : lean;
                lean = lean < -1.1f ? -1.1f : lean;
                set_waist_gains(hero, paced(hero_motion_rate_scale.value, 0.055f, hero->timeScale), paced(hero_motion_rate_scale.value, 0.3f, hero->timeScale));
                set_neck_gains(hero, paced(hero_motion_rate_scale.value, 0.07f, hero->timeScale), paced(hero_motion_rate_scale.value, 0.3f, hero->timeScale));
                lean = lean > limit ? limit : lean;
                lean = lean < -limit ? -limit : lean;
            }
            hero->joints.root.x = -lean * 0.11f;
            if (hero->skidding != 0) {
                hero->joints.root.x *= 0.25f;
            }
            hero->joints.root.x *= clamp(hero->ownSpeed / (paced(seconds_per_frame.value, 5.7f, hero->timeScale)), 0.0f, 1.0f);
            hero->joints.waist.z = lean * 0.31f;
            if (hero->skidding != 0) {
                hero->joints.waist.z = 0.0f;
            }
            size = fabs_asm(lean);
            hero->joints.chest.x = lean * -0.15f;
            hero->joints.neck.y = size * -0.15f;
            hero->joints.neck.z = lean * 0.7f;
            hero->joints.neck.x = size * 0.16f;
        } else {
            f32 turn = hero->turnLeft;
            f32 lean;

            if (hero->stickLength < 0.8f && hero->stateTimer < 33) {
                math_approach(&turn, 0.0f, (f32)(33 - hero->stateTimer) * 0.08726646f);
            }
            lean = turn * 0.5f;
            lean = lean > 0.8f ? 0.8f : lean;
            lean = lean < -0.8f ? -0.8f : lean;
            lean = lean * fabs_asm(lean) * 1.25f;
            hero->joints.waist.z = lean;
            hero->joints.neck.z = lean;
            hero->joints.neck.y = fabs_asm(lean) * 0.25f;
        }
    } else if (hero->state == 8) {
        f32 lean;

        set_root_gains(hero, 0.008f, 0.08f);
        set_waist_gains(hero, 0.015f, 0.08f);
        set_chest_gains(hero, 0.015f, 0.08f);
        set_neck_gains(hero, 0.008f, 0.1f);
        lean = clamp(hero->turnLeft * 1.6f, -1.25f, 1.25f);
        hero->joints.root.x = clamp(-lean * 0.52f, -0.28f, 0.28f);
        hero->joints.waist.z = lean * 0.58f;
        hero->joints.chest.x = lean * -0.28f;
        hero->joints.neck.z = clamp(lean * 1.2f, -0.6f, 0.6f);
        hero->joints.neck.y = clamp(fabs_asm(lean) * 0.2f, -0.2f, 0.2f);
        hero->joints.neck.x = fabs_asm(lean) * 0.16f;
    } else if (hero->state == 132) {
        f32 lean;
        f32 swing;
        s32 left;
        s32 right;

        set_root_gains(hero, 0.017f, 0.33f);
        set_waist_gains(hero, 0.015f, 0.25f);
        set_chest_gains(hero, 0.015f, 0.25f);
        set_neck_gains(hero, 0.008f, 0.25f);
        lean = clamp(hero->turnLeft * 0.7f, -1.2f, 1.2f);
        hero->joints.root.x = clamp(-lean * 0.52f, -0.28f, 0.28f);
        hero->joints.waist.z = lean * 0.58f;
        hero->joints.chest.x = lean * -0.28f;
        hero->joints.neck.z = clamp(lean * 1.2f, -0.6f, 0.6f);
        hero->joints.neck.x = fabs_asm(lean) * 0.16f;
        hero->joints.root.y = angle_add_pal(hero->joints.root.y, -0.12217305f);
        if (hero->stickLength > 0.1f) {
            f32 angle = angle_sub_pal(hero->moveAngle, hero->yaw);
            f32 tilt = hero->stickLength * 0.61086524f;

            hero->joints.root.x = -math_sin(angle) * tilt;
            hero->joints.root.y = angle_add_pal(hero->joints.root.y, math_cos(angle) * tilt);
            hero->joints.root.x = clamp(hero->joints.root.x, -0.47123888f, 0.47123888f);
            hero->joints.root.y = clamp(hero->joints.root.y, -0.47123888f, 0.47123888f);
        }
        set_left_clavicle_gains(hero, 0.025f, 0.37f);
        set_right_clavicle_gains(hero, 0.025f, 0.37f);
        left = 1;
        right = 1;
        if (hero->holdType == 1) {
            right = 0;
        } else if (hero->holdType == 2) {
            left = 0;
            right = 0;
        }
        swing = angle_add_pal(vu0_lane_z(hero->velocity) * 5.0f, 0.29670596f);
        if (left) {
            hero->joints.leftClavicle.z = -0.34906584f;
            hero->joints.leftClavicle.x = clamp(-swing, -0.61086524f, 0.61086524f);
        }
        if (right) {
            hero->joints.rightClavicle.z = 0.34906584f;
            hero->joints.rightClavicle.x = clamp(swing, -0.61086524f, 0.61086524f);
        }
        hero->joints.neck.y = clamp(-vu0_lane_z(hero->velocity) * 7.7f, -0.6457718f, 0.6457718f);
    } else if (hero->stateType == 2 || hero->stateType == 4) {
        f32 lean;

        set_root_gains(hero, 0.04f, 0.2f);
        set_waist_gains(hero, 0.04f, 0.2f);
        set_chest_gains(hero, 0.04f, 0.2f);
        set_neck_gains(hero, 0.02f, 0.2f);
        lean = clamp(hero->turnLeft, -1.4f, 1.4f);
        hero->joints.waist.z = lean * 0.29f;
        hero->joints.chest.x = lean * -0.27f;
        hero->joints.neck.z = lean * 0.87f;
    }
}
