#include "common.h"
#include "names/levels.h"

extern void func_L00_0066CCE8(void *, s32);

typedef struct Moby {
    char _p0[0x34];
    u16 mode_flags;
    char _p36[0x98 - 0x36];
    s32 collision;
    char _p9C[0xAC - 0x9C];
    struct WeaponPadPvars *pvars;
} Moby;

typedef struct WeaponPadPvars {
    char _p0[0x18];
    Moby *stand_moby;
    Moby *f1C;
} WeaponPadPvars;

// Set flags 0x41 and clear 0x1000 at +0x34, zero +0x98 of the moby and its two linked mobys, then update each.
void weapon_pad_hide(Moby *arg0) {
    WeaponPadPvars *p = arg0->pvars;

    if (p->stand_moby != 0) {
        p->stand_moby->mode_flags |= 0x41;
        p->stand_moby->mode_flags &= 0xEFFF;
        p->stand_moby->collision = 0;
        func_L00_0066CCE8(p->stand_moby, 1);
    }
    if (p->f1C != 0) {
        p->f1C->mode_flags |= 0x41;
        p->f1C->mode_flags &= 0xEFFF;
        p->f1C->collision = 0;
        func_L00_0066CCE8(p->f1C, 1);
    }
    arg0->mode_flags |= 0x41;
    arg0->mode_flags &= 0xEFFF;
    arg0->collision = 0;
    func_L00_0066CCE8(arg0, 1);
}
