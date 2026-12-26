#include "common.h"
#include "names/game_data.h"

extern s32 item_select_split_screen_weapons[];

/* Entry i of the word table `item_select_split_screen_weapons`, or -1 for i 8 and 9. */
s32 func_004CCFD8(s32 i) {
    if ((u32)(i - 8) < 2) {
        return -1;
    }
    return item_select_split_screen_weapons[i];
}
