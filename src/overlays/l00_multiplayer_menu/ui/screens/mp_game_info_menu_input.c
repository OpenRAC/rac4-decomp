#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x104]; u8 client_indices[10]; u8 ready_states[10]; u8 pad2[0x0]; s32 f118; } MatchSetup;
typedef struct { u8 pad[0x10]; s32 client_index; u8 pad2[0x23D]; u8 f251; u8 pad3[0x8A]; s32 f2DC; } OnlineSessionState;
extern s32 mp_screen_input_selected_widget(s32, s32);
extern void mp_room_flush_slot_messages();
extern MatchSetup *match_setup;
extern MatchSetup *mp_menu_manager;
extern OnlineSessionState online_session_state_short[];

/* Menu input override: when a game room exists and the local player's slot has state 5, two
   network-state flags are set, or slot 0 has state 7 or more, sets the UI context's field 0x118
   to 0x2A and returns 1; otherwise returns 0 if the local client has no slot, else whether the
   shared menu input handler took the key. */
s32 mp_game_info_menu_input(s32 menu, s32 key) {
    MatchSetup *room;
    s32 i;
    s32 local_slot;

    mp_room_flush_slot_messages();
    if (match_setup != 0) {
        local_slot = -1;
        for (i = 0; i < 10; i++) {
            if (match_setup->client_indices[i] == online_session_state_short[0].client_index) {
                local_slot = i;
                break;
            }
        }
        if (local_slot < 0) {
            return 0;
        }
        room = match_setup;
        if ((room != 0 && room->ready_states[local_slot] == 5) || online_session_state_short[0].f251 != 0 || online_session_state_short[0].f2DC != 0
            || (room != 0 && room->ready_states[0] >= 7)) {
            mp_menu_manager->f118 = 0x2A;
            return 1;
        }
    }
    return mp_screen_input_selected_widget(menu, key) != 0;
}
