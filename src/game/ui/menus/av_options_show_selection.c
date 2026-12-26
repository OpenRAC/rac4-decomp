#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 selector_element_id;
    s32 f8;
    s32 fC;
    s32 f10;
} AvOptionsTab;

extern void ui_box_set_rect_from_element(s32 param_a, s32 param_b, s32 source, s32 mode);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern s32 av_options_page_short;
extern AvOptionsTab av_options_tabs[];
extern AvOptionsTab av_options_states_short[];

/* Moves the selector to the current tab's element and colors the tab's two other elements
   bright. */
void av_options_show_selection(void) {
    s32 player = gui_context_current();
    s32 tab = av_options_states_short[player].selector_element_id;

    ui_box_set_rect_from_element(player, 0, ui_id_offset(&av_options_page_short, av_options_tabs[tab].selector_element_id), 0);
    gui_element_set_color(ui_id_offset(&av_options_page_short, av_options_tabs[tab].f8), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&av_options_page_short, av_options_tabs[tab].fC), 0x80D0D0D0);
}
