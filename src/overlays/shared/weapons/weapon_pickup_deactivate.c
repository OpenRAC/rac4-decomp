#include "common.h"
#include "names/levels.h"

// Set flag 1 of the object at pvar+0x4, clear its +0x31 and call `moby_set_state_level`(moby, 3, -1).

typedef struct Type3 {
    char _p0[0x31];
    u8 f31;
    char _p32[0x34 - 0x32];
    u16 mode_flags;
} Type3;

typedef struct WeaponPickupVars {
    char _p0[0x4];
    Type3 *weapon_moby;
} WeaponPickupVars;

typedef struct Type1 {
    char _p0[0xAC];
    WeaponPickupVars *vars;
} Type1;

extern void moby_set_state_level(Type1 *arg0, s32 arg1, s32 arg2);

void weapon_pickup_deactivate(Type1 *moby) {
    WeaponPickupVars *vars = moby->vars;
    Type3 *model = vars->weapon_moby;

    if (model != 0) {
        model->mode_flags |= 1;
        vars->weapon_moby->f31 = 0;
        moby_set_state_level(moby, 3, -1);
    }
}
