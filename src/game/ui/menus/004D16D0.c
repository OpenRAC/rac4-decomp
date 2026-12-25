#include "common.h"
#include "names/game_data.h"

void func_00497980(s32 a0);

extern s32 picture_list_screens[];

/* Puts the picture list screen of one player into state 2, which makes its update leave the
   screen, and calls func_00497980 with 0xC. */
void func_004D16D0(s32 player) {
    *(s32 *)((char *)picture_list_screens + (player * 0x15C)) = 2;
    func_00497980(0xC);
}
