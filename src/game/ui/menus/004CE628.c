#include "common.h"
#include "names/game_data.h"

void func_00497980(s32 a0);

extern u8 challenge_menu_screens[];

/* Puts the level challenge list screen of one player into state 2, which makes its update leave
   the screen, and calls func_00497980 with 0xC. */
void func_004CE628(s32 player) {
    *((s32 *)(challenge_menu_screens + (player * 0x103C))) = 2;
    func_00497980(0xC);
}
