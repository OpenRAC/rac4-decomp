#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 index_step_apply(s32 *value_ptr, s32 param_a, s32 mode, void (*before)(void), void (*after)(void), s32 param_b);
extern void sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern s32 gui_context_current(void);
extern u8 options_menu_states_short[];
extern void options_menu_highlight_tab(void);
extern void options_menu_show_selected_tab(void);
extern u8 options_menu_tab_enabled(s32 arg0);

/* Starts the entry at `options_menu_states_short` for slot `gui_context_current`() with mode arg0, and runs `sound_play_by_index` and `sound_update` if that succeeds. */
void options_menu_cycle_tab(s32 arg0) {
    u8 *base;

    base = options_menu_states_short + (gui_context_current() << 4);
    if (index_step_apply((s32 *)(base + 4), 6, arg0, options_menu_highlight_tab, options_menu_show_selected_tab, (s32)options_menu_tab_enabled) != 0) {
        sound_play_by_index(0, 0, 0);
        sound_update();
    }
}
