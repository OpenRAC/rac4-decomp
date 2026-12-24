/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q offset;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x4F];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

extern s32 D_002225A0;
extern s32 D_002225D0[2];
extern f32 D_0022260C;
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_0043E130(Moby *);
extern void func_0046BDD0(void *);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(void *, s32, s32);
extern void func_004E19D8(s32, void *);
extern s32 func_004E2038(s32, s32, void *, s32);
extern void func_L01_00552758(void *, vu0_q, vu0_q, f32, s32, s32, s32, s32);
extern vu0_q func_L01_0059EF68(void *, vu0_q, f32, f32, f32);
extern void func_L02_00403690(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, f32, s32, s32);

/* The point at the offset an object keeps in its own axes. */
static __inline__ vu0_q offset_point(Moby *moby, vu0_q offset) {
    return func_L01_0059EF68(moby, moby->position, vec_x(offset), vec_y(offset), vec_z(offset));
}

/* A part that hums, throws sparks from one of its points, and blows up when it is hit or by chance. */
void func_L02_004032A0(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        func_004E2038(0, 4, moby, 0x267E);
        func_00473A88(moby, 1, -1);
    case 1:
        if (func_0043E130(moby) || (D_0022260C > 0.9f && func_00472560(10) == 0)) {
            vu0_q point = offset_point(moby, vars->offset);

            func_0041B500(point, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)func_004725D8(2.0f, 5.0f), moby->scale * 9.0f,
                          0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002225D0);
            func_00473A88(moby, 2, -1);
        } else if (func_00472560(6) == 0) {
            vu0_q point = offset_point(moby, vars->offset);
            f32 x = func_004725D8(-1.05f, 1.05f);
            f32 y = func_004725D8(-0.9f, 0.9f);
            f32 z = func_004725D8(-0.9f, 0.9f);
            vu0_q way = vu0_scale_xyz(vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z)), vu0_load_x(moby->scale));

            point = vu0_add_xyz(point, way);
            vu0_normalize(&way);
            func_L01_00552758(&D_002225A0, point, way, 5.0f, 0x7F808080, 0x808080, 1, 1);
            func_L02_00403690(moby, point, way, 30.0f, 0.0f, 0.0f, 0.0f, 0.2f, 0.5f, 0, 0);
        }
        break;
    case 2:
        func_004E19D8(0, moby);
        func_004E2038(1, 0, moby, 0x267E);
        func_0046BDD0(moby);
        break;
    }
}
