/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 84/544 (27 words differ).
 * Check: python3 tools/check_func.py --version pal func_004E1220 nonmatching/pal/game/func_004E1220.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

/* One view slot: 0x470 bytes. */
typedef struct {
    vu0_q position;
    u8 pad10[0x380];
    vu0_q basis[4];
    u8 pad3D0[0xA0];
} View;

typedef struct {
    u8 pad00[0x4C];
    f32 angle;
} Pointer;

extern View D_00229D80[];
extern f32 func_00454208(f32 x, f32 y);
extern f32 func_00454328(f32 angle, f32 step);
extern f32 func_00454370(f32 to, f32 from);

/* vu0_turn4_row with the result in the vector's own register, as vu0_turn4_self is to vu0_turn4. */
#define turn4_row_self(v, x, y, z, w, acc)                                               \
    __extension__({                                                                      \
        vu0_q r_ = (v);                                                                  \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(r_));               \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(r_));    \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(r_));    \
        __asm__("vmaddw.xyzw %0, %2, %0w" : "+j"(r_) : "l"(acc), "j"(w));                \
        r_;                                                                              \
    })

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_unit_r();
}

/* Rows into columns, in place. */
static __inline__ void turn_over(vu0_q *m) {
    vu0_q a = m[0], b = m[1], c = m[2], d = m[3];
    vu0_q ab, cd, ab2, cd2;

    ab = vu0_low_pair(b, a);
    ab2 = vu0_high_pair(b, a);
    cd = vu0_low_pair(d, c);
    cd2 = vu0_high_pair(d, c);
    m[0] = vu0_lower_pair(cd, ab);
    m[1] = __builtin_pcpyud(ab, cd);
    m[2] = vu0_lower_pair(cd2, ab2);
    m[3] = vu0_upper_pair(cd2, ab2);
}

/* The length of x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2], sum = vu0_sum_xy(vu0_mul(v, v));

    return vec_x(vu0_sqrt_into(sum, saved, sum));
}

/* The angle at which a point lies in the view, in degrees. */
s32 func_004E1220(Pointer *self, const vu0_q *point) {
    vu0_q inverse[4];
    vu0_q moved[1];
    vu0_q w, seen, eye;
    vu0_q flat; /* never set: the disc reads its stack slot, 0x70(sp), as it is */
    s32 acc;
    f32 angle, turn;

    w = vu0_w_const(0x3F80);
    copy_rows(inverse, D_00229D80[0].basis);
    turn_over(inverse);
    eye = vu0_set_w(vu0_neg_xyz(D_00229D80[0].position), w);
    moved[0] = turn4_row_self(eye, inverse[0], inverse[1], inverse[2], inverse[3], acc);
    inverse[3] = moved[0];
    seen = vu0_set_w(*point, w);
    seen = turn4_row_self(seen, inverse[0], inverse[1], inverse[2], inverse[3], acc);
    angle = -func_00454208(vec_x(seen), vec_y(seen));
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    if (length_xy(flat) < 2.0f) {
        if (self->angle >= 0.0f) {
            turn = func_00454370(angle, self->angle);
            if (turn > 0.2f) {
                angle = func_00454328(self->angle, 0.2f);
            } else if (turn < -0.2f) {
                angle = func_00454370(self->angle, 0.2f);
            }
        }
        self->angle = angle;
    } else {
        self->angle = -1.0f;
    }
    return (s32)(angle * 180.0f * 0.31830987f);
}
