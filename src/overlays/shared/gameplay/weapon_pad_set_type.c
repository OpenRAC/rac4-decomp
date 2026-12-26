#include "common.h"
#include "names/levels.h"

// Store mode pad_type at pvar+0x0 and set the timer +0x78 to 60000 (modes 1, 2) or 30000.

typedef struct WeaponPadPvars {
    s32 pad_type;
    char _p4[0x78 - 0x4];
    s32 delay;
} WeaponPadPvars;

typedef struct Moby {
    char _p0[0xAC];
    WeaponPadPvars *pvars;
} Moby;

/* Sets the weapon pad's type and its delay in milliseconds: 60000 for types 1 and 2, 30000
   otherwise. */
void weapon_pad_set_type(Moby *pad, s32 pad_type) {
    WeaponPadPvars *pvars = pad->pvars;

    pvars->delay = 30;
    pvars->pad_type = pad_type;
    if (pad_type == 1) {
        pvars->delay = 60;
    } else if (pad_type == 2) {
        pvars->delay = 60;
    }
    pvars->delay *= 1000;
}
