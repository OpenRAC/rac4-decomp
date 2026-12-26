/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x2B0];
    u8 raised[0x18];
    f32 angle[4];
    f32 speed[4];
} Vars;

extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);

/* Swings one of the arms up to 20 degrees or back to 0 and keeps its angle between 0 and 40 degrees. */
void walker_legs_swing_arm(void *moby, Vars *vars, s32 i) {
    f32 target = vars->raised[i] ? 0.34906584f : 0.0f;
    f32 step;
    f32 brake;
    f32 limit;

    if (!vars->raised[i] || vars->speed[i] > 0.0f) {
        step = 0.0012411231f;
        brake = 0.009928985f;
        limit = 0.29786953f;
    } else {
        step = 0.00019392547f;
        brake = 0.000096962736f;
        limit = 0.0058177644f;
    }
    if (vars->speed[i] > 0.0f || vars->angle[i] < target) {
        if (vars->angle[i] < target) {
            vars->speed[i] = vars->speed[i] + step > limit ? limit : vars->speed[i] + step;
        } else {
            vars->speed[i] = vars->speed[i] - brake < -limit ? -limit : vars->speed[i] - brake;
        }
        if (vars->speed[i] > 0.0f) {
            vars->angle[i] += vars->speed[i];
        } else {
            math_approach_accel(&vars->angle[i], &vars->speed[i], target, step, brake, limit);
        }
    } else {
        math_approach_accel(&vars->angle[i], &vars->speed[i], target, step, brake, limit);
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
