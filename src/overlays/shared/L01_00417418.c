/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct Target Target;

typedef struct {
    u8 pad00[0x4C];
    s32 (*view)(Target *);
} Methods;

struct Target {
    u8 pad00[0x14];
    Methods *methods;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
};

typedef struct {
    u8 pad00[0x10];
    vu0_q near;
    vu0_q far;
    u8 pad30[0x41 - 0x30];
    u8 kind;
    u8 pad42[0x60 - 0x42];
    f32 fade;
    Target *target;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern s32 func_0047ED10(s32);
extern s32 D_0021DD9C;
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    void *texcoords;
} D_00222B14;
extern u8 D_003AC8C0[];
extern vu0_q D_002301C0;

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Gives two corners of the quad one colour and the other two another. */
static __inline__ void set_colors(u32 near, u32 far) {
    D_00222B14.colors[0] = near;
    D_00222B14.colors[1] = near;
    D_00222B14.colors[2] = far;
    D_00222B14.colors[3] = far;
}

/* Puts the four corners of a quad along a line, turned to the camera. */
static __inline__ void place_beam(const vu0_q *from, const vu0_q *to, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(D_002301C0, *from);
    vu0_q along = vu0_sub_xyz(*to, *from);
    vu0_q t, lift, side, near_side, far_side;

    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    D_00222B10[0] = vu0_add_xyz(*from, near_side);
    D_00222B10[1] = vu0_add_xyz(*from, far_side);
    D_00222B10[2] = vu0_add_xyz(*to, near_side);
    D_00222B10[3] = vu0_add_xyz(*to, far_side);
}

/* Draws a beam from a point to an object and on from there, each with a black border that fades out. */
void func_L01_00417418(Moby *moby, vu0_q end, f32 width) {
    vu0_q from, to;
    Vars *vars = moby->vars;
    u32 color = 0x70FF60;
    u32 dim;
    u32 black = (s32)(vars->fade * 127.0f) << 24;

    if (vars->kind == 2) {
        color = func_0047ED10(0x80);
    }
    color = ((s32)(vars->fade * 127.0f) << 24) | (color & 0xFFFFFF);
    from = end;
    to = moby->position;
    func_00453718(D_00222B14.texcoords, D_003AC8C0, 0x20);
    func_0044D538(&D_00222B10, 0xE);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    place_beam(&from, &to, width, 0.0f);
    set_colors(black, black);
    place_beam(&from, &to, width * 1.2f, 0.0f);
    func_0044DAB0(&D_00222B10, 1);
    set_colors(color, color);
    place_beam(&from, &to, width, 0.0f);
    func_0044DAB0(&D_00222B10, 1);
    if (vars->target != 0 && vars->target->f266D != 0 && vars->target->methods->view(vars->target) == D_0021DD9C) {
        from = vars->near;
    } else {
        from = vars->far;
    }
    to = end;
    dim = color & 0xFFFFFF;
    func_00453718(D_00222B14.texcoords, D_003AC8C0, 0x20);
    func_0044D538(&D_00222B10, 0xE);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    set_colors(0, black);
    place_beam(&from, &to, width, 0.0f);
    func_0044DAB0(&D_00222B10, 1);
    set_colors(dim, color);
    place_beam(&from, &to, width * 1.2f, 0.0f);
    func_0044DAB0(&D_00222B10, 1);
}
