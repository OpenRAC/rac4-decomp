#include "common.h"
#include "names/levels.h"

/* Clears the two fields of the create game screen that make it restore an earlier game (offsets
   0x2A0 and 0x708), so it opens fresh. */
void create_game_menu_reset(u8 *menu) {
    *(u8 *)(menu + 0x2A0) = 0;
    *(s32 *)(menu + 0x708) = 0;
}
