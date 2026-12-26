#include "common.h"
#include "names/game.h"

s32 hud_moby_delete(s32);
extern s32 D_266AA8_[];
#define D_266AA8 (D_266AA8_[0])

/* Clears the HUD's moby state flag and deletes its eight mobys. */
void hud_moby_delete_all(void) {
    s32 i;

    i = 0;
    D_266AA8 = 0;
    do {
        hud_moby_delete(i);
        i += 1;
    } while (i < 8);
}
