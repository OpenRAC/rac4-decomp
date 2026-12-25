#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30E9D8_[];
#define D_30E9D8 (D_30E9D8_[0])

/* Zeroes the 0x18 bytes of the save dialog state. */
void func_004C9700(void) {
    fill_words(&D_30E9D8, 0, 0x18);
}
