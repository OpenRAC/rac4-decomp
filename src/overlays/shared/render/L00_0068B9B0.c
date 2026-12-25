/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

typedef struct {
    u8 pad0[0xE8];
    f32 fE8[1];
} Volumes;

extern Volumes *D_002202F8;
extern s32 D_00223060[2];
extern f32 D_002230CC;
extern vu0_q D_0022C8C0[4];
extern vu0_q camera_basis;
extern vu0_q D_00336050[];
extern f32 func_00453958(f32);
extern f32 func_00453BA0(f32);
extern f32 func_00453C30(f32, f32);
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
   is reduced by the camera axis at `camera_basis`, and is scaled by the drift at D_00223060 when
   that factor is negative. */
f32 func_L00_0068B9B0(s32 layer) {
    f32 angle, factor, inset;
    vu0_q direction;

    direction = turned(D_00336050[layer], D_0022C8C0);
    angle = math_atan2(vec_x(direction), vec_y(direction));
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    inset = func_00453C30(angle, 1.5707964f);
    if (inset > 0.785398f) {
        inset = (1.0f - (inset - 0.785398f) / 0.785398f) * D_002202F8->fE8[layer];
    } else {
        inset = inset / 0.785398f * D_002202F8->fE8[layer];
    }
    if (angle > 4.712389f || (angle > 1.5707964f && angle < 3.1415927f)) {
        inset = -inset;
    }
    direction = unit_of(D_00336050[layer]);
    angle = func_00453BA0(func_00453958(dot(camera_basis, direction)) + 1.5707964f);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    factor = func_00453C30(angle, 3.1415927f);
    if (factor > 1.5707964f) {
        factor = 1.0f - (factor - 1.5707964f) / 1.5707964f;
    } else {
        factor = factor / 1.5707964f;
    }
    inset *= factor;
    factor = length(*(vu0_q *)D_00223060);
    factor = (factor - fabs_asm(dot(*(vu0_q *)D_00223060, camera_basis))) * D_002230CC;
    if (factor < 0.0f) {
        inset *= factor;
    }
    return inset;
}
