#include "common.h"
#include "names/levels.h"

// Set +0x74 of the object at pvar+0x5F0 from the mode at pvar+0x618 (0: 1, 1: 0x100, 2: 0x200), plus bits 6.

typedef struct Type3 {
    char _p0[0x74];
    u16 part_mask;
} Type3;

typedef struct Type2 {
    char _p0[0x5F0];
    Type3 *weapon_moby;
    char _p5F4[0x618 - 0x5F4];
    u8 variant;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* Sets the 16 bits at +0x74 of the linked moby from the variant byte in the pvars: 1, 0x100 or
   0x200 for variants 0 to 2, with bits 0x6 always set. */
void bot_set_weapon_variant_parts(Type1 *moby) {
    Type2 *pvars = moby->pvars;
    Type3 *weapon = pvars->weapon_moby;

    weapon->part_mask = 0;
    switch (pvars->variant) {
    case 0:
        weapon->part_mask = 1;
        break;
    case 1:
        weapon->part_mask = 0x100;
        break;
    case 2:
        weapon->part_mask = 0x200;
        break;
    }
    weapon->part_mask |= 6;
}
