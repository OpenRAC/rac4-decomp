#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 player_progress[];

// Zeroes four bytes of `player_progress` walking downward from offset 0x2C.
void weapon_withheld_list_clear(void *lastPlayer) {
    s32 i;
    s8 *p;

    i = 3;
    p = (s8 *)player_progress;
    p += 0x2C;
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
