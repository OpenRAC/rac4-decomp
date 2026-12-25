#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30F820_[];
#define D_30F820 (D_30F820_[0])

/* Zeroes the 0x40F0 bytes of state of the four level challenge screens. */
void func_004CE598(void) {
    fill_words(&D_30F820, 0, 0x40F0);
}
