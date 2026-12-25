#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30EAA0_[];
#define D_30EAA0 (D_30EAA0_[0])

/* Zeroes the 0x190 bytes of state of the four item select screens. */
void func_004CB770(void) {
    fill_words(&D_30EAA0, 0, 0x190);
}
