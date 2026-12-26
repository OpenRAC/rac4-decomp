/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct GameSettings {
    u8 pad0[0xA8];
    u8 camera_modes[0x10];
} GameSettings;

extern GameSettings game_settings;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];

extern void math_velocity_approach_accel(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern f32 angle_add(f32, f32);
extern void speed_clamp_to_braking_distance(f32 *, f32, f32);

/* Turns a turret from the hero's pad sticks: eases the yaw and pitch speeds toward the stick,
   applies them to the two angles and holds pitch between -30 and 60 degrees. Applies the pitch
   and roll inversion settings and returns the pad. */
u8 *vehicle_turret_aim_from_pad(void *arg0, u8 *arg1, u8 *hero, f32 *yaw, f32 *yaw_speed, f32 *pitch, f32 *pitch_speed) {
    u8 *pad;
    f32 min_pitch = -0.5235987901687622f;
    f32 max_pitch = 1.0471975803375244f;
    f32 stick_pitch, stick_yaw;
    f32 tmp;
    f32 max_yaw_speed = 0.1454441100358963f;
    f32 max_pitch_speed = 0.02327105775475502f;
    f32 r;
    s32 idx;
    s32 k;

    pad = *(u8 **)(hero + 0x2F00);
    if (*(s16 *)(hero + 0x3BA) != 0) {
        stick_pitch = 0.0f;
        stick_yaw = stick_pitch;
    } else {
        stick_yaw = -*(f32 *)(pad + 0x100);
        stick_pitch = *(f32 *)(pad + 0x104);
        stick_yaw -= *(f32 *)(pad + 0x108);
        stick_pitch += *(f32 *)(pad + 0x10C);
        idx = *(s32 *)(hero + 0x2F10);
        k = game_settings.camera_modes[idx];
        stick_yaw = stick_yaw < 1.0f ? stick_yaw : 1.0f;
        stick_yaw = stick_yaw > -1.0f ? stick_yaw : -1.0f;
        stick_pitch = stick_pitch < 1.0f ? stick_pitch : 1.0f;
        stick_pitch = stick_pitch > -1.0f ? stick_pitch : -1.0f;
        if (camera_invert_pitch[k][idx] != 0) {
            stick_pitch = -stick_pitch;
        }
        if (camera_invert_yaw[k][idx] != 0) {
            stick_yaw = -stick_yaw;
        }
    }
    tmp = stick_yaw * max_yaw_speed;
    if (tmp == 0.0f && __builtin_fabsf(*yaw_speed) < 0.0019392548128962517f) {
        *yaw_speed = 0.0f;
    } else {
        math_velocity_approach_accel(yaw_speed, tmp, 0.0024240685161203146f, 0.0019392548128962517f, max_yaw_speed);
    }
    *yaw = angle_add(*yaw, *yaw_speed);
    tmp = stick_pitch * max_pitch_speed;
    if (tmp > 0.0f) {
        speed_clamp_to_braking_distance(&tmp, max_pitch - *(f32 *)(arg1 + 0x274), 0.024240685626864433f);
    } else {
        speed_clamp_to_braking_distance(&tmp, min_pitch - *(f32 *)(arg1 + 0x274), 0.024240685626864433f);
    }
    if (tmp == 0.0f && __builtin_fabsf(*pitch_speed) < 0.024240685626864433f) {
        *pitch_speed = 0.0f;
    } else {
        math_velocity_approach_accel(pitch_speed, tmp, 0.004848137032240629f, 0.024240685626864433f, max_pitch_speed);
    }
    r = angle_add(*pitch, *pitch_speed);
    r = max_pitch < r ? max_pitch : r;
    r = min_pitch > r ? min_pitch : r;
    *pitch = r;
    return pad;
}
