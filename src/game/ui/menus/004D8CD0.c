#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_321140_[];
#define D_321140 (D_321140_[0])

/* Zeroes the 0x450 bytes of state of the four 6-entry description screens. */
void func_004D8CD0(void) {
    fill_words(&D_321140, 0, 0x450);
}
