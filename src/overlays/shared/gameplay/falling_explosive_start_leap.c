/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x58];
    u8 damage;
    u8 pad59[0x23];
    s16 f7C;
    u8 pad7E[0x6E];
    s32 fEC;
    u8 padF0[0x10];
    vu0_q leap_target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
} Moby;

/* Starts the leap: aims ten units above twice the object's own place and sets the state. */
void falling_explosive_start_leap(Moby *moby) {
    Vars *vars = moby->pvars;

    vars->leap_target = vu0_scale_xyz(moby->position, vu0_const_x(0x40000000));
    vars->leap_target = vu0_add_z(vars->leap_target, vu0_const_x(0x41200000));
    vars->fEC = -1;
    if (vars->damage == 0) {
        vars->damage = 20;
    }
    vars->f7C = 7;
}
