#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_322FC8_[];
#define D_322FC8 (D_322FC8_[0])

/* Zeroes the 0x168 bytes of state of the model viewer screen. */
void func_004DBAF8(void) {
    fill_words(&D_322FC8, 0, 0x168);
}
