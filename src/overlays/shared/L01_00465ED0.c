#include "common.h"

// Stores a value pair in slot `slot` of the moby's pvar (+0x20 words, +0x10 halfwords).

typedef struct Type2 {
    char _p0[0x10];
    s16 slot_values16[8];
    s32 slot_values[1];
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Stores a word and a halfword in the given slot of the pvar arrays at +0x20 and +0x10. */
void func_L01_00465ED0(Type1 *moby, s32 slot, s32 value, s16 value16) {
    Type2 *pvars = moby->fAC;

    pvars->slot_values[slot] = value;
    pvars->slot_values16[slot] = value16;
}
