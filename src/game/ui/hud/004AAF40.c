#include "common.h"
#include "names/game.h"

extern s32 func_00497810(u32 index);
extern s32 func_00504740(s32 handle, float *a, float *b);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern f32 D_003D19B8[];

/* Shows text in map widget 0x7000B for a player, sized to the text. */
void func_004AAF40(s32 player, s32 text)
{
    f32 size[2];
    s32 previous;

    previous = gui_context_current();
    gui_context_select(player);
    gui_element_set_visible(0x7000B, 1);
    gui_element_set_text(0x7000B, 0);
    gui_element_set_text(0x7000B, text);
    func_00504740(0x7000B, &size[0], &size[1]);
    gui_element_set_size(0x7000B, D_003D19B8[func_00497810(player)], size[1]);
    gui_context_select(previous);
}
