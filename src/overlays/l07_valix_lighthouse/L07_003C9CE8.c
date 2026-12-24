/* cflags: @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 p8[0xC];
    f32 f14;
    u8 p18[8];
    vu0_q f20;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 p20[0xAC - 0x20];
    Vars *vars;
    u8 pB0[0x10];
    vu0_q fC0[3];
    u8 pF0[0x10];
} Moby;

typedef struct {
    vu0_q *points;
    s32 *colors;
} Strip;

typedef struct { f32 u, v; } Spot;

extern Moby *D_00222614;
extern Strip D_00222410;
extern struct { Spot *value; } D_00222418;
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);

/* Draws the four sides between a rectangle on the object that owns this one and a square around a place, growing out over the second half of the time. */
void func_L07_003C9CE8(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *owner = &D_00222614[vars->f4];
    vu0_q far[4];
    vu0_q center, place, side, up, offset, front, back, zero, reach;
    f32 grown;
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    front = vu0_z_const(0x41C80000);
    back = vu0_z_const(0x41100000);
    far[0] = vu0_join(vu0_xy_const(0xC1B80000, 0x40800000), front);
    far[1] = vu0_join(vu0_xy_const(0x41B80000, 0x40800000), front);
    far[2] = vu0_join(vu0_xy_const(0x41B80000, 0x41000000), back);
    far[3] = vu0_join(vu0_xy_const(0xC1B80000, 0x41000000), back);
    zero = vu0_xy_const(0, 0);
    offset = vu0_join(zero, vu0_z_const(0xC18D999A));
    up = vu0_join(zero, vu0_z_const(0x41180000));
    far[0] = vu0_turn_xyz(far[0], owner->fC0);
    far[0] = vu0_add_xyz(far[0], owner->f10);
    center = far[0];
    far[1] = vu0_turn_xyz(far[1], owner->fC0);
    far[1] = vu0_add_xyz(far[1], owner->f10);
    center = vu0_add_xyz(center, far[1]);
    far[2] = vu0_turn_xyz(far[2], owner->fC0);
    far[2] = vu0_add_xyz(far[2], owner->f10);
    center = vu0_add_xyz(center, far[2]);
    far[3] = vu0_turn_xyz(far[3], owner->fC0);
    far[3] = vu0_add_xyz(far[3], owner->f10);
    center = vu0_add_xyz(center, far[3]);
    center = vu0_scale_xyz(center, vu0_const_x(0x3E800000));
    offset = vu0_scale_xyz(offset, vu0_const_x(0x3F000000));
    place = vu0_add_xyz(vars->f20, offset);
    side = vu0_cross_xyz(up, vu0_sub_xyz(place, center), up);
    vu0_normalize(&side);
    {
        vu0_q near[4];
        vu0_q w0, w1, w2, w3;
        s32 m;

        for (m = 3; m != -1; m--) {
        }
        reach = vu0_const_x(0x40B00000);
        w0 = side;
        w0 = vu0_scale_xyz(w0, reach);
        near[0] = vu0_add_xyz(vu0_sub_xyz(place, w0), up);
        w1 = side;
        w1 = vu0_scale_xyz(w1, reach);
        near[1] = vu0_add_xyz(vu0_add_xyz(place, w1), up);
        w2 = side;
        w2 = vu0_scale_xyz(w2, reach);
        near[2] = vu0_sub_xyz(vu0_add_xyz(place, w2), up);
        w3 = side;
        w3 = vu0_scale_xyz(w3, reach);
        near[3] = vu0_sub_xyz(vu0_sub_xyz(place, w3), up);
        grown = vars->f14;
        if (grown < 1.0f) {
            return;
        }
        if (grown < 2.0f) {
            vu0_q k = vu0_float_x(grown - 1.0f);

            far[0] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(far[0], near[0]), k), near[0]);
            far[1] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(far[1], near[1]), k), near[1]);
            far[2] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(far[2], near[2]), k), near[2]);
            far[3] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(far[3], near[3]), k), near[3]);
        }
        func_0044D2B8(&D_00222410, 1, 1, 1);
        func_0044D538(&D_00222410, 0x16);
        D_00222410.colors[0] = 0xFF030303;
        D_00222410.colors[1] = 0xFF030303;
        D_00222410.colors[2] = 0xFF030303;
        D_00222410.colors[3] = 0xFF030303;
        D_00222418.value[0].u = 0.0f;
        D_00222418.value[0].v = 0.0f;
        D_00222418.value[1].u = 0.0f;
        D_00222418.value[1].v = 1.0f;
        D_00222418.value[2].u = 1.0f;
        D_00222418.value[2].v = 0.0f;
        D_00222418.value[3].u = 1.0f;
        D_00222418.value[3].v = 1.0f;
        for (i = 0; i < 4; i++) {
            D_00222410.points[0] = *(near + i);
            D_00222410.points[1] = *(near + ((i + 1) & 3));
            D_00222410.points[2] = far[i];
            D_00222410.points[3] = far[(i + 1) & 3];
            func_0044D938(&D_00222410, 4, 1, 1);
        }
    }
}
