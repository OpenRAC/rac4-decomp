#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x1C4];
    f32 f1C4;
    u8 pad1C8[8];
    f32 f1D0;
} TargetMobyVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    TargetMobyVars *vars;
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    u8 pad18[0x28];
} TacticalBrush;

extern s32 tactical_map_paint(void *, void *, f32, s32);
extern s32 tactical_shape_set_circle(void *, f32, f32, f32);
extern TacticalBrush D_0024AF40;
extern TacticalBrush D_0024AFC0;
extern u8 tactical_paint_shape[];

/* Tests the two shapes of a moby at its position. */
void target_moby_paint_tactical_map(Moby *moby) {
    TargetMobyVars *vars = moby->vars;

    tactical_shape_set_circle(tactical_paint_shape, vec_x(moby->position), vec_y(moby->position), vars->f1D0);
    tactical_map_paint(tactical_paint_shape, &D_0024AFC0, vu0_lane_z(moby->position), 0);
    tactical_shape_set_circle(tactical_paint_shape, vec_x(moby->position), vec_y(moby->position), vars->f1C4);
    D_0024AF40.f14 = vars->f1D0 * 0.9f;
    tactical_map_paint(tactical_paint_shape, &D_0024AF40, vu0_lane_z(moby->position), 0);
}
