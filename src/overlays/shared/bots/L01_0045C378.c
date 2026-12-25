#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    u8 pad0[0x482];
    u8 f482;
    u8 pad483[0x11D];
    vu0_q f5A0;
} Vars;

typedef struct {
    u8 pad0[0x10];
    Vector f10;
    u8 pad20[0x47];
    u8 f67;
    u8 pad68[0x44];
    Vars *fAC;
} Moby;

extern u8 D_0024AF80[];
extern u8 D_0024AFA0[];
extern u8 D_0024B080[];
extern s32 tactical_shape_set_circle(void *, f32, f32, f32);
extern s32 tactical_map_paint(u8 *, u8 *, f32, s32);

/* Tests the tracks around an object, and around its second place as well while it is in state 1. */
void func_L01_0045C378(Moby *moby, s32 value) {
    Vars *vars = moby->fAC;

    vars->f482 = 1;
    tactical_shape_set_circle(D_0024B080, vec_x(moby->f10.q), vec_y(moby->f10.q), 2.5f);
    tactical_map_paint(D_0024B080, D_0024AFA0, vu0_lane_z(moby->f10.q), value);
    if (moby->f67 == 1) {
        tactical_shape_set_circle(D_0024B080, vec_x(vars->f5A0), vec_y(vars->f5A0), 2.5f);
        tactical_map_paint(D_0024B080, D_0024AF80, vu0_lane_z(moby->f10.q), value);
    }
}
