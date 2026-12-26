#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

struct MessageBoxState { u8 is_open; u8 pad[15]; s32 button_count; };
extern struct MessageBoxState ui_full_screen_message_box_short;
extern struct MessageBoxState ui_player_message_boxes_short[];
extern void ui_box_hide(s32, s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void ui_window_hide(s32, s32);
extern void ui_window_detach(s32, s32, s32);

// When the entry for index (`ui_full_screen_message_box_short` for 4, else `ui_player_message_boxes_short` with 0x200 bytes
// each) has its flag byte set: clear it and, when its +0x10 word is positive,
// run `ui_box_detach` and `ui_box_hide` for slot 3. Then run `ui_window_detach` and
// `ui_window_hide` for slot 1.
void ui_message_box_close(s32 index) {
    struct MessageBoxState *entry;
    s32 id_base;
    if (index == 4) {
        entry = &ui_full_screen_message_box_short;
    } else {
        entry = (struct MessageBoxState *)((u8 *)ui_player_message_boxes_short + (index << 9));
    }
    id_base = index << 6;
    if (entry->is_open != 0) {
        entry->is_open = 0;
        if (entry->button_count > 0) {
            ui_box_detach(index, 3, id_base + 0x130002, 0);
            ui_box_hide(index, 3);
        }
        ui_window_detach(index, 1, id_base + 0x130002);
        ui_window_hide(index, 1);
    }
}
