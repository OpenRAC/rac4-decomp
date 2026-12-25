#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_321B98_[];
#define D_321B98 (D_321B98_[0])

/* Zeroes the 0x13E4 bytes of state of the skin screen (probably the character skin shop). */
void func_004D9E20(void) {
    fill_words(&D_321B98, 0, 0x13E4);
}
