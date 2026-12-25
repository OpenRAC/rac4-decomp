/* Not matching yet: SIZE ours 4332 / disc 4324 (tools/try_func.py func_L15_004EAE48 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q end;
    vu0_q points[3];
    vu0_q speeds;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

/* The colours and the texture corners of the quad that is drawn. */
typedef struct {
    s32 *colors;
    void *texcoords;
} Tables;

/* A camera: its position, then its axes. */
typedef struct {
    vu0_q rows[1];
    u8 pad10[0x470 - 0x10];
} View;

extern s32 D_0021DD9C;
extern s32 D_002202F8;
extern vu0_q *D_00222490;
extern Tables D_00222494;
extern s32 D_002224A0;
extern vu0_q D_0022CCC0;
extern View D_0022CF50[];
extern vu0_q D_003AAE60[];
extern u8 D_003AAEA0[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_0044E100(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern f32 func_00453B10(f32, f32);
extern f32 func_004725D8(f32, f32);

/* Lane i of a vector: the quadword turned until the lane is the lowest word. */
static __inline__ f32 lane(vu0_q v, s32 i) {
    vu0_q turned[1];
    vu0_q r;

    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2, 0\n\tqfsrv %0, %1, %1" : "=r"(r) : "r"(v), "r"(i * 4));
    turned[0] = r;
    return vec_x(r);
}

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* v with w = 1. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* v turned by a unit quaternion. */
static __inline__ vu0_q turn(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_acc(v, vu0_scale(quat, vu0_root2_x()), *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* The axes of a sprite that faces the camera, turned about the line of sight. */
static __inline__ void place_turned(const vu0_q *at, f32 size, f32 depth, f32 angle, vu0_q *m) {
    vu0_q view, side, up, quat, right;
    s32 acc;

    view = vu0_sub_xyz(D_0022CCC0, *at);
    vu0_normalize(&view);
    side = cross(view, D_0022CF50[D_0021DD9C].rows[0], view, &acc);
    up = cross(side, view, side, &acc);
    quat = vu0_axis_quat(view, angle * 0.5f);
    view = turn(view, quat, &acc);
    side = turn(side, quat, &acc);
    up = turn(up, quat, &acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    up = side;
    side = vu0_resize_at_acc(&view, depth, &acc);
    side = set_w1(vu0_add_xyz(side, *at));
    set_rows(m, view, right, up, side);
}

/* Draws a sprite that faces the camera. */
static __inline__ void draw(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q m[4];
    s32 i;

    place_turned(at, size, depth, angle, m);
    for (i = 0; i < 4; i++) {
        put_at(&D_00222490[i], &D_003AAE60[i], m);
    }
    func_0044DAB0(&D_00222490, 1);
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_00222494.colors[0] = color;
    D_00222494.colors[1] = color;
    D_00222494.colors[2] = color;
    D_00222494.colors[3] = color;
}

/* Draws the turning sprites of an object: two on each of its three points and two on its own position. */
void func_L15_004EAE48(Moby *moby) {
    Vars *vars = moby->vars;
    f32 angles[4];
    f32 size, angle;
    s32 i;

    if (moby->state == 1) {
        set_colors(0xFF20F040);
        func_0044E100(&D_002224A0, &moby->position, &vars->end, 4, 4, 1, 0, 0, 0, 0x80008000);
    }
    func_0044D538(&D_00222490, 0x43);
    func_0044D2B8(&D_00222490, 1, 1, 1);
    D_002202F8 |= 1;
    func_00453718(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
    for (i = 0; i < 3; i++) {
        f32 part;

        angles[i] = lane(vars->points[i], 3);
        part = (2.0f - i) * 0.5f;
        angles[i] = func_00453B10(angles[i], lane(vars->speeds, i + 1) * 0.017453292f * 0.016666668f);
        set_colors(((s32)((part * 0.75f + 0.1f) * 255.0f) << 24) | 0x20F040);
        size = func_004725D8(0.5f, 0.6f);
        draw(&vars->points[i], size, size * 0.5f, lane(vars->points[i], 3));
        set_colors(((s32)((part * 0.75f + 0.1f) * 127.0f) << 24) | 0x108020);
        size *= func_004725D8(0.7f, 0.8f);
        draw(&vars->points[i], size, size * 0.5f, lane(vars->points[i], 3));
        vars->points[i] = vu0_set_w(vars->points[i], vu0_load_w(angles[i]));
    }
    angle = lane(vars->end, 3);
    angle = func_00453B10(angle, lane(vars->speeds, 0) * 0.017453292f * 0.016666668f);
    set_colors(0xFF20F040);
    size = func_004725D8(0.5f, 0.6f);
    draw(&moby->position, size, size * 0.5f, lane(vars->end, 3));
    set_colors(0x7F108020);
    size *= func_004725D8(0.7f, 0.8f);
    draw(&moby->position, size, size * 0.5f, lane(vars->end, 3));
    vars->end = vu0_set_w(vars->end, vu0_w_float(angle));
}
