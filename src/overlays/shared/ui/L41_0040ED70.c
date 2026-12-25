/* cflags: -G16 */
#include "common.h"
typedef struct { u8 pad[0x14]; u8 flag; u8 rest[3]; } Slot;
extern Slot D_L41_00375B50[][4];
f32 D_L41_002212D8[4] = {0};

/* Returns 1 when none of the player's four command menu slots is flagged as pressed and the menu
   timer has run out. */
s32 func_L41_0040ED70(s32 player)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_L41_00375B50[player][i].flag)
            return 0;
    }
    if (D_L41_002212D8[player] > 0.0f)
        return 0;
    return 1;
}
