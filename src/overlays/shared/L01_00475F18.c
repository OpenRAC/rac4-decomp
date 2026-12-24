/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q points[15];
    u8 padF0[5];
    u8 fF5;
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
    void *texcoords;
} D_00222B14;
extern u8 D_003AC8C0[];
extern vu0_q D_002301C0;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a streak from near an object to each of its points. */
void func_L01_00475F18(Moby *moby, f32 near, f32 fade) {
    Vars *vars;
    vu0_q saved[2];
    struct {
        vu0_q from;
        vu0_q to;
    } line;
    s32 color;
    s32 i;
    f32 width;

    if (near == 0.0f || fade == 0.0f) {
        return;
    }
    vars = moby->vars;
    color = ((s32)(fade * 80.0f) << 24) | 0x9FAEBD;
    width = (1.0f - near) * 0.10000001f + 0.2f;
    for (i = 0; i < vars->fF5; i++) {
        line.from = vu0_add_xyz(vu0_scale_lit(vu0_sub_xyz(vars->points[i], moby->position), 0.1f), moby->position);
        line.to = vars->points[i];
        if (color >> 24 == 0) {
            continue;
        }
        D_00222B14.colors[0] = 0x40F0;
        D_00222B14.colors[1] = 0x40F0;
        D_00222B14.colors[2] = color;
        D_00222B14.colors[3] = color;
        func_0044D538(&D_00222B10, 8);
        func_0044D2B8(&D_00222B10, 0, 1, 1);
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
}
