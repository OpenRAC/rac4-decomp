/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q up;
    u8 pad30[0x470 - 0x30];
} CameraView;

extern CameraView player_camera_views[];
extern f32 fast_asin(f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 cubic_hermite_scalar(f32, f32, f32, f32, f32);

static __inline__ f32 dot_xyz(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length_xyz(vu0_q v, s32 *acc) {
    vu0_q saved[2];

    saved[1] = vu0_sqrt_slot_x(vu0_sum_acc(vu0_square(v), vu0_ones(), *acc), &saved[0]);
    return vu0_read_x(saved[1]);
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Steers the camera towards sitting behind a direction and writes a virtual right-stick x. */
f32 camera_steer_stick_to_direction(u8 *camera, vu0_q *direction, f32 limit) {
    u8 *follow = *(u8 **)(camera + 0x70);
    u8 *stick = follow + 0x1E0;
    CameraView *view = &player_camera_views[*(s32 *)(camera + 0x94)];
    f32 length, angle, sign, dot, turn;
    vu0_q flat_direction, flat_arm, up;
    s32 acc;

    flat_direction = *direction;
    up = view->up;
    flat_direction = vu0_sub_xyz(flat_direction, vu0_scale_xyz(up, vu0_float_x(dot_xyz(flat_direction, up, &acc))));
    up = vu0_scale_xyz(up, vu0_float_x(dot_xyz(*(vu0_q *)(follow + 0x180), up, &acc)));
    flat_arm = vu0_sub_xyz(*(vu0_q *)(follow + 0x180), up);
    dot = dot_xyz(flat_direction, flat_arm, &acc);
    length = length_xyz(flat_direction, &acc);
    if (length == 0.0f) {
        return 0.0f;
    }
    length *= length_xyz(flat_arm, &acc);
    if (length == 0.0f) {
        return 0.0f;
    }
    angle = 1.5707964f - fast_asin(ratio(dot, length));
    sign = dot_xyz(vu0_cross_xyz(flat_direction, view->up, flat_direction), flat_arm, &acc);
    if (0.0f <= sign) {
        sign = 1.0f;
    } else {
        sign = -1.0f;
    }
    turn = angle_sub_pal(3.1415927f, angle);
    if (limit != 0.0f && limit < __builtin_fabsf(turn)) {
        return turn;
    }
    {
        f32 amount = cubic_hermite_scalar(-1.0f, 0.0f, 1.0f, 0.0f, ratio(turn, 1.5707964f));
        *(f32 *)(stick + 0x1C) = (1.0f < amount ? 1.0f : amount) * sign;
    }
    return turn;
}
