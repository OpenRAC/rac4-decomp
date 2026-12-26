#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_player_get_layout_forward(s32);
extern s32 ui_player_get_layout(s32);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_get_text_size(s32 handle, f32 *a, f32 *b);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_size(s32 id, f32 a, f32 b);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);

extern f32 map_text_widths[];
typedef struct {
    f32 x, y;
} Type1;
extern Type1 map_hint_positions[];

/* Shows text in map widget 0x7000C for a player, sized to the text and placed for the screen
   layout. */
void map_show_hint_text(s32 player, s32 text)
{
    f32 size[2];
    s32 previous;
    s32 layout;

    previous = gui_context_current();
    gui_context_select(player);
    layout = ui_player_get_layout_forward(player);
    gui_element_set_visible(0x7000C, 1);
    gui_element_set_text(0x7000C, 0);
    gui_element_set_text(0x7000C, text);
    gui_element_get_text_size(0x7000C, &size[0], &size[1]);
    gui_element_set_size(0x7000C, map_text_widths[ui_player_get_layout(player)], size[1]);
    gui_element_set_position(0x7000C, map_hint_positions[layout].x, map_hint_positions[layout].y - size[1] * 0.5f);
    gui_context_select(previous);
}
