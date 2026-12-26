#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 index_step_apply(s32 *value_ptr, s32 param_a, s32 mode, void (*before)(void), void (*after)(void), s32 param_b);
extern void sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern s32 gui_context_current(void);
extern void ui_list_unhighlight_selection(void);
extern void ui_list_highlight_selection(void);
extern u8 ui_list_item_is_enabled(s32 arg0);
extern u8 ui_lists_short[];

// Picks the 512-byte entry from `gui_context_current` and runs the scheduler on it, then calls two helpers on success.
void ui_list_move_selection(s32 arg0) {
    u8 *temp_v0;

    temp_v0 = (u8 *) ui_lists_short + (gui_context_current() << 9);
    if (index_step_apply((s32 *) (temp_v0 + 0x2C), *(s32 *) (temp_v0 + 0x30), arg0, ui_list_unhighlight_selection, ui_list_highlight_selection, (s32) ui_list_item_is_enabled) != 0) {
        sound_play_by_index(0, 0, 0);
        sound_update();
    }
}
