#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_3091A0_[];
#define D_3091A0 (D_3091A0_[0])

/* Clears the two counter HUD records. */
void func_004AD7E0(void) {
    fill_words(&D_3091A0, 0, 0xA0);
}
