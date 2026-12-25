#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_31B050_[];
#define D_31B050 (D_31B050_[0])

/* Zeroes the 0x570 bytes of state of the four picture list screens. */
void func_004D1640(void) {
    fill_words(&D_31B050, 0, 0x570);
}
