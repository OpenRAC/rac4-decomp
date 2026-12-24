/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
    u8 padB0[0x50];
} Moby;

typedef struct {
    u8 pad00[0xD0];
    vu0_q side;
    vu0_q up;
} View;

typedef struct Vars {
    s32 from;
    s32 to;
    View *view;
    f32 alpha;
} Vars;

extern vu0_q *D_00222B10;
extern struct {
    s32 *colors;
    f32 (*uv)[2];
} D_00222B14;
extern Moby *D_00222D14;
extern s32 D_0021DDB8;
extern u8 D_003AC8C0[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Sets the four texture coordinates to those of a table entry, moved. */
static __inline__ void move_uv(f32 (*from)[2], f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222B14.uv[i][0] = from[i][0] + u;
        D_00222B14.uv[i][1] = from[i][1] + v;
    }
}

/* Draws a band between two mobys twice, its picture running one way and the other. */
void func_L01_004463A8(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *from = &D_00222D14[vars->from];
    Moby *to = &D_00222D14[vars->to];
    vu0_q xy, zw;
    vu0_q up, side, offset, middle;
    s32 color;
    f32 scroll;
    s32 period;

    func_0044D2B8(&D_00222B10, 1, 1, 1);
    func_0044D538(&D_00222B10, 0xD);
    color = ((s32)(vars->alpha * 200.0f) << 24) | 0xFF4010;
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
    func_00453718(D_00222B14.uv, entry(D_003AC8C0, 3), 0x20);
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0x3E4CCCCD, 0);
    offset = vu0_join(xy, zw);
    up = vu0_resize_at_slot(&vars->view->up, 1.35f);
    side = vu0_resize_at_slot(&vars->view->side, 5.0f);
    middle = vu0_add_xyz(vu0_add_xyz(from->position, up), offset);
    D_00222B10[0] = vu0_add_xyz(middle, side);
    D_00222B10[1] = vu0_sub_xyz(middle, side);
    middle = vu0_add_xyz(vu0_sub_xyz(to->position, up), offset);
    D_00222B10[2] = vu0_add_xyz(middle, side);
    D_00222B10[3] = vu0_sub_xyz(middle, side);
    period = 180;
    scroll = (f32)(D_0021DDB8 % period) / (f32)period;
    move_uv((f32 (*)[2])entry(D_003AC8C0, 3), scroll, 0.0f);
    func_0044DAB0(&D_00222B10, 1);
    move_uv((f32 (*)[2])entry(D_003AC8C0, 4), -scroll, 0.0f);
    func_0044DAB0(&D_00222B10, 1);
}
