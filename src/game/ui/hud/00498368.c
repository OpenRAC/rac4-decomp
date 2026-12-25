#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 D_0021EE18;
extern s32 *hero_count_ptr;
extern char *D_0021DDCC;
extern s32 func_00497458(s32 playerIndex, u32 previousState);
extern char *local_hero_get(s32 playerIndex);
extern s32 func_004984B8(u32 mask);

/* When the player may use the menu, takes the pressed-button bits from the controller, clears
   them and returns the menu button code; else returns 0. */
s32 func_00498368(s32 player, u32 owner)
{
    char *pad = NULL;

    if (func_00497458(player, owner)) {
        if (D_0021EE18) {
            pad = D_0021DDCC;
        } else if (player < *hero_count_ptr) {
            pad = *(char **)(local_hero_get(player) + 0x2F00);
        }
    }
    if (pad != NULL) {
        s32 result = func_004984B8(*(u32 *)(pad + 0x1C4));
        *(u32 *)(pad + 0x1C4) = 0;
        return result;
    }
    return 0;
}
