#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x104]; u8 client_ids[10]; u8 slot_states[10]; u8 pad2[0x0]; s32 next_screen; } MatchSetup;
typedef struct { u8 pad[0x10]; s32 client_index; u8 pad2[0x23D]; u8 f251; u8 pad3[0x8A]; s32 f2DC; } OnlineSessionState;
extern s32 mp_screen_input_selected_widget(void *, s32);
extern void mp_screen_set_hint(void *, u32);
extern MatchSetup *match_setup;
extern MatchSetup *mp_menu_manager;
extern OnlineSessionState online_session_state_short[];

/* Updates the six-button screen for a player in the 10-slot game list: requests page 0x2A (back)
   when the slot's state or the session flags call for it or on input 7, else refreshes the help
   text and handles the input. Returns 0 if the local player is not listed. */
s32 mp_six_button_screen_update(u8 *screen, s32 input) {
    MatchSetup *game;
    s32 i;
    s32 player_index;
    s32 selected;
    u8 *widget;

    player_index = -1;
    for (i = 0; i < 10; i++) {
        if (match_setup->client_ids[i] == online_session_state_short[0].client_index) {
            player_index = i;
            break;
        }
    }
    if (player_index < 0) {
        return 0;
    }
    game = match_setup;
    if ((game != 0 && game->slot_states[player_index] == 5) || online_session_state_short[0].f251 != 0 || online_session_state_short[0].f2DC != 0
        || (game != 0 && game->slot_states[0] >= 7) || input == 7) {
        mp_menu_manager->next_screen = 0x2A;
        return 1;
    }
    selected = *(s32 *)(screen + 0x230);
    if (selected != -1) {
        widget = *(u8 **)(screen + (selected << 2) + 0xB0);
        mp_screen_set_hint(screen, (*(s32 (**)())(*(u8 **)(widget + 0x58) + 0x44))(widget));
    } else {
        mp_screen_set_hint(screen, 0xFFFFFFFF);
    }
    return mp_screen_input_selected_widget(screen, input) != 0;
}
