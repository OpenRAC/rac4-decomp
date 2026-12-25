#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x1C4];
    f32 f1C4;
    u8 pad1C8[8];
    f32 f1D0;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    u8 pad18[0x28];
} Shape;

extern s32 tactical_map_paint(void *, void *, f32, s32);
extern s32 tactical_shape_set_circle(void *, f32, f32, f32);
extern Shape D_0024AF40;
extern Shape D_0024AFC0;
extern u8 D_0024B080[];

/* Tests the two shapes of a moby at its position. */
void func_L01_0043C558(Moby *moby) {
    Vars *vars = moby->vars;

    tactical_shape_set_circle(D_0024B080, vec_x(moby->position), vec_y(moby->position), vars->f1D0);
    tactical_map_paint(D_0024B080, &D_0024AFC0, vu0_lane_z(moby->position), 0);
    tactical_shape_set_circle(D_0024B080, vec_x(moby->position), vec_y(moby->position), vars->f1C4);
    D_0024AF40.f14 = vars->f1D0 * 0.9f;
    tactical_map_paint(D_0024B080, &D_0024AF40, vu0_lane_z(moby->position), 0);
}
