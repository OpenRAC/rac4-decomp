#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    u8 pad0[0x482];
    u8 f482;
    u8 pad483[0x11D];
    vu0_q second_position;
} Vars;

typedef struct {
    u8 pad0[0x10];
    Vector f10;
    u8 pad20[0x47];
    u8 f67;
    u8 pad68[0x44];
    Vars *pvars;
} Moby;

extern u8 D_0024AF80[];
extern u8 D_0024AFA0[];
extern u8 tactical_paint_shape[];
extern s32 tactical_shape_set_circle(void *, f32, f32, f32);
extern s32 tactical_map_paint(u8 *, u8 *, f32, s32);

/* Tests the tracks around an object, and around its second place as well while it is in state 1. */
void bot_mark_tactical_map(Moby *moby, s32 value) {
    Vars *vars = moby->pvars;

    vars->f482 = 1;
    tactical_shape_set_circle(tactical_paint_shape, vec_x(moby->f10.q), vec_y(moby->f10.q), 2.5f);
    tactical_map_paint(tactical_paint_shape, D_0024AFA0, vu0_lane_z(moby->f10.q), value);
    if (moby->f67 == 1) {
        tactical_shape_set_circle(tactical_paint_shape, vec_x(vars->second_position), vec_y(vars->second_position), 2.5f);
        tactical_map_paint(tactical_paint_shape, D_0024AF80, vu0_lane_z(moby->f10.q), value);
    }
}
