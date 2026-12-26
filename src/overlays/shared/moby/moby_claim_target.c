#include "common.h"
#include "vu0.h"
#include "names/levels.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void moby_set_state_level(u8 *, s32, s32);

struct Moby;

typedef struct {
    u8 pad0[0x9C];
    struct Moby *target;
    f32 target_yaw;
} TargetVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    TargetVars *vars;
} Moby;

/* Gives a waiting moby (state 1) a target, stores the yaw toward it and switches to state 5.
   Returns 1 on success; in other states returns whether that moby is already the target. */
s32 moby_claim_target(Moby *moby, Moby *target) {
    TargetVars *vars = moby->vars;
    vu0_q target_position;
    vu0_q own_position;

    if (moby->state == 1) {
        vars->target = target;
        target_position = target->position;
        own_position = moby->position;
        vars->target_yaw = func_L00_005BCEC8(vec_x(target_position) - vec_x(own_position), vec_y(target_position) - vec_y(own_position));
        moby_set_state_level((u8 *)moby, 5, -1);
        return 1;
    }
    return vars->target == target;
}
