#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 ***pages;
} GuiManager;

extern s32 gui_page_get_resource(u8 **a0);
extern void *gui_manager_init(void);
extern s32 gui_id_base_next(void);
extern s32 gui_layout_build_screen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern GuiManager gui_manager_short[];

/* Builds layout screen screen_index from the current page of context `context` (the current context when
   negative), with element ids offset from *a0, which gets a new id base when zero; the previous
   context is restored. */
void gui_layout_instantiate(s32 *id_base, s32 screen_index, s32 context) {
    s32 previous_context;
    GuiManager *t;
    s32 i;
    u8 **x;

    if (*id_base == 0) *id_base = gui_id_base_next();
    if (context < 0) context = gui_context_current();
    previous_context = gui_context_current();
    gui_context_select(context);
    if (gui_manager_short[0].pages != 0) {
        t = gui_manager_short;
    } else {
        t = gui_manager_init();
    }
    i = gui_context_current();
    if (t->pages != 0 && (u32)i < 8) x = *(u8 **)((u32)t->pages + (i << 2)); else x = 0;
    gui_layout_build_screen(gui_page_get_resource(x), 0, screen_index, 0, 0, *id_base);
    gui_context_select(previous_context);
}
