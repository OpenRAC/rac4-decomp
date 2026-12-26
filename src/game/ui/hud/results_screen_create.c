/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 text_get(s32);
s32 ui_id_offset(s32 *, s32);
s32 gui_layout_instantiate(s32 *, s32, s32);
s32 gui_element_set_visible(s32, s32);
s32 gui_element_set_text(s32, s32);
s32 gui_element_set_alpha(s32, f32);
s32 gui_element_set_font(s32, s32);
s32 gui_set_page_root(s32, s32);
extern s32 results_screen_widgets;

/* Creates the results screen layout in context slot 0xC and sets its fixed texts, hiding the
   reward icon. */
void results_screen_create(void) {
    s32 subtitle;
    s32 footer;

    gui_layout_instantiate(&results_screen_widgets, 0x17, -1);
    gui_set_page_root(0xC, results_screen_widgets);
    gui_element_set_font(ui_id_offset(&results_screen_widgets, 0xE), 1);
    subtitle = ui_id_offset(&results_screen_widgets, 0x2D);
    gui_element_set_text(subtitle, text_get(0x2F0B));
    footer = ui_id_offset(&results_screen_widgets, 6);
    gui_element_set_text(footer, text_get(0x2F12));
    gui_element_set_visible(ui_id_offset(&results_screen_widgets, 0x35), 1);
    gui_element_set_alpha(ui_id_offset(&results_screen_widgets, 0x35), 0.0f);
}
