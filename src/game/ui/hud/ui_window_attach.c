#include "common.h"
#include "names/game.h"

extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern s32 gui_group_insert_element(u32 id, u32 child, s32 index);
extern s32 gui_group_remove_element(u32 id, u32 child);

/* Moves a window's elements from the context's window root to another parent element. */
void ui_window_attach(s32 context, s32 window_index, s32 parent_id) {
    s32 saved;
    s32 child;
    s32 t;

    saved = gui_context_current();
    gui_context_select(context);
    t = (window_index << 8) + 0x110001;
    child = (context << 12) + t + 1;
    gui_group_remove_element((context << 12) + 0x110001, child);
    gui_group_insert_element(parent_id, child, 0);
    gui_context_select(saved);
}
