#include "common.h"
#include "names/levels.h"

// Stores a value pair in slot `slot` of the moby's pvar (+0x20 words, +0x10 halfwords).

typedef struct BeamWeaponVars {
    char _p0[0x10];
    s16 slot_values16[8];
    s32 slot_values[1];
} BeamWeaponVars;

typedef struct Type1 {
    char _p0[0xAC];
    BeamWeaponVars *fAC;
} Type1;

/* Stores a word and a halfword in the given slot of the pvar arrays at +0x20 and +0x10. */
void beam_weapon_set_target_slot(Type1 *moby, s32 slot, s32 value, s16 value16) {
    BeamWeaponVars *pvars = moby->fAC;

    pvars->slot_values[slot] = value;
    pvars->slot_values16[slot] = value16;
}
