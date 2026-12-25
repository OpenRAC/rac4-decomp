#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_308108_[];
#define D_308108 (D_308108_[0])

/* Clears the quick select records of all players. */
void func_004A6830(void) {
    fill_words(&D_308108, 0, 0x2E0);
}
