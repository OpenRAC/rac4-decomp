/* Not matching yet: SIZE ours 1460 / disc 1456 (tools/try_func.py func_L01_00425988 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[0x19];
    s32 f38;
    s32 f3C;
    u8 pad40[0x30];
    vu0_q centre;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 update_dist;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[8];
    struct Moby *owner;
    u8 padBC[4];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void func_00473A88(void *, s32, s32);
typedef struct {
    Moby *value;
} FirstShield;

extern FirstShield D_00223814;
s32 D_00221190 = 0;

extern vu0_q D_00396F10[8];
extern vu0_q D_00396F90[8];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = make_row(cy * cz, cy * sz, -sy);
    part->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    part->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The third row of a matrix at half length. */
static __inline__ vu0_q half_up(const vu0_q *rows) {
    return vu0_scale_xyz(rows[2], vu0_const_x(0x3F000000));
}

/* v at a quarter length; acc is the function's own accumulator */
#define quarter(dir, vector) { \
    vu0_q *out = (dir); \
    vu0_q v = (vector), weight = vu0_ones(), r, sum, scale; \
    vu0_q saved[2]; \
    f32 length = 0.25f; \
    s32 word, bits, state; \
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length)); \
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word)); \
    r = v; \
    sum = vu0_sum_acc(vu0_square(r), weight, acc); \
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum)); \
    saved[0] = sum; \
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); \
    if (bits) { \
        __asm__("vwaitq" : : "h"(state)); \
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v)); \
    } else { \
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r)); \
    } \
    *out = r; \
}

#define right_angle(axis, dir, row) { \
    const vu0_q *from = (dir); \
    vu0_q *out = (axis); \
    *out = vu0_cross_acc(*from, row, *from, acc); \
}

static __inline__ void set_axis(vu0_q *axis, vu0_q v) {
    *axis = v;
}

/* A direction at a quarter length. */
static __inline__ void set_dir(vu0_q *dir, const vu0_q *v) {
    *dir = vu0_resize_at(v, 0.25f);
}

/* The eight directions round a matrix' axes at a quarter length, and the axis that goes with each. */
/* Sets up a shield: takes its owner's place and turn, and for the first one makes the eight directions round it
 * at a quarter length and the axis that goes with each. */
void func_L01_00425988(Moby *moby) {
    Vars *vars;

    moby->f98 = 0;
    vars = moby->vars;
    moby->flags |= 0x41;
    if (moby->owner != 0) {
        moby->position = moby->owner->position;
        *(vu0_q *)moby->angle = *(vu0_q *)moby->owner->angle;
    }
    vars->centre = vu0_add_xyz(moby->position, half_up(moby->basis));
    vars->f38 = 0;
    vars->f1C = 0;
    vars->f3C = 0;
    vars->f10 = -1;
    vars->f1E = 0;
    vars->f14 = -1;
    if (D_00223814.value == 0) {
        D_00223814.value = moby;
        D_00221190 = 0;
        moby->update_dist = 0xFF;
        euler_basis(moby, moby->angle);
        {
    s32 acc;
        const vu0_q *rows = moby->basis;
    vu0_q x = rows[0], y = rows[1], z = rows[2];

    set_dir(&D_00396F10[0], &x);
    set_axis(&D_00396F90[0], z);
    set_dir(&D_00396F10[1], &y);
    set_axis(&D_00396F90[1], x);
    set_dir(&D_00396F10[2], &z);
    set_axis(&D_00396F90[2], y);
    quarter(&D_00396F10[3], vu0_add_xyz(x, z));
    right_angle(&D_00396F90[3], &D_00396F10[3], y);
    quarter(&D_00396F10[4], vu0_add_xyz(x, y));
    right_angle(&D_00396F90[4], &D_00396F10[4], z);
    quarter(&D_00396F10[5], vu0_sub_xyz(y, z));
    right_angle(&D_00396F90[5], &D_00396F10[5], x);
    quarter(&D_00396F10[6], vu0_sub_xyz(x, z));
    right_angle(&D_00396F90[6], &D_00396F10[6], y);
    quarter(&D_00396F10[7], vu0_sub_xyz(x, y));
    right_angle(&D_00396F90[7], &D_00396F10[7], z);
        }
    }
    func_00473A88(moby, 1, -1);
}
