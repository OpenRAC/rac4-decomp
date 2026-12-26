/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x86];
    s16 kind;
} Source;

typedef struct {
    vu0_q position;
    u8 pad10[0x40];
    Source *source;
    u8 pad54[0x33C];
    vu0_q matrix[3];
    u8 pad3C0[0xB0];
} Cam;

typedef struct {
    f32 strength;
    f32 value;
    s32 timer;
    s32 duration;
} Shake;

extern Cam cameras[];
f32 camera_shake_angle_degrees = 2001.0f;
extern f32 angle_wrap_floor(f32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern s32 timer_tick_pal(s32 *);

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static __inline__ vu0_q quat_of_sine(vu0_q axis, f32 sine) {
    vu0_q w = vu0_w_float(sqrt_asm(1.0f - sine * sine));
    vu0_q r = vu0_resize4(axis, sine);

    return vu0_set_w(r, vu0_w_float(vec_w_r(w)));
}

/* Turns the three rows of m by the quaternion q. */
static __inline__ void spin_basis(vu0_q *m, vu0_q q) {
    vu0_q rows[3];
    vu0_q x, y, z;
    s32 state, acc;

    x = m[0];
    y = m[1];
    z = m[2];
    vu0_quat_rows(rows, q, state, acc);
    m[0] = vu0_quat_turn_row(x, state, acc);
    m[1] = vu0_quat_turn_row(y, state, acc);
    m[2] = vu0_quat_turn_row(z, state, acc);
}

/* Applies one of a player's camera shakes for this frame and counts its timer down: mode 0 moves the camera along its third axis, mode 1 along its first, mode 2 rolls it about the first axis. Camera type 6 cancels the shake. */
void camera_apply_shake(s32 player, Shake *shake, s32 mode) {
    Cam *cam = &cameras[player];
    f32 ratio, cube, elapsed, fade, angle, phase;
    vu0_q offset;

    if (cam->source && cam->source->kind == 6) {
        shake->timer = 0;
        shake->duration = 0;
    } else if (shake->timer != 0) {
        if (shake->duration < shake->timer) {
            shake->duration = shake->timer;
        }
        timer_tick_pal(&shake->timer);
        ratio = (f32)shake->timer / (f32)shake->duration;
        switch (mode) {
        case 0:
            shake->value = shake->strength * math_cos(angle_wrap_floor((f32)shake->timer * 2.0f)) * ratio * ratio;
            offset = vu0_resize_copy(cam->matrix[2], shake->value);
            cam->position = vu0_add_xyz(cam->position, offset);
            break;
        case 1:
            shake->value = shake->strength * math_cos(angle_wrap_floor((f32)shake->timer * 2.0f)) * ratio * ratio;
            offset = vu0_resize_copy(cam->matrix[0], shake->value);
            cam->position = vu0_add_xyz(cam->position, offset);
            break;
        case 2: {
            f32 rate = 50.333332f;

            cube = ratio * ratio * ratio;
            elapsed = (f32)(shake->duration - shake->timer) / rate;
            angle = camera_shake_angle_degrees * 0.017453292f;
            phase = elapsed * angle - angle * 8.0f;
            fade = elapsed * 6.0f;
            fade = fade < 1.0f ? fade : 1.0f;
            shake->value = shake->strength * math_sin(angle_wrap_floor(phase)) * cube * fade;
            spin_basis(cam->matrix, quat_of_sine(cam->matrix[0], shake->value));
            break;
        }
        }
    } else {
        shake->duration = 0;
    }
}
