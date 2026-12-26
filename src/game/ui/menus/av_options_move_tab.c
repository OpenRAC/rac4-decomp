#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 index_step_apply(s32 *value_ptr, s32 param_a, s32 mode, void (*before)(void), void (*after)(void), s32 param_b);
extern void sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern s32 gui_context_current(void);
extern u8 av_options_states_short[];
extern void av_options_highlight_tab(void);
extern void av_options_show_selection(void);
extern u8 av_options_tab_enabled(s32 arg0);

// Calls `index_step_apply` on the entry for the current owner (`gui_context_current`); if it returns nonzero, calls `sound_play_by_index` and `sound_update`.
void av_options_move_tab(s32 arg0) {
    s32 index = gui_context_current();
    u8 *entry = (u8 *)av_options_states_short + index * 0x14;

    if (index_step_apply((s32 *)(entry + 4), 8, arg0, av_options_highlight_tab, av_options_show_selection, (s32)av_options_tab_enabled) != 0) {
        sound_play_by_index(0, 0, 0);
        sound_update();
    }
}
