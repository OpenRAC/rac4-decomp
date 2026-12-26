#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 game_state;
extern s32 is_online_game;
extern s32 ui_player_records_short[];
extern void game_state_request_previous(s32 arg0, s32 arg1);
extern void ui_player_enter_mode(s32 index);
extern void asset_cache_compact_buffers(void);

// Runs the two calls for entry arg0 when its state is 2 and `game_state` is 3, then copies word 4 of the entry to word 0 and calls `ui_player_enter_mode`.
void ui_player_apply_pending_mode(s32 arg0) {
    if (is_online_game != 1) {
        if (*(s32 *)((u8 *)ui_player_records_short + arg0 * 0x54) == 2 && game_state == 3) {
            asset_cache_compact_buffers();
            game_state_request_previous(0, 0);
        }
    }
    *(s32 *)((u8 *)ui_player_records_short + arg0 * 0x54) = *(s32 *)((u8 *)ui_player_records_short + arg0 * 0x54 + 4);
    ui_player_enter_mode(arg0);
}
