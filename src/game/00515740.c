#include "common.h"

typedef struct {
    u8 pad00[0x25CC];
    s32 id;
    u8 pad25D0[4];
    s32 state;
} Player;

/* Returns 1 when the player is in state 17 or 18 or runs one of four actions (106, 116, 117, 129). */
s32 func_00515740(Player *player)
{
    if (player->state == 17 || player->state == 18 || player->id == 106 || player->id == 129 || player->id == 117 ||
        player->id == 116) {
        return 1;
    }
    return 0;
}
