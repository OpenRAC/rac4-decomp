/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x4C];
    f32 pan;
} Sound;

extern vu0_q D_0022A010[];
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* The horizontal length of a vector. */
static __inline__ f32 length_xy(vu0_q v, vu0_q *saved) {
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The direction of a place round the camera in degrees, for the stereo sound. If away is short the direction moves by at
 * most 0.2 from the last one. away is read before it is set, as on the disc: whatever its slot holds. */
s32 sound_compute_pan_angle(Sound *sound, vu0_q *place) {
    vu0_q view[4];
    vu0_q centre[1];
    vu0_q one;
    vu0_q saved[2];
    vu0_q away;
    vu0_q p, q;
    f32 angle;
    f32 delta;
    s32 acc;

    one = vu0_w_bits_q(0x3F800000);
    vu0_transpose_unit(view, D_0022A010);
    p = vu0_neg_xyz(D_0022A010[-0x39]);
    p = vu0_set_w(p, one);
    q = vu0_set_w(*place, one);
    p = vu0_turn4_row(p, view[0], view[1], view[2], view[3], acc);
    centre[0] = p;
    view[3] = p;
    q = vu0_turn4_row_self(q, view[0], view[1], view[2], view[3], acc);
    angle = -math_atan2(vec_x(q), vec_y(q));
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    if (length_xy(away, saved) < 2.0f) {
        if (sound->pan >= 0.0f) {
            delta = angle_sub(angle, sound->pan);
            if (delta > 0.2f) {
                angle = angle_add(sound->pan, 0.2f);
            } else if (delta < -0.2f) {
                angle = angle_sub(sound->pan, 0.2f);
            }
        }
        sound->pan = angle;
    } else {
        sound->pan = -1.0f;
    }
    return angle * 180.0f * 0.31830987f;
}
