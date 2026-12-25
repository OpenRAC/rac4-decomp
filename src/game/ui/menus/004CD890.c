#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30ECC0_[];
#define D_30ECC0 (D_30ECC0_[0])

/* Zeroes the 0xA00 bytes of state of the four tip list screens. */
void func_004CD890(void) {
    fill_words(&D_30ECC0, 0, 0xA00);
}
