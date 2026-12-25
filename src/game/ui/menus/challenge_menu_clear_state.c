#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30B9D8_[];
#define D_30B9D8 (D_30B9D8_[0])

/* Zeroes the 0x1660 bytes of challenge menu records at D_0030B9D8. */
void challenge_menu_clear_state(void) {
    fill_words(&D_30B9D8, 0, 0x1660);
}
