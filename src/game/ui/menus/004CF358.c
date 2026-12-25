#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_316D00_[];
#define D_316D00 (D_316D00_[0])

/* Zeroes the 0x2780 bytes of state of the four help log screens. */
void func_004CF358(void) {
    fill_words(&D_316D00, 0, 0x2780);
}
