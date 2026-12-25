#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_31A960_[];
#define D_31A960 (D_31A960_[0])

/* Zeroes the 0x690 bytes of state of the four cheat menu screens. */
void func_004D0120(void) {
    fill_words(&D_31A960, 0, 0x690);
}
