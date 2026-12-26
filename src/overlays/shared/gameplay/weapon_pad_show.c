#include "common.h"
#include "names/levels.h"

// Reset flags +0x34 (bits 0x41 off, bit 0x1000 from the class) and +0x98 of the moby and its two linked mobys.

typedef struct MobyClass {
    char _p0[0x10];
    s32 collision;
    char _p14[0x44 - 0x14];
    u16 mode_flags;
} MobyClass;

typedef struct Moby {
    char _p0[0x24];
    MobyClass *class_data;
    char _p28[0x34 - 0x28];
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

/* Restores the visibility flags and collision of the pad and its two display mobys. */
void weapon_pad_show(Moby *pad) {
    WeaponPadPvars *pvars = pad->pvars;

    if (pvars->stand_moby != 0) {
        pvars->stand_moby->mode_flags &= 0xFFBE;
        pvars->stand_moby->mode_flags |= pvars->stand_moby->class_data->mode_flags & 0x1000;
        pvars->stand_moby->collision = pvars->stand_moby->class_data->collision;
    }
    if (pvars->f1C != 0) {
        pvars->f1C->mode_flags &= 0xFFBE;
        pvars->f1C->mode_flags |= pvars->f1C->class_data->mode_flags & 0x1000;
        pvars->f1C->collision = pvars->f1C->class_data->collision;
    }
    pad->mode_flags &= 0xFFBE;
    pad->mode_flags |= pad->class_data->mode_flags & 0x1000;
    pad->collision = pad->class_data->collision;
}
