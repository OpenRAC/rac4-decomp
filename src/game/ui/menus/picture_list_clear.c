#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 picture_list_screens_short_view[];
#define D_31B050 (D_31B050_[0])

/* Zeroes the 0x570 bytes of state of the four picture list screens. */
void picture_list_clear(void) {
    fill_words(&picture_list_screens_short, 0, 0x570);
}
