/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q up;
    u8 pad30[0x470 - 0x30];
} CameraView;

typedef struct {
    u8 pad0[0x1C];
    f32 x;
} Stick;

typedef struct {
    u8 pad0[0x180];
    vu0_q arm;
    u8 pad190[0x1E0 - 0x190];
    Stick stick;
} Follow;

typedef struct {
    u8 pad0[0x70];
    Follow *follow;
    u8 pad74[0x94 - 0x74];
    s32 view;
} Camera;

extern CameraView player_camera_views[];
extern f32 fast_asin(f32);
extern f32 angle_sub(f32, f32);
extern f32 cubic_hermite_scalar(f32, f32, f32, f32, f32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* The dot product of two vectors, its sum left in a slot. A macro, so that all sums of the function share one ACC. */
#define DOT(slot, a, b, ones, acc)                                \
    __extension__({                                               \
        vu0_q dot_ = vu0_sum_acc(vu0_mul(a, b), ones, acc);       \
        slot = dot_;                                              \
        vu0_read_x(dot_);                                         \
    })

/* The length of a vector, its square and the length itself left in two slots. */
#define LENGTH(square, length, v, ones, acc)                      \
    __extension__({                                               \
        vu0_q sum_ = vu0_sum_acc(vu0_square(v), ones, acc);       \
        vu0_q root_;                                              \
        square = sum_;                                            \
        root_ = vu0_root(sum_);                                   \
        length = root_;                                           \
        vu0_read_x(root_);                                        \
    })

/* Steers the camera towards the place behind a direction: writes a stick position from -1 to 1 that turns it there and
 * returns the angle that is left. Nothing is written when the angle is over the limit. */
f32 camera_steer_stick_to_direction(Camera *camera, vu0_q *direction, f32 limit) {
    vu0_q saved[3];
    vu0_q flat_direction, flat_arm, up;
    Follow *follow = camera->follow;
    Stick *stick = &follow->stick;
    CameraView *view = &player_camera_views[camera->view];
    f32 turn = 0.0f;
    f32 length, angle, side, dot;
    s32 acc;

    flat_direction = *direction;
    up = view->up;
    flat_direction = vu0_sub_xyz(flat_direction, vu0_scale_xyz(up, vu0_float_x(DOT(saved[0], flat_direction, up, vu0_ones(), acc))));
    up = vu0_scale_xyz(up, vu0_float_x(DOT(saved[0], follow->arm, up, vu0_ones(), acc)));
    flat_arm = follow->arm;
    flat_arm = vu0_sub_xyz(flat_arm, up);
    dot = DOT(saved[0], flat_direction, flat_arm, vu0_ones(), acc);
    length = LENGTH(saved[1], saved[2], flat_direction, vu0_ones(), acc);
    if (length == 0.0f) {
        return 0.0f;
    }
    length *= LENGTH(saved[0], saved[1], flat_arm, vu0_ones(), acc);
    if (length == 0.0f) {
        return turn;
    }
    angle = 1.5707964f - fast_asin(dot / length);
    side = DOT(saved[0], vu0_cross_xyz(flat_direction, view->up, flat_direction), flat_arm, vu0_ones(), acc);
    if (0.0f <= side) {
        side = 1.0f;
    } else {
        side = -1.0f;
    }
    turn = angle_sub(3.1415927f, angle);
    if (limit != 0.0f && limit < __builtin_fabsf(turn)) {
        return turn;
    }
    {
        f32 amount = cubic_hermite_scalar(-1.0f, 0.0f, 1.0f, 0.0f, ratio(turn, 1.5707964f));

        stick->x = (1.0f < amount ? 1.0f : amount) * side;
    }
    return turn;
}
