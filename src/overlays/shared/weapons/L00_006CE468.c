#include "common.h"
#include "names/game.h"

extern s32 weapon_has_ammo(u8 *equipment, s32 item);

/* Check the player's equipped item against its equipment state. */
s32 func_L00_006CE468(void *player)
{
    u8 *equipment = *(u8 **)((u8 *)player + 0x26E4);
    s32 item = *(s32 *)((u8 *)player + 0x2318);

    return weapon_has_ammo(equipment, item);
}
