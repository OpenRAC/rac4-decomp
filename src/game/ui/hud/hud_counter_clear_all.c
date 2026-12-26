#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 hud_counter_states_short_view[];
#define D_3091A0 (D_3091A0_[0])

/* Clears the two counter HUD records. */
void hud_counter_clear_all(void) {
    fill_words(&hud_counter_states_short, 0, 0xA0);
}
