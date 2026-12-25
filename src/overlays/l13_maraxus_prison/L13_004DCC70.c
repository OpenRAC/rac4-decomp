#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
    u8 pad14[0x10];
    f32 f24;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x38];
    s16 f6E;
    u8 pad70[0x3C];
    Vars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x30];
    union { vu0_q q; f32 f[4]; } f30;
    u8 pad40[0x40];
} Cuboid;

extern struct { Cuboid *f0; } D_002229A0;
extern void moby_set_state(Moby *, s32, s32);
extern void moby_update_bounds(Moby *);

/* Sets a lift up: puts it at its lower cuboid and keeps the height up to the other one. */
s32 func_L13_004DCC70(Moby *moby) {
    Vars *vars = moby->fAC;
    Cuboid *low;
    f32 height;

    moby_set_state(moby, 1, -1);
    moby->f6E = -1;
    if (vars->fC != 0 && vars->f10 != 0) {
        low = D_002229A0.f0 + vars->fC;
        moby->f10 = low->f30.q;
        height = vu0_lane_z(low->f30.q);
        vars->f24 = (vars->f10 + D_002229A0.f0)->f30.f[2] - height;
        moby_update_bounds(moby);
        moby->f31 = 0;
        moby->f34 |= 0x105;
    }
    return 1;
}
