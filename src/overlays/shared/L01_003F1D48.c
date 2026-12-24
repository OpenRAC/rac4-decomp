/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    u8 pad10[0x2C - 0x10];
    f32 f2C;
    u8 pad30[6];
    u8 f36;
    u8 pad37[3];
    u8 f3A;
    u8 f3B;
    u8 pad3C[0x70 - 0x3C];
    vu0_q f70;
    u8 pad80[0x9C - 0x80];
    u32 f9C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} D_00222B14;
extern u8 D_003AC8C0[];
extern vu0_q D_002301C0;
extern s32 D_00223B18[1];
s32 D_00220E70 = 0x17;
s32 D_00220E74 = 0x55277CA;
s32 D_00220E78 = 0x10;
f32 D_00220E7C = 0.3f;
f32 D_00220E80 = 20.0f;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A vector in memory times a factor. */
static __inline__ vu0_q scaled(const vu0_q *v, vu0_q factor) {
    vu0_q r = *v;
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(r) : "j"(factor));
    return r;
}

/* Puts the four corners of a flat streak between two points that faces the camera, and draws it. */
static __inline__ void draw_corners(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(D_002301C0, *from_);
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
    D_00222B10[0] = vu0_add_xyz(*from_, near_side);
    D_00222B10[1] = vu0_add_xyz(*from_, far_side);
    D_00222B10[2] = vu0_add_xyz(*to_, near_side);
    D_00222B10[3] = vu0_add_xyz(*to_, far_side);
    func_0044DAB0(&D_00222B10, 1);
}

/* Draws a flat streak between two points that faces the camera. */
static __inline__ void draw_streak(vu0_q from, vu0_q to, s32 color, s32 color2, s32 texture, f32 width, f32 height) {
    if (color >> 24 == 0 && color2 >> 24 == 0) {
        return;
    }
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color2;
    D_00222B14.colors[3] = color2;
    func_0044D538(&D_00222B10, texture);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    draw_corners(&from, &to, width, height);
}

/* The same in one colour, with no height. */
static __inline__ void draw_plain(vu0_q from, vu0_q to, s32 color, s32 texture, f32 width) {
    if (color >> 24 == 0) {
        return;
    }
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
    func_0044D538(&D_00222B10, texture);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    draw_corners(&from, &to, width, 0.0f);
}

/* The smaller of two numbers. */
static __inline__ f32 min(f32 a, f32 b) {
    return a < b ? a : b;
}

/* Copies a strip's texture coordinates, scaled and moved. */
static __inline__ void set_uv(const f32 (*uv)[2], f32 scale, f32 x, f32 y) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222B14.texcoords[i][0] = uv[i][0] * scale + x;
        D_00222B14.texcoords[i][1] = uv[i][1] + y;
    }
}

/* Draws the laser and the streak of a shot, in its own colours or white. */
void func_L01_003F1D48(Moby *moby, f32 width) {
    Vars *vars = moby->vars;
    vu0_q from, to;
    f32 length, bright;
    s32 color, color2;

    if (vars->f3A != 0) {
        return;
    }
    bright = vars->f36 / 20.0f;
    length = min(50.0f, vars->f2C);
    if (vars->f3B == 0) {
        D_00223B18[0] = 0x10FFFFFF;
        D_00220E74 = 0x55277CA;
    } else if (vars->f9C == 0) {
        D_00223B18[0] = 0x20FFFF00;
        D_00220E74 = 0x10FFFF00;
    } else {
        D_00223B18[0] = vars->f9C & 0x20FFFFFF;
        D_00220E74 = vars->f9C & 0x10FFFFFF;
    }
    D_00220E70 = 0x17;
    D_00220E78 = 0x10;
    D_00220E7C = 0.3f;
    D_00220E80 = 20.0f;
    if (length < D_00220E80) {
        f32 scale = length / D_00220E80;

        from = vars->f70;
        to = moby->position;
        color = D_00223B18[0] & 0xFFFFFF;
        color2 = ((s32)(bright * 127.0f) << 24) | color;
        D_00222B14.colors[0] = color;
        D_00222B14.colors[1] = color;
        D_00222B14.colors[2] = color2;
        D_00222B14.colors[3] = color2;
        func_0044D538(&D_00222B10, D_00220E70);
        if (vars->f3B == 0) {
            func_0044D2B8(&D_00222B10, 2, 1, 1);
        } else {
            func_0044D2B8(&D_00222B10, 1, 1, 1);
        }
        set_uv((const f32 (*)[2])entry(D_003AC8C0, 3), scale, 0.0f, 0.0f);
        draw_corners(&from, &to, width * D_00220E7C, 0.0f);
    }
    length = min(length, 20.0f);
    from = vu0_sub_xyz(moby->position, scaled(&vars->f0, vu0_float_x(length)));
    to = moby->position;
    draw_streak(from, to, D_00223B18[0] & 0xFFFFFF, D_00223B18[0], 0x30, width, 0.0f);
    from = vars->f70;
    draw_plain(from, to, D_00220E74, D_00220E78, width);
}
