/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x270];
    vu0_q f270;
    vu0_q f280;
    u8 pad290[0x58];
    f32 f2E8;
    f32 f2EC;
} Target;

typedef struct {
    u8 pad0[0x90];
    f32 f90;
    s32 f94;
    u8 pad98[0xB0];
    s32 f148;
    u8 pad14C[0x114];
    s32 f260;
    u8 pad264[0xC];
    u16 f270;
    u8 pad272[6];
    Target *f278;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
    u8 padB0[0x40];
    vu0_q fF0;
} Moby;

extern void moby_set_state(void *, s32, s32);

/* Ends the attack: resets the timers and puts the object one unit below its target, turned the same way. */
void func_L05_004DD810(Moby *moby) {
    Vars *vars = moby->fAC;
    Target *target = vars->f278;

    vars->f260 = 0;
    vars->f270 = 0;
    target->f2E8 = vars->f90;
    target->f2EC = vars->f94;
    vars->f148 = 10;
    moby->f10 = target->f270;
    moby->f10 = vu0_sub_z(moby->f10, vu0_const_x(0x3F800000));
    moby->fF0 = target->f280;
    moby_set_state(moby, 1, -1);
}
