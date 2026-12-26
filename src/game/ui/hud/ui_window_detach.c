#include "common.h"
#include "names/game.h"

extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_group_remove_element(u32 id, u32 child);

/* Moves a window's elements from a parent element back under the context's window root. */
void ui_window_detach(s32 context, s32 window_index, s32 parent_id) {
    s32 base = 0x110001;
    s32 saved;
    s32 a;

    saved = gui_context_current();
    gui_context_select(context);
    a = context << 12;
    gui_group_remove_element(parent_id, a + ((window_index << 8) + base) + 1);
    gui_group_append_element(a + base, a + ((window_index << 8) + base) + 1);
    gui_context_select(saved);
}
