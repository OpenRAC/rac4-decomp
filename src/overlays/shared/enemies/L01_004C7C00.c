#include "common.h"

// Set pvar+0x58D when any of the 6 entries at pvar+0x42C is 2.

typedef struct DroneVars {
    char _p0[0x42C];
    u8 f42C[6];
    char _p432[0x58D - 0x432];
    u8 has_type_two;
} DroneVars;

typedef struct DroneMoby {
    char _p0[0xAC];
    DroneVars *vars;
} DroneMoby;

/* Sets the byte at pvars +0x58D when any of the six bytes from +0x42C equals 2, and clears it
   otherwise. */
void func_L01_004C7C00(DroneMoby *moby) {
    DroneVars *vars = moby->vars;
    s32 i;

    vars->has_type_two = 0;
    for (i = 0; i < 6; i++) {
        if (vars->f42C[i] == 2) {
            vars->has_type_two = 1;
        }
    }
}
