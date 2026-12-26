#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct HomingRocketVars { char _p0[0xA4]; s32 slot; s32 player_row; } HomingRocketVars;
typedef struct O { char _p0[0x68]; u8 f68; char _p69[0xAC - 0x69]; HomingRocketVars *fAC; } O;
extern s32 rocket_slots[][6];
/* If the rocket holds a slot, copies the slot number to +0x68 of the moby and empties that slot
   in its player's row. */
void homing_rocket_slot_free(O *moby) {
    HomingRocketVars *vars = moby->fAC;
    if (vars->slot != -1) {
        moby->f68 = vars->slot;
        rocket_slots[vars->player_row][vars->slot] = 0;
    }
}
