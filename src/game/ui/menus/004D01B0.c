#include "common.h"
#include "names/game_data.h"

void func_00497980(s32 a0);

extern s32 D_0031A960_[];
#define D_0031A960 (D_0031A960_[0])

/* Puts the cheat menu of one player into state 2, which makes its update leave the screen, and
   calls func_00497980 with 0xC. */
void func_004D01B0(s32 player) {
    *(s32 *)((char *)&cheat_menu_screens + (player * 0x1A4)) = 2;
    func_00497980(0xC);
}
