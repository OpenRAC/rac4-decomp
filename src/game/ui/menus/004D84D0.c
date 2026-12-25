#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_320178_[];
#define D_320178 (D_320178_[0])

/* Zeroes the 0xEB0 bytes of state of the four 34-entry picture screens. */
void func_004D84D0(void) {
    fill_words(&D_320178, 0, 0xEB0);
}
