#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_31D100_[];
#define D_31D100 (D_31D100_[0])

/* Zeroes the 0x14A0 bytes of state of the four results screens. */
void func_004D5D80(void) {
    fill_words(&D_31D100, 0, 0x14A0);
}
