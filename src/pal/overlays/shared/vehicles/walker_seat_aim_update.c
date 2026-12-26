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

/* Turns a seat aim yaw and pitch from the pad sticks, with acceleration, the invert options and
   a pitch limit of 30 degrees. Returns the pad. */
u8 *walker_seat_aim_update(void *moby, u8 *vars, u8 *hero, f32 *yaw, f32 *yaw_velocity, f32 *pitch, f32 *pitch_velocity, s32 fast) {
    u8 *pad;
    f32 k25, k21, k22, k24, k23, a, b, c;
    f32 pitch_input, yaw_input;
    f32 target_velocity;
    f32 r;
    s32 player_index;
    s32 k;

    pad = *(u8 **)(hero + 0x2F00);
    if (fast != 0) {
        k25 = 0.0100530973f;
        k21 = 0.0402123891f;
        k22 = 0.0418879054f;
        k24 = -0.52359879f;
        k23 = 0.52359879f;
        a = 0.00376991136f;
        b = 0.00307177962f;
        c = 0.251327425f;
    } else {
        k25 = 0.00698131742f;
        k21 = 0.0349065885f;
        k22 = 0.0279252697f;
        k24 = -0.52359879f;
        k23 = 0.52359879f;
        a = 0.00349065871f;
        b = 0.00279252697f;
        c = 0.174532935f;
    }
    if (*(s16 *)(hero + 0x3BA) != 0) {
        pitch_input = 0.0f;
        yaw_input = pitch_input;
    } else {
        yaw_input = -*(f32 *)(pad + 0x100);
        pitch_input = *(f32 *)(pad + 0x104);
        if (vars[0x2F0] == 0 || fast == 0) {
            yaw_input -= *(f32 *)(pad + 0x108);
            pitch_input += *(f32 *)(pad + 0x10C);
        }
        player_index = *(s32 *)(hero + 0x2F10);
        k = game_settings.camera_modes[player_index];
        yaw_input = MAX(MIN(yaw_input, 1.0f), -1.0f);
        pitch_input = MAX(MIN(pitch_input, 1.0f), -1.0f);
        if (camera_invert_pitch[k][player_index] != 0) {
            pitch_input = -pitch_input;
        }
        if (k != 0 && camera_invert_yaw[k][player_index] != 0) {
            yaw_input = -yaw_input;
        }
    }
    target_velocity = yaw_input * c;
    if (target_velocity == 0.0f && __builtin_fabsf(*yaw_velocity) < b) {
        *yaw_velocity = 0.0f;
    } else {
        math_velocity_approach_accel(yaw_velocity, target_velocity, a, b, c);
    }
    *yaw = angle_add_pal(*yaw, *yaw_velocity);
    target_velocity = pitch_input * k22;
    if (target_velocity > 0.0f) {
        speed_clamp_to_braking_distance(&target_velocity, k23 - *(f32 *)(vars + 0x2FC), k21);
    } else {
        speed_clamp_to_braking_distance(&target_velocity, k24 - *(f32 *)(vars + 0x2FC), k21);
    }
    if (target_velocity == 0.0f && __builtin_fabsf(*pitch_velocity) < k21) {
        *pitch_velocity = 0.0f;
    } else {
        math_velocity_approach_accel(pitch_velocity, target_velocity, k25, k21, k22);
    }
    r = angle_add_pal(*pitch, *pitch_velocity);
    *pitch = MAX(k24, MIN(k23, r));
    return pad;
}
