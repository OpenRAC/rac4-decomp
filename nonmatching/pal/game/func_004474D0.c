/* cflags: -mvu0-use-vf0-vf14 */
/* PAL near miss. MATCH, only with a changed local copy of a vu0.h helper.
 * Check: python3 tools/check_func.py --version pal func_004474D0 nonmatching/pal/game/func_004474D0.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Row;

typedef struct {
    vu0_q view[4];
    vu0_q screen[4];
    vu0_q shifted[4];
    vu0_q clip[4];
    vu0_q wide[4];
    vu0_q position;
    vu0_q pad150;
    vu0_q axes[3];
} View;

typedef struct {
    u8 pad0[0xC0];
    vu0_q screen[4];
    vu0_q shifted[4];
    vu0_q clip[4];
    u8 pad180[0x20];
    vu0_q middle;
    u8 pad1B0[0x10];
    f32 wide_x;
    f32 wide_y;
} Lens;

extern View D_00229B80;
extern Lens D_00237340;
extern vu0_q D_002375C0[4];
extern u8 D_0021DEB9;
extern void func_004472C8(void);

/* vu0_turn4_row whose first step also names ACC as an input, so that the row waits for the one before it. */
#define turn4_next(v, x, y, z, w, acc)                                               \
    __extension__({                                                                  \
        vu0_q r_;                                                                    \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "+l"(acc) : "j"(x), "j"(v));            \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); \
        __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v));    \
        r_;                                                                          \
    })

/* The product of two matrices: the four rows of the first turned by the second. */
static __inline__ void multiply(const vu0_q *rows, const vu0_q *by, vu0_q *out, s32 *acc) {
    vu0_q x, y, z, w, r0, r1, r2, r3;

    x = by[0];
    y = by[1];
    z = by[2];
    w = by[3];
    r0 = rows[0];
    r1 = rows[1];
    r2 = rows[2];
    r3 = rows[3];
    out[0] = vu0_turn4_row(r0, x, y, z, w, *acc);
    out[1] = turn4_next(r1, x, y, z, w, *acc);
    out[2] = vu0_turn4_row(r2, x, y, z, w, *acc);
    out[3] = vu0_turn4_row(r3, x, y, z, w, *acc);
}

/* Moves the rows of a matrix by a vector times their w lanes. */
static __inline__ void shift(vu0_q *rows, const vu0_q *by) {
    rows[0] = vu0_add_xyz(rows[0], vu0_scale_here(*by, vu0_float_x(vu0_lane_w_fp(rows[0]))));
    rows[1] = vu0_add_xyz(rows[1], vu0_scale_here(*by, vu0_float_x(vu0_lane_w_fp(rows[1]))));
    rows[2] = vu0_add_xyz(rows[2], vu0_scale_here(*by, vu0_float_x(vec_w(rows[2]))));
    rows[3] = vu0_add_xyz(rows[3], vu0_scale_here(*by, vu0_float_x(vec_w(rows[3]))));
}

/* The up axis of a set of axes from the other two. */
static __inline__ void complete(vu0_q *axes, s32 *acc) {
    vu0_q x = axes[0];
    vu0_q z = axes[2];

    axes[1] = vu0_cross_acc(z, x, z, *acc);
}

/* Turns a set of axes into a view matrix. */
static __inline__ void look(const vu0_q *from, vu0_q *view) {
    Row axes[3];

    axes[0].q = from[0];
    axes[1].q = from[1];
    axes[2].q = from[2];
    view[0] = vu0_join(vu0_quad_floats(-axes[1].f[0], -axes[2].f[0]), vu0_load_pair(axes[0].f[0], 0.0f));
    view[1] = vu0_join(vu0_quad_floats(-axes[1].f[1], -axes[2].f[1]), vu0_z_and_zero(axes[0].f[1]));
    view[2] = vu0_join(vu0_quad_floats(-axes[1].f[2], -axes[2].f[2]), vu0_z_and_zero(axes[0].f[2]));
    view[3] = vu0_vf0;
}

/* Copies a matrix with its first two rows scaled. */
static __inline__ void widen(vu0_q *out, const vu0_q *m, const Lens *lens) {
    out[0] = vu0_scale_xyz(m[0], vu0_load_x(lens->wide_x));
    out[1] = vu0_scale_xyz(m[1], vu0_load_x(lens->wide_y));
    out[2] = m[2];
    out[3] = m[3];
}

/* Sets up the matrices of the view from the axes and the place of the camera. */
void func_004474D0(void) {
    s32 acc;

    if (D_0021DEB9 != 0) {
        complete(D_00229B80.axes, &acc);
    }
    look(D_00229B80.axes, D_00229B80.view);
    multiply(D_00229B80.view, D_00237340.screen, D_00229B80.screen, &acc);
    multiply(D_00229B80.view, D_00237340.shifted, D_00229B80.shifted, &acc);
    shift(D_00229B80.shifted, &D_00237340.middle);
    multiply(D_00229B80.view, D_00237340.clip, D_00229B80.clip, &acc);
    widen(D_00229B80.wide, D_00237340.clip, &D_00237340);
    multiply(D_00229B80.view, D_00229B80.wide, D_00229B80.wide, &acc);
    D_002375C0[0] = D_00229B80.view[0];
    D_002375C0[1] = D_00229B80.view[1];
    D_002375C0[2] = D_00229B80.view[2];
    D_002375C0[3] = vu0_set_w(vu0_scale_lit(D_00229B80.position, 1024.0f), vu0_w_const(0x4480));
    func_004472C8();
}
