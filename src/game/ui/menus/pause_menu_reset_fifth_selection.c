#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x10];
    u32 fifth_selection;
    u8 pad14[0x1E4];
} PauseMenu;

extern PauseMenu pause_menu_states_short[];

// Clears the 0x10 field of record ARG0 of the 0x1F8-byte table at `pause_menu_states_short`.
void pause_menu_reset_fifth_selection(u32 arg0) {
    pause_menu_states_short[arg0].fifth_selection = 0;
}
