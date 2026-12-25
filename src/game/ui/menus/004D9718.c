#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_321650_[];
#define D_321650 (D_321650_[0])

/* Zeroes the 0x490 bytes of state of the four 7-entry picture screens. */
void func_004D9718(void) {
    fill_words(&D_321650, 0, 0x490);
}
