#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 quick_select_short_view[];
#define D_308108 (D_308108_[0])

/* Clears the quick select records of all players. */
void quick_select_clear_all(void) {
    fill_words(&quick_select_short, 0, 0x2E0);
}
