#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_player_get_layout(u32 index);
extern s32 gui_element_get_text_size(s32 handle, float *a, float *b);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern f32 map_text_widths[];

/* Shows text in map widget 0x7000B for a player, sized to the text. */
void map_show_title_text(s32 player, s32 text)
{
    f32 size[2];
    s32 previous;

    previous = gui_context_current();
    gui_context_select(player);
    gui_element_set_visible(0x7000B, 1);
    gui_element_set_text(0x7000B, 0);
    gui_element_set_text(0x7000B, text);
    gui_element_get_text_size(0x7000B, &size[0], &size[1]);
    gui_element_set_size(0x7000B, map_text_widths[ui_player_get_layout(player)], size[1]);
    gui_context_select(previous);
}
