#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 third_page_selection;
    u8 pad[0x1EC];
} PauseMenuState;

extern PauseMenuState pause_menu_states_short[];

/* Zeroes the word at offset 8 of record arg0 (0x1F8 bytes each). */
void pause_menu_reset_third_selection(s32 arg0) {
    pause_menu_states_short[arg0].third_page_selection = 0;
}
