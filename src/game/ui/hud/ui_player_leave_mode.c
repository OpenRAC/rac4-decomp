#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_player_apply_pending_mode(s32);
extern void ui_overlays_request_hide_all(s32);
extern void mission_banner_release_for_player_mode(void);
extern void ui_menu_request_close(s32);
extern void results_screen_remove_viewer(s32);
extern u8 ui_player_records_short[];

// Run the handler for the state word of the entry (0x54 bytes each, `ui_player_records_short`):
// states 0-4 map to `ui_player_apply_pending_mode`, `ui_overlays_request_hide_all`, `ui_menu_request_close`, `mission_banner_release_for_player_mode`
// plus `ui_player_apply_pending_mode`(0), and `results_screen_remove_viewer`.
void ui_player_leave_mode(s32 index) {
    s32 state = *(s32 *)(ui_player_records_short + index * 0x54);
    switch (state) {
    case 0: ui_player_apply_pending_mode(index); break;
    case 1: ui_overlays_request_hide_all(index); break;
    case 2: ui_menu_request_close(index); break;
    case 3: mission_banner_release_for_player_mode(); ui_player_apply_pending_mode(0); break;
    case 4: results_screen_remove_viewer(index); break;
    }
}
