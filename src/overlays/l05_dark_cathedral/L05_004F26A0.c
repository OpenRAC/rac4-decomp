/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x83];
    u8 f83;
    u8 pad84[0x3BC];
    vu0_q f440;
    u8 pad450[0x10];
    f32 f460;
    f32 f464;
    f32 f468;
    u8 pad46C[0xC];
    f32 f478;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
    u8 padB0[0x48];
    f32 fF8;
} Moby;

extern vu0_q func_L05_004F2930(Moby *, f32, f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_approach_accel(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void moby_motion_move(Moby *, vu0_q, f32);

/* Sets a float by its address. */
static __inline__ void set_f(f32 *p, f32 value) {
    *p = value;
}

/* Turns an object towards its target at a limited rate and moves it to the place that its joint calls for. */
void func_L05_004F26A0(Moby *moby) {
    Vars *vars = moby->fAC;
    f32 yaw;
    vu0_q place, way;
    f32 angle, x, y;

    place = func_L05_004F2930(moby, vars->f460, vars->f464, vars->f468);
    set_f(&yaw, moby->fF8);
    way = vu0_sub_xyz(place, moby->f10);
    x = vec_x(vars->f440) - vec_x(place);
    y = vec_y(vars->f440) - vec_y(place);
    angle = math_atan2(x, y);
    angle_approach_accel(&yaw, &vars->f478, 0, angle, 0.0069813174f, 0.0069813174f, 0.20943953f);
    vars->f83 = 1;
    moby_motion_move(moby, way, yaw);
    vars->f83 = 0;
}
