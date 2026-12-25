#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_31B9B8_[];
#define D_31B9B8 (D_31B9B8_[0])

/* Zeroes the 0x13B4 bytes of the shop screen state. */
void func_004D4770(void) {
    fill_words(&D_31B9B8, 0, 0x13B4);
}
