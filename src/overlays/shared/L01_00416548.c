/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct Owner Owner;

typedef struct {
    u8 pad00[0x4C];
    s32 (*level)(Owner *);
} OwnerClass;

struct Owner {
    u8 pad00[0x14];
    OwnerClass *type;
    u8 pad18[0x266D - 0x18];
    u8 active;
};

typedef struct {
    u8 pad00[0x10];
    vu0_q near_end;
    vu0_q far_end;
    u8 pad30[0x60 - 0x30];
    f32 bright;
    Owner *owner;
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
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    void *texcoords;
} D_00222B14;
extern s32 D_0021DD9C;
extern u8 D_003AC8C0[];
extern vu0_q D_002301C0;

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a strip along a line that faces the camera, with the texture and colors of the context. */
static __inline__ void draw_line(const vu0_q *from, const vu0_q *to, f32 width) {
        f32 height = 0.0f;
    vu0_q saved[2];
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(D_002301C0, *from);
    along = vu0_sub_xyz(*to, *from);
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
    func_0044DAB0(&D_00222B10, 1);
}

/* Draws a beam from an object to a point and on to the end of its line, fading out at the far end. */
void func_L01_00416548(Moby *moby, vu0_q point, f32 width) {
    vu0_q from;
    vu0_q to;
    Vars *vars = moby->vars;
    Owner *owner;
    u32 color;

    from = point;
    to = moby->position;
    color = ((s32)(vars->bright * 127.0f) << 24) | 0x4EFF;
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
    func_00453718(D_00222B14.texcoords, D_003AC8C0, 0x20);
    func_0044D538(&D_00222B10, 0xE);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    draw_line(&from, &to, width);
    owner = vars->owner;
    if (owner != 0 && owner->active && owner->type->level(owner) == D_0021DD9C) {
        from = vars->near_end;
    } else {
        from = vars->far_end;
    }
    to = point;
    D_00222B14.colors[0] = color & 0xFFFFFF;
    D_00222B14.colors[1] = color & 0xFFFFFF;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
    func_00453718(D_00222B14.texcoords, D_003AC8C0, 0x20);
    func_0044D538(&D_00222B10, 0xE);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    draw_line(&from, &to, width);
}
