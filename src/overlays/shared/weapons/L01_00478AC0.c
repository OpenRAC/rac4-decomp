#include "common.h"
#include "names/level_01.h"
typedef struct S { char _p0[0xA4]; s32 fA4; s32 fA8; } S;
typedef struct O { char _p0[0x68]; u8 f68; char _p69[0xAC - 0x69]; S *fAC; } O;
extern s32 rocket_slots[][6];
/* If the rocket holds a slot, copies the slot number to +0x68 of the moby and empties that slot
   in its player's row. */
void func_L01_00478AC0(O *moby) {
    S *vars = moby->fAC;
    if (vars->fA4 != -1) {
        moby->f68 = vars->fA4;
        rocket_slots[vars->fA8][vars->fA4] = 0;
    }
}
