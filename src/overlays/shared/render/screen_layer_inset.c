/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xE8];
    f32 inset_amount[1];
} ScreenLayerSettings;

extern ScreenLayerSettings *active_screen_layer_settings;
extern s32 screen_layer_drift[2];
extern f32 D_002230CC;
extern vu0_q screen_layer_motion_rotation[4];
extern vu0_q camera_basis;
extern vu0_q screen_layer_motion_vectors[];
extern f32 fast_asin(f32);
extern f32 angle_wrap_floor(f32);
extern f32 fast_fmod(f32, f32);
extern f32 math_atan2(f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A point in the space of a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Works out the inset of one background layer (0 or 1) for the current view: it grows toward the
   diagonals of the layer's direction in camera space, is negative in two of the four quarters,
   is reduced by the camera axis at `camera_basis`, and is scaled by the drift at `screen_layer_drift` when
   that factor is negative. */
f32 screen_layer_inset(s32 layer) {
    f32 angle, factor, inset;
    vu0_q direction;

    direction = turned(screen_layer_motion_vectors[layer], screen_layer_motion_rotation);
    angle = math_atan2(vec_x(direction), vec_y(direction));
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    inset = fast_fmod(angle, 1.5707964f);
    if (inset > 0.785398f) {
        inset = (1.0f - (inset - 0.785398f) / 0.785398f) * active_screen_layer_settings->inset_amount[layer];
    } else {
        inset = inset / 0.785398f * active_screen_layer_settings->inset_amount[layer];
    }
    if (angle > 4.712389f || (angle > 1.5707964f && angle < 3.1415927f)) {
        inset = -inset;
    }
    direction = unit_of(screen_layer_motion_vectors[layer]);
    angle = angle_wrap_floor(fast_asin(dot(camera_basis, direction)) + 1.5707964f);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    factor = fast_fmod(angle, 3.1415927f);
    if (factor > 1.5707964f) {
        factor = 1.0f - (factor - 1.5707964f) / 1.5707964f;
    } else {
        factor = factor / 1.5707964f;
    }
    inset *= factor;
    factor = length(*(vu0_q *)screen_layer_drift);
    factor = (factor - fabs_asm(dot(*(vu0_q *)screen_layer_drift, camera_basis))) * D_002230CC;
    if (factor < 0.0f) {
        inset *= factor;
    }
    return inset;
}
