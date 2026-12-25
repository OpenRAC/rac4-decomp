#include "common.h"
#include "names/game.h"

extern void fill_words(void *p, s32 v, s32 n);
extern s32 D_3094F8[40];
extern s32 D_00221708;

// Zeroes the 0xA0 byte block D_3094F8 and the 4 byte flag word D_00221708.
void func_004AFB88(void) {
    fill_words(&D_3094F8[0], 0, 0xA0);
    fill_words(&D_00221708, 0, 4);
}
