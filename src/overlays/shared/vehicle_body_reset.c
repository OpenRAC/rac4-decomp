/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x270];
    vu0_q position;
    vu0_q rotation;
    u8 pad290[0x58];
    f32 f2E8;
    f32 f2EC;
} Target;

typedef struct {
    u8 pad0[0x134];
    s32 f134;
    u8 pad138[0x118];
    s32 f250;
    u8 pad254[0xC];
    s32 f260;
    u8 pad264[4];
    Target *vehicle;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
    u8 padB0[0x40];
    vu0_q fF0;
} Moby;

extern void moby_set_state(void *, s32, s32);

/* Ends the attack: resets the timers and puts the object one unit below its target, turned the same way. */
void vehicle_body_reset(Moby *moby) {
    Vars *vars = moby->pvars;
    Target *target = vars->vehicle;

    vars->f250 = 0;
    vars->f260 = 0;

    target->f2E8 = 200.0f;
    target->f2EC = 200.0f;
    vars->f134 = 10;
    moby->position = target->position;
    moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3F800000));
    moby->fF0 = target->rotation;
    moby_set_state(moby, 1, -1);
}
