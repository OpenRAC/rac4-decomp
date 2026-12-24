/* cflags: @divpad -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    f32 angle;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *D_00222B10;
extern u32 *D_00222B14;
extern s32 D_00222B18;
extern vu0_q D_002301E0[];
extern u8 D_003AC8C0[];
extern vu0_q D_003AC880[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern f32 func_00453B10(f32, f32);
extern void func_00453718(s32, void *, s32);

static __inline__ u32 address(u32 base, u32 offset) {
    return base + offset;
}

static __inline__ void advance(f32 *angle, f32 step) {
    *angle = func_00453B10(*angle, step);
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A row made 0.4 times as long. */
static __inline__ vu0_q shrink(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
}

/* The camera's axes turned about the first one, made smaller, and put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 angle) {
    vu0_q quat = axis_quat(D_002301E0[0], angle);
    vu0_q x, y, z;
    s32 acc;

    x = vu0_spin_acc(D_002301E0[0], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_spin_acc(D_002301E0[1], vu0_scale(quat, vu0_root2_x()), acc);
    z = vu0_spin_acc(D_002301E0[2], vu0_scale(quat, vu0_root2_x()), acc);
    y = shrink(y);
    z = shrink(z);
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_acc(x, -0.05f, acc), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* A frame with the axes of another one, at the origin. */
static __inline__ void frame(vu0_q *out, const vu0_q *rows) {
    out[0] = rows[0];
    out[1] = rows[1];
    out[2] = rows[2];
    vu0_store_unit(&out[3]);
}

/* Draws a slowly turning glow that faces the camera. */
void func_L01_004BA8C0(Moby *moby) {
    vu0_q m[4];
    Vars *vars = moby->vars;
    s32 i;

    advance(&vars->angle, 0.0436332338f);
    D_00222B14[0] = 0xAF308020;
    D_00222B14[1] = 0xAF308020;
    D_00222B14[2] = 0xAF308020;
    D_00222B14[3] = 0xAF308020;
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    func_0044D538(&D_00222B10, 0x3C);
    func_00453718(D_00222B18, (void *)address((u32)D_003AC8C0, 0x60), 0x20);
    face(&moby->position, m, vars->angle * 0.5f);
    for (i = 0; i < 4; i++) {
        put(D_00222B10, i, D_003AC880[i], m);
    }
    func_0044DAB0(&D_00222B10, 1);
    frame(m, moby->basis);
    m[0] = shrink(m[0]);
    m[1] = shrink(m[1]);
    m[2] = shrink(m[2]);
    m[3] = moby->position;
}
