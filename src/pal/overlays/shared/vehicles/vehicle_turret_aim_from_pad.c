/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct GameSettings {
    u8 pad0[0xA8];
    u8 camera_modes[0x10];
} GameSettings;
extern GameSettings game_settings;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];

extern void math_velocity_approach_accel(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern f32 angle_add_pal(f32, f32);
extern void speed_clamp_to_braking_distance(f32 *, f32, f32);

/* Smooth the two input axes and limit the vertical angle. */
u8 *vehicle_turret_aim_from_pad(void *arg0, u8 *arg1, u8 *hero, f32 *yaw, f32 *yaw_speed, f32 *pitch, f32 *pitch_speed)
{
    u8 *pad;
    f32 k25, k21, max_pitch_speed, min_pitch, max_pitch, a, b, max_yaw_speed;
    f32 stick_pitch, stick_yaw;
    f32 tmp;
    f32 r;
    s32 idx;
    s32 k;

    pad = *(u8 **)(hero + 0x2F00);
    k25 = 0.00698131742f;
    k21 = 0.0349065885f;
    max_pitch_speed = 0.0279252697f;
    min_pitch = -0.52359879f;
    max_pitch = 1.04719758f;
    a = 0.00349065871f;
    b = 0.00279252697f;
    max_yaw_speed = 0.174532935f;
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
        stick_yaw = MAX(MIN(stick_yaw, 1.0f), -1.0f);
        stick_pitch = MAX(MIN(stick_pitch, 1.0f), -1.0f);
        if (camera_invert_pitch[k][idx] != 0) {
            stick_pitch = -stick_pitch;
        }
        if (camera_invert_yaw[k][idx] != 0) {
            stick_yaw = -stick_yaw;
        }
    }
    tmp = stick_yaw * max_yaw_speed;
    if (tmp == 0.0f && __builtin_fabsf(*yaw_speed) < b) {
        *yaw_speed = 0.0f;
    } else {
        math_velocity_approach_accel(yaw_speed, tmp, a, b, max_yaw_speed);
    }
    *yaw = angle_add_pal(*yaw, *yaw_speed);
    tmp = stick_pitch * max_pitch_speed;
    if (tmp > 0.0f) {
        speed_clamp_to_braking_distance(&tmp, max_pitch - *(f32 *)(arg1 + 0x274), k21);
    } else {
        speed_clamp_to_braking_distance(&tmp, min_pitch - *(f32 *)(arg1 + 0x274), k21);
    }
    if (tmp == 0.0f && __builtin_fabsf(*pitch_speed) < k21) {
        *pitch_speed = 0.0f;
    } else {
        math_velocity_approach_accel(pitch_speed, tmp, k25, k21, max_pitch_speed);
    }
    r = angle_add_pal(*pitch, *pitch_speed);
    *pitch = MAX(min_pitch, MIN(max_pitch, r));
    return pad;
}
