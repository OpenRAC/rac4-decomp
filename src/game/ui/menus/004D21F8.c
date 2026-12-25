#include "common.h"
#include "names/game.h"

s32 fill_words(s32 *, s32, s32);
extern s32 D_31B6B0_[];
#define D_31B6B0 (D_31B6B0_[0])

/* Zeroes the 0x70 bytes of state of the four difficulty screens, then writes 2 to the first
   screen's state four times. */
void func_004D21F8(void) {
    s32 var_v0;

    fill_words(&D_31B6B0, 0, 0x70);
    var_v0 = 3;
    do {
        var_v0 -= 1;
        D_31B6B0 = 2;
    } while (var_v0 >= 0);
}
