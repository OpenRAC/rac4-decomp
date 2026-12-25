#include "common.h"
#include "names/game_data.h"

void func_00497980(s32 a0);

extern u8 tip_menu_screens[];

/* Puts the tip list screen of one player into state 2, which makes its update leave the screen,
   and calls func_00497980 with 0xC. */
void func_004CD940(s32 player) {
    *((s32 *)(tip_menu_screens + (player * 0x280))) = 2;
    func_00497980(0xC);
}
