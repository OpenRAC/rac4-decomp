/* cflags: -fno-strict-aliasing -mvu0-use-vf0-vf11 */
/* PAL near miss. BYTES 64/1280 (39 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0059F3F8 nonmatching/pal/shared/func_L01_0059F3F8.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

typedef struct {
    f32 x, y, z, w;
} F4;

typedef struct {
    u8 pad0;
    u8 f1;
    u8 pad2;
    u8 f3;
    u8 pad4[0xC];
    vu0_q f10;
    vu0_q f20;
    u8 pad30[0x10];
    F4 f40;
    F4 f50;
    F4 f60;
    f32 f70;
    u8 pad74[4];
    Moby *f78;
} Limb;

typedef struct {
    vu0_q rows[3];
} Matrix;

extern volatile f32 D_L01_00222EEC;
extern void func_0046D0B0(Moby *, long);
extern void func_0046CFF8(Moby *, s32, Limb *);
extern void func_00476678(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void func_L01_0058BD08(Moby *, s32, vu0_q *);
extern void func_L01_00656A28(vu0_q *);
extern void func_004FEE88(vu0_q *, vu0_q *);

/* The inverse of a unit quaternion whose w lane is stored with the other sign. */
static __inline__ vu0_q turned_back(vu0_q q) {
    vu0_q zero = vu0_clear();

    __asm__("vsub.w %0, %1, %0" : "+j"(q) : "j"(zero));
    return q;
}

/* The matrix of a turn about x, then y, then z. */
#define sin_cos(angle, sc, vf15)                 \
    {                                            \
        vu0_q lanes = vu0_call_c60(angle, vf15); \
        sc[0] = vec_x(lanes);                    \
        sc[1] = vec_x(__builtin_prot3w(lanes));  \
    }

static __inline__ void turn_matrix(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;
    f32 x = angle[0], y = angle[1], z = angle[2];

    sin_cos(x, sc, vf15);
    sx = sc[0];
    cx = sc[1];
    sin_cos(y, sc, vf15);
    sy = sc[0];
    cy = sc[1];
    sin_cos(z, sc, vf15);
    sz = sc[0];
    cz = sc[1];
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * (sx * sy) - cx * sz, cx * cz + sx * sy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(sx * sz + cx * sy * cz, -cz * sx + cx * sy * sz), vu0_z_and_zero(cx * cy));
}

/* out = a * m. acc is one variable of the caller for all its products, as in vu0_turn_row. */
#define matrix_mul(out, a, m, acc)                                    \
    {                                                                 \
        vu0_q x_, y_, z_;                                             \
        vu0_q m0 = (m)[0], m1 = (m)[1], m2 = (m)[2]; \
        x_ = vu0_turn_row((a)[0], m0, m1, m2, acc);       \
        y_ = vu0_turn_row((a)[1], m0, m1, m2, acc);       \
        z_ = vu0_turn_row((a)[2], m0, m1, m2, acc);       \
        (out)[2] = z_;                                                \
        (out)[1] = y_;                                                \
        (out)[0] = x_;                                                \
    }

/* The x and y lanes of a row, and its z and w lanes, each beside a zero. */
static __inline__ vu0_q low_and_zero(vu0_q v) {
    vu0_q r;

    __asm__("pextlw %0, $0, %1" : "=r"(r) : "r"(v));
    return r;
}

static __inline__ vu0_q high_and_zero(vu0_q v) {
    vu0_q r;

    __asm__("pextuw %0, $0, %1" : "=r"(r) : "r"(v));
    return r;
}

/* Turns a matrix over in place. */
static __inline__ void matrix_flip(Matrix *m) {
    Matrix old = *m;
    vu0_q ab, cd, x, y, z;

    ab = vu0_low_pair(old.rows[1], old.rows[0]);
    cd = low_and_zero(old.rows[2]);
    x = vu0_lower_pair(cd, ab);
    y = vu0_upper_pair(cd, ab);
    ab = vu0_high_pair(old.rows[1], old.rows[0]);
    cd = high_and_zero(old.rows[2]);
    z = vu0_lower_pair(cd, ab);
    m->rows[2] = z;
    m->rows[1] = y;
    m->rows[0] = x;
}

/* Drives a limb for one frame: springs its turn to the target angles and stores it in the frame of the joint it hangs from. */
void func_L01_0059F3F8(Moby *moby, Limb *limb, s32 joint, f32 gain, f32 damping) {
    if (limb->f78 != 0) {
        if (limb->f78 == moby) goto test;
        if (limb->f1 != 0 && limb->f78->state < 127) {
            func_0046D0B0(limb->f78, (long)limb);
        }
        limb->f1 = 0;
    }
    limb->f78 = moby;
test:
    if (limb->f60.x == 0.0f && limb->f60.y == 0.0f && limb->f60.z == 0.0f && limb->f70 == 1.0f &&
        fabs_asm(limb->f40.x) < 0.005f && fabs_asm(limb->f40.y) < 0.005f && fabs_asm(limb->f40.z) < 0.005f) {
        if (limb->f1 != 0) func_0046D0B0(moby, (long)limb);
    } else {
        vu0_q parent[4];
        Matrix base, inverse, back, turn;
        s32 state, acc, i;
        s32 bits;
        vu0_q xy, zw;

        func_00476678(&limb->f40.x, &limb->f50.x, limb->f60.x, gain, damping, 0.0f, 0);
        func_00476678(&limb->f40.y, &limb->f50.y, limb->f60.y, gain, damping, 0.0f, 0);
        func_00476678(&limb->f40.z, &limb->f50.z, limb->f60.z, gain, damping, 0.0f, 0);
        if (limb->f1 == 0) func_0046CFF8(moby, joint, limb);
        vu0_quat_rows(back.rows, turned_back(limb->f10), state, acc);
        for (i = 0; i < 9; i++) {
            D_L01_00222EEC = ((f32 *)back.rows)[i];
        }
        turn_matrix(turn.rows, &limb->f40.x);
        func_L01_0058BD08(moby, joint, parent);
        matrix_mul(base.rows, back.rows, parent, acc);
        func_L01_00656A28(base.rows);
        inverse = base;
        matrix_mul(turn.rows, base.rows, turn.rows, acc);
        matrix_flip(&inverse);
        matrix_mul(turn.rows, turn.rows, inverse.rows, acc);
        func_004FEE88(&limb->f10, turn.rows);
        {
            f32 k = limb->f70;
            vu0_q xy = vu0_quad_floats(k, k);
            vu0_q zw = vu0_pair_mixed(k, 0);

            limb->f20 = vu0_set_xyz(limb->f20, vu0_join(xy, zw));
        }
        limb->f3 = 0;
        qzero_r(&limb->f60);
        limb->f70 = 1.0f;
    }
}
