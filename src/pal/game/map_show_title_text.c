#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

extern s32 gui_context_current_pal(void);
extern s32 ui_player_get_layout_forward(s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_text(s32, s32);
extern void gui_element_get_text_size(s32, f32 *, f32 *);
extern void gui_element_set_position(s32, f32, f32);
extern s32 ui_player_get_layout(s32);
extern void gui_element_set_size(s32, f32, f32);
extern Point map_title_text_positions[];
extern f32 map_text_widths[];

// Keeps `gui_context_current_pal`()'s value and calls `gui_context_select_pal`(arg0); for id 0x7000B calls `gui_element_set_visible`
// and `gui_element_set_text` (with 0, then arg1), reads two floats with `gui_element_get_text_size`, calls `gui_element_set_position`
// with the `map_title_text_positions` pair picked by `ui_player_get_layout_forward` (y plus half the second float) and `gui_element_set_size`
// with the `map_text_widths` float picked by `ui_player_get_layout`; then calls `gui_context_select_pal` with the kept value.
void map_show_title_text(s32 arg0, s32 arg1) {
    s32 saved = gui_context_current_pal();
    s32 idx;
    f32 size[2];

    gui_context_select_pal(arg0);
    idx = ui_player_get_layout_forward(arg0);
    gui_element_set_visible(0x7000B, 1);
    gui_element_set_text(0x7000B, 0);
    gui_element_set_text(0x7000B, arg1);
    gui_element_get_text_size(0x7000B, &size[0], &size[1]);
    gui_element_set_position(0x7000B, map_title_text_positions[idx].x, map_title_text_positions[idx].y + size[1] * 0.5f);
    gui_element_set_size(0x7000B, map_text_widths[ui_player_get_layout(arg0)], size[1]);
    gui_context_select_pal(saved);
}
