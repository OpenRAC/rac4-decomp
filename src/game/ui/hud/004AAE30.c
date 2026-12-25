#include "common.h"
#include "names/game.h"

extern s32 func_00496B88(s32);
extern s32 func_00497810(s32);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 func_00504740(s32 handle, f32 *a, f32 *b);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_size(s32 id, f32 a, f32 b);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);

extern f32 D_003D19B8[];
typedef struct {
    f32 x, y;
} Type1;
extern Type1 D_003D9278[];

/* Shows text in map widget 0x7000C for a player, sized to the text and placed for the screen
   layout. */
void func_004AAE30(s32 player, s32 text)
{
    f32 size[2];
    s32 previous;
    s32 layout;

    previous = gui_context_current();
    gui_context_select(player);
    layout = func_00496B88(player);
    gui_element_set_visible(0x7000C, 1);
    gui_element_set_text(0x7000C, 0);
    gui_element_set_text(0x7000C, text);
    func_00504740(0x7000C, &size[0], &size[1]);
    gui_element_set_size(0x7000C, D_003D19B8[func_00497810(player)], size[1]);
    gui_element_set_position(0x7000C, D_003D9278[layout].x, D_003D9278[layout].y - size[1] * 0.5f);
    gui_context_select(previous);
}
