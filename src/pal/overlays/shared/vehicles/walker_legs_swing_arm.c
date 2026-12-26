/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x2B0];
    u8 open[4];
    u8 pad2B4[0x2C8 - 0x2B4];
    f32 angle[4];
    f32 speed[4];
} Vars;

extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);

/* Turns one flap towards 20 degrees while it is open and back to 0 otherwise, and keeps it between 0 and 40 degrees. */
void walker_legs_swing_arm(void *moby, Vars *vars, s32 i) {
    f32 target = vars->open[i] ? 0.34906584f : 0.0f;
    f32 up;
    f32 down;
    f32 most;

    if (!vars->open[i] || vars->speed[i] > 0.0f) {
        up = 0.0017872172f;
        down = 0.014297738f;
        most = 0.35744345f;
    } else {
        up = 0.00027925268f;
        down = 0.00013962634f;
        most = 0.0069813174f;
    }
    if (vars->speed[i] > 0.0f || vars->angle[i] < target) {
        if (vars->angle[i] < target) {
            vars->speed[i] = most < vars->speed[i] + up ? most : vars->speed[i] + up;
        } else {
            vars->speed[i] = -most > vars->speed[i] - down ? -most : vars->speed[i] - down;
        }
        if (vars->speed[i] > 0.0f) {
            vars->angle[i] += vars->speed[i];
        } else {
            math_approach_accel(&vars->angle[i], &vars->speed[i], target, up, down, most);
        }
    } else {
        math_approach_accel(&vars->angle[i], &vars->speed[i], target, up, down, most);
    }
    if (vars->angle[i] > 0.6981317f) {
        vars->angle[i] = 0.6981317f;
        if (vars->speed[i] > 0.0f) {
            vars->speed[i] = 0.0f;
        }
    } else if (vars->angle[i] < 0.0f) {
        vars->angle[i] = 0.0f;
        if (vars->speed[i] < 0.0f) {
            vars->speed[i] = 0.0f;
        }
    }
}
