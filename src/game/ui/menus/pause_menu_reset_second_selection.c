#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 second_page_selection;
    u8 pad[0x1F0];
} PauseMenuState;

extern PauseMenuState pause_menu_states_short[];

/* Zeroes the word at offset 4 of record arg0 (0x1F8 bytes each). */
void pause_menu_reset_second_selection(s32 arg0) {
    pause_menu_states_short[arg0].second_page_selection = 0;
}
