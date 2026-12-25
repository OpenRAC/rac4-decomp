#include "common.h"
#include "names/game_data.h"

void func_00497980(s32 a0);

extern s32 D_00316D00_[];
#define D_00316D00 (D_00316D00_[0])

/* Puts the help log screen of one player into state 2, which makes its update leave the screen,
   and calls func_00497980 with 0xC. */
void func_004CF3E8(s32 player) {
    *(s32 *)((char *)&help_log_screens + (player * 0x9E0)) = 2;
    func_00497980(0xC);
}
