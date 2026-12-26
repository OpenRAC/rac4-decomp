#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_player_records_short[];
extern void ui_mode1_screen_open(s32);
extern void ui_mission_banner_mode_open(void);
extern void ui_mode2_screen_open(s32);
extern void ui_boxes_set_count(s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void results_screen_open(s32);

// Run the handler for the state word of the entry (0x54 bytes each, `ui_player_records_short`).
// Like `ui_player_leave_mode` but state 0 runs `ui_boxes_set_count` and `ui_windows_set_count` with 0,
// and state 3 runs only `ui_mission_banner_mode_open`.
void ui_player_enter_mode(s32 index) {
    switch (*(s32 *)(ui_player_records_short + index * 0x54)) {
    case 0:
        ui_boxes_set_count(index, 0);
        ui_windows_set_count(index, 0);
        break;
    case 1:
        ui_mode1_screen_open(index);
        break;
    case 2:
        ui_mode2_screen_open(index);
        break;
    case 3:
        ui_mission_banner_mode_open();
        break;
    case 4:
        results_screen_open(index);
        break;
    }
}
