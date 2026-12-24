/* Not matching yet: SIZE ours 968 / disc 976 (tools/try_func.py func_L15_004CC630 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    u8 pad00[0x58];
    f32 radius;
    f32 fade;
} Vars;

extern u32 func_00453C68(u32, u32, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern vu0_q *D_00222490;
extern struct {
    u32 *colors;
    void *texcoords;
} D_00222494;
extern u8 D_003AAEA0[][0x20];
extern vu0_q D_0022CCC0;

/* Draws the ring round an object as a ribbon of 32 pieces. */
void func_L15_004CC630(Moby *moby) {
    f32 pair[2];
    struct {
        vu0_q to, from;
    } line;
    s32 vf15;
    s32 i;
    f32 angle;
    Vars *vars = moby->vars;

    u32 color = func_00453C68(0xFF, 0xFF0000FF, vars->fade);

    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, 0xD);
    D_00222494.colors[0] = color;
    D_00222494.colors[1] = color;
    D_00222494.colors[2] = color;
    D_00222494.colors[3] = color;
    func_00453718(D_00222494.texcoords, D_003AAEA0[3], 0x20);
    {
        f32 radius = vars->radius;

        vu0_sin_cos(3.1415927f, pair, vf15);
        line.from = vu0_set_xyz(line.from, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
    }
    line.from = vu0_add_xyz(line.from, moby->position);
    for (i = 0; i < 32; i++) {
        if (i < 31) {
            f32 radius = vars->radius;

            angle = (f32)(i + 1) * 6.2831855f * 0.03125f - 3.1415927f;
            vu0_sin_cos(angle, pair, vf15);
            line.to = vu0_set_xyz(line.to, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
        } else {
            f32 radius = vars->radius;

            vu0_sin_cos(3.1415927f, pair, vf15);
            line.to = vu0_set_xyz(line.to, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
        }
        line.to = vu0_add_xyz(line.to, moby->position);
        {
            f32 height = 0.0f;
            vu0_q *to = &line.to, *from = &line.from;
            vu0_q eye = vu0_sub_xyz(D_0022CCC0, line.from);
            vu0_q along = vu0_sub_xyz(line.to, line.from);
            vu0_q t, t2, side0, side, lift, near_side, far_side;

            t = vu0_cross_xyz(along, eye, along);
            side = vu0_resize(t, 0.0666f);
            lift = eye; 
            t2 = vu0_resize_copy(lift, -height);
            t = side; t = vu0_add_xyz(t, t2); near_side = t;
            far_side = vu0_sub_xyz(t2, side);
            D_00222490[0] = vu0_add_xyz(*from, near_side);
            D_00222490[1] = vu0_add_xyz(*from, far_side);
            D_00222490[2] = vu0_add_xyz(*to, near_side);
            D_00222490[3] = vu0_add_xyz(*to, far_side);
            func_0044DAB0(&D_00222490, 1);
        }
        line.from = line.to;
    }
}
