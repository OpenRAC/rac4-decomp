/* Not matching yet: BYTES 62/544 (33 words differ) (tools/try_func.py func_004E02C0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x4C];
    f32 pan;
} Sound;

extern vu0_q D_0022A010[];
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);

#define ONE vu0_from_quad(vu0_upper(up(one_bits())))
#define self_row(v, x, y, z, w, acc) __extension__({ vu0_q r_ = (v); \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(r_));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(r_));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(r_));     \
        __asm__("vmaddw.xyzw %0, %2, %0w" : "+j"(r_) : "l"(acc), "j"(w));  r_; })
static __inline__ u32 one_bits(void) { u32 b; __asm__("lui %0, 0x3F80" : "=r"(b)); return b; }
static __inline__ u64 up(u32 b) { u64 z; __asm__("dsll32 %0, %1, 0" : "=r"(z) : "r"(b)); return z; }
/* rows into columns */
static __inline__ void turned(vu0_q *out, const vu0_q *in) {
    vu0_q a = in[0], b = in[1], c = in[2], d = in[3];
    vu0_q ab, cd, ab2, cd2;

    ab = vu0_low_pair(b, a); cd = vu0_low_pair(d, c); ab2 = vu0_high_pair(b, a); cd2 = vu0_high_pair(d, c);
    out[0] = vu0_lower_pair(cd, ab);
    out[1] = vu0_upper_pair(cd, ab);
    out[2] = vu0_lower_pair(cd2, ab2);
    out[3] = vu0_upper_pair(cd2, ab2);
}
/* The three rows of a turn, with (0, 0, 0, 1) as the fourth. */
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

/* The horizontal length of a vector. */
static __inline__ f32 length_xy(vu0_q v, vu0_q *saved) {
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The direction of a place round the camera in degrees, for the stereo sound. If away is short the direction moves by at
 * most 0.2 from the last one. away is read before it is set, as on the disc: whatever its slot holds. */
s32 func_004E02C0(Sound *sound, vu0_q *place) {
    vu0_q view[4];
    vu0_q centre[1];
    vu0_q one;
    vu0_q saved[2];
    vu0_q away;
    vu0_q p, q;
    f32 angle;
    f32 delta;
    s32 acc;

    one = ONE;
    copy_rows(view, D_0022A010);
    p = vu0_neg_xyz(D_0022A010[-0x39]);
    turned(view, view);
    p = vu0_set_w(p, one);
    q = vu0_set_w(*place, one);
    p = vu0_turn4_row(p, view[0], view[1], view[2], view[3], acc);
    centre[0] = p;
    view[3] = p;
    q = self_row(q, view[0], view[1], view[2], view[3], acc);
    angle = -func_004539F0(vec_x(q), vec_y(q));
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    if (length_xy(away, saved) < 2.0f) {
        if (sound->pan >= 0.0f) {
            delta = func_00453B58(angle, sound->pan);
            if (delta > 0.2f) {
                angle = func_00453B10(sound->pan, 0.2f);
            } else if (delta < -0.2f) {
                angle = func_00453B58(sound->pan, 0.2f);
            }
        }
        sound->pan = angle;
    } else {
        sound->pan = -1.0f;
    }
    return angle * 180.0f * 0.31830987f;
}
