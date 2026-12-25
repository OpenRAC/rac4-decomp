#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30A6F0_[];
#define D_30A6F0 (D_30A6F0_[0])

/* Clears the 0x534-byte menu record at D_30A6F0. */
void func_004BAEE0(void) {
    fill_words(&D_30A6F0, 0, 0x534);
}
