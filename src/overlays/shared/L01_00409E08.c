/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern s32 func_004756A8(s32, s32, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    void *texcoords;
} D_00222B14;
extern u8 D_003AC8C0[];
extern vu0_q D_002301C0;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q *saved) {
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws the beam of a light along its first axis, brighter the more its third axis points along a direction. */
void func_L01_00409E08(Moby *moby, vu0_q *frame, f32 near, vu0_q direction, f32 fade) {
    vu0_q product[1];
    vu0_q saved[2];
    struct {
        vu0_q from;
        vu0_q to;
    } line;
    s32 color;
    f32 width;
    vu0_q start;
    vu0_q end;
    f32 facing;
    f32 rest;

    if (near == 0.0f || fade == 0.0f) {
        return;
    }
    rest = 1.0f - near;
    facing = fabs_asm(dot(frame[2], direction, product));
    color = ((s32)(facing * fade * (f32)(func_004756A8(0xFF, 0x50, facing) & 0xFF)) << 24) | 0x6080;
    width = rest * 0.0f + 2.0f;
    start = vu0_add_xyz(moby->position, vu0_scale_xyz(frame[0], vu0_const_x(0x3F000000)));
    end = vu0_add_xyz(moby->position, vu0_scale_xyz(frame[0], vu0_const_x(0x41400000)));
    line.from = start;
    line.to = end;
    if (color >> 24 == 0) {
        return;
    }
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
    func_0044D538(&D_00222B10, 0x3F);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    {
        vu0_q *from_ = &line.from, *to_ = &line.to;
        f32 height = 0.0f;
        vu0_q eye = vu0_sub_xyz(D_002301C0, line.from);
        vu0_q along = vu0_sub_xyz(line.to, line.from);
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
        D_00222B10[0] = vu0_add_xyz(*from_, near_side);
        D_00222B10[1] = vu0_add_xyz(*from_, far_side);
        D_00222B10[2] = vu0_add_xyz(*to_, near_side);
        D_00222B10[3] = vu0_add_xyz(*to_, far_side);
        func_0044DAB0(&D_00222B10, 1);
    }
}
