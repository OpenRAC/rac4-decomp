/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern s32 D_0021DDB8[1];
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    s32 uvs;
} D_00222B14;

extern vu0_q D_002301E0[];
extern u8 D_003AC8C0[];
extern vu0_q D_003AC880[];
extern f32 func_00453940(f32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0044D5D0(void *, s32, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(s32, void *, s32);

static __inline__ u32 address(u32 base, u32 offset) {
    return base + offset;
}

/* A point 2.2 above another one. */
static __inline__ void above(vu0_q *out, const vu0_q *point) {
    *out = *point;
    *out = vu0_add_z(*out, vu0_const_x(0x400CCCCD));
}

/* A row made 0.4 times as long. */
static __inline__ vu0_q shrink(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
}

/* The camera's axes, made smaller, put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 depth) {
    vu0_q x = D_002301E0[0], y = D_002301E0[1], z = D_002301E0[2];
    vu0_q saved[2];

    y = shrink(y);
    z = shrink(z);
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_in(x, -depth, saved), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* Draws a glow above a point that faces the camera and pulses between two colours, four times a second. */
void func_L01_004A56E8(Moby *moby) {
    vu0_q m[4];
    vu0_q position;
    f32 depth = 0.0f;
    s32 color;
    s32 i;

    above(&position, &moby->position);
    color = func_00453C68(0x20204020, 0x80408040, (func_00453940((f32)(D_0021DDB8[0] % 15) / 15.0f * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f + depth);
    func_0044D5D0(&D_00222B10, 0x7565, 0);
    func_0044D2B8(&D_00222B10, 0, 1, 1);
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
    func_00453718(D_00222B14.uvs, (void *)address((u32)D_003AC8C0, 0x60), 0x20);
    face(&position, m, depth);
    for (i = 0; i < 4; i++) {
        put(D_00222B10, i, D_003AC880[i], m);
    }
    func_0044DAB0(&D_00222B10, 1);
}
