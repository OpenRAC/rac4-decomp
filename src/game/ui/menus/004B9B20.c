#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30A490_[];
#define D_30A490 (D_30A490_[0])

/* Clears the four 0x14-byte records of the second options page. */
void func_004B9B20(void) {
    fill_words(&D_30A490, 0, 0x50);
}
