/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[0x38 - 0x20];
    u8 f38;
    u8 f39;
    u8 f3A;
    u8 f3B;
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 f3F;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[4];
} Moby;

extern s32 func_L00_005BDC20(void *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_00453F30(void *, const void *, u32);
extern void func_0044E158(void *, s32);
extern vu0_q *D_L00_00222350;
extern struct {
    u32 *colors;
    void *texcoords;
} D_L00_00222354;
extern u8 D_004B1210[][0x20];
extern vu0_q D_L00_0022CAC0[];
f32 D_L01_002210B0 = 0.60819f;
s32 D_L01_002210B8[4] = {1, 2, 6, 7};

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Puts the four corners of a flat streak between two points that faces the camera, and draws it. */
static __inline__ void draw_corners(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(D_L00_0022CAC0[0], *from_);
    vu0_q along = vu0_sub_xyz(*to_, *from_);
    vu0_q lift, side, near_side, far_side, t;

    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    D_L00_00222350[0] = vu0_add_xyz(*from_, near_side);
    D_L00_00222350[1] = vu0_add_xyz(*from_, far_side);
    D_L00_00222350[2] = vu0_add_xyz(*to_, near_side);
    D_L00_00222350[3] = vu0_add_xyz(*to_, far_side);
    func_0044E158(&D_L00_00222350, 1);
}

/* Draws a flat streak between two points that faces the camera. */
static __inline__ void draw_streak(vu0_q from, vu0_q to, s32 color, s32 color2, s32 texture, s32 strip, f32 width) {
    if (color >> 24 == 0 && color2 >> 24 == 0) {
        return;
    }
    D_L00_00222354.colors[0] = color;
    D_L00_00222354.colors[1] = color;
    D_L00_00222354.colors[2] = color2;
    D_L00_00222354.colors[3] = color2;
    func_0044DBE0(&D_L00_00222350, texture);
    func_0044D960(&D_L00_00222350, 2, 1, 1);
    func_00453F30(D_L00_00222354.texcoords, D_004B1210[strip], 0x20);
    draw_corners(&from, &to, width, 0.0f);
}

/* A small random step along two axes. */
static __inline__ vu0_q jitter(vu0_q down, const vu0_q *right) {
    f32 low = -0.015f, high = 0.015f;
    vu0_q a, b;

    a = down;
    a = vu0_scale_xyz(a, vu0_float_x(func_00472EB8(low, high)));
    b = *right;
    b = vu0_scale_xyz(b, vu0_float_x(func_00472EB8(low, high) * 0.5f));
    return vu0_add_xyz(a, b);
}

/* Slides two arcs down between two points of an object, picks a new look for each now and then, and draws them. The third point is asked for and never used, as on the disc. */
void func_L01_004116F8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q left, right, middle;
    vu0_q across, down;

    vars->f18 += vars->f10;
    vars->f1C += vars->f14;
    if (func_L00_005BDC20(&vars->f3C)) {
        vars->f3C = 3;
        vars->f3E = D_L01_002210B8[func_00472E40(4)];
        vars->f3A = func_00472E40(2) ? 0x54 : 0x53;
        vars->f38 = func_00472E70(0x40, 0xFF);
    }
    if (func_L00_005BDC20(&vars->f3D)) {
        vars->f3D = 0xA;
        vars->f3F = D_L01_002210B8[func_00472E40(4)];
        vars->f3B = func_00472E40(2) ? 0x54 : 0x53;
        vars->f39 = func_00472E70(0x40, 0xFF);
    }
    if (vars->f18 >= 1.0f) {
        s16 frames = (func_00472E70(0x26, 0x2A) * 5 + 2) / 6;

        vars->f18 = func_00472EB8(0.2f, 0.6f);
        vars->f10 = (1.0f - vars->f18) / frames;
    }
    if (vars->f1C >= 1.0f) {
        s16 frames = (func_00472E70(0x3A, 0x3E) * 5 + 2) / 6;

        vars->f1C = func_00472EB8(0.0f, 0.4f);
        vars->f14 = (1.0f - vars->f1C) / frames;
    }
    func_0046D258(moby, 6, &left);
    func_0046D258(moby, 8, &right);
    across = vu0_sub_xyz(right, left);
    func_0046D258(moby, 7, &middle);
    down = vu0_scale_xyz(moby->basis[1], vu0_const_x(0xBF800000));
    {
        vu0_q start = left, step, noise, p0, p1;

        p0 = vu0_add_xyz(start, vu0_add_xyz(vu0_scale_xyz(down, vu0_float_x(D_L01_002210B0 * vars->f18)), jitter(down, &moby->basis[0])));
        p1 = vu0_add_xyz(vu0_add_xyz(p0, across), jitter(down, &moby->basis[0]));
        step = vu0_scale_xyz(down, vu0_float_x(D_L01_002210B0 * vars->f1C));
        noise = jitter(down, &moby->basis[0]);
        {
            vu0_q p2, p3;

            p2 = vu0_add_xyz(start, vu0_add_xyz(step, noise));
            p3 = vu0_add_xyz(vu0_add_xyz(p2, across), jitter(down, &moby->basis[0]));
            draw_streak(p0, p1, (vars->f38 << 24) | 0x90FF, 0xFF0090FF, vars->f3A, vars->f3E, 0.05f);
            draw_streak(p2, p3, (vars->f39 << 24) | 0x90FF, 0xFF0090FF, vars->f3B, vars->f3F, 0.05f);
        }
    }
}
