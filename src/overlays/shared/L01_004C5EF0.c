/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x58];
    u8 f58;
    u8 pad59[0x23];
    s16 f7C;
    u8 pad7E[0x6E];
    s32 fEC;
    u8 padF0[0x10];
    vu0_q f100;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

/* Starts the leap: aims ten units above twice the object's own place and sets the state. */
void func_L01_004C5EF0(Moby *moby) {
    Vars *vars = moby->fAC;

    vars->f100 = vu0_scale_xyz(moby->f10, vu0_const_x(0x40000000));
    vars->f100 = vu0_add_z(vars->f100, vu0_const_x(0x41200000));
    vars->fEC = -1;
    if (vars->f58 == 0) {
        vars->f58 = 20;
    }
    vars->f7C = 7;
}
