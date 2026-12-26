#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 mode, flags;
    char rest[0x160];
} State;
extern State model_viewer_menus[];
extern s32 gui_context_current_pal(void);
extern void model_viewer_menu_handle_input(void), model_viewer_menu_fill_list(void), model_viewer_menu_show_selected(void), model_viewer_menu_spin_models(void), model_viewer_menu_animate_model(void), gui_id_base_clear(void *);
void model_viewer_menu_update(void *descriptor)
{
    State *p = model_viewer_menus + gui_context_current_pal();
    switch (p->mode) {
    case 0:
        p->mode = 2;
        break;
    case 2:
        model_viewer_menu_handle_input();
        break;
    case 1:
        gui_id_base_clear(descriptor);
        break;
    }
    if (p->flags & 1)
        model_viewer_menu_fill_list();
    if (p->flags & 2)
        model_viewer_menu_show_selected();
    model_viewer_menu_spin_models();
    model_viewer_menu_animate_model();
}

typedef struct {
    u8 enabled;
    u8 pad[0x23];
} MenuEntry;

extern void ui_list_clear_rows(void *arg0);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row_pal(void *, void *, s32);
extern void model_viewer_menu_init_entries(void);
extern s32 model_viewer_menu_find_selected_id(void);
extern MenuEntry model_viewer_entries[];

/* Rebuild the list from enabled templates, select an entry, and request a refresh. */
void model_viewer_menu_fill_list(void)
{
    State *state;
    u8 *base;
    MenuEntry *entry;
    MenuEntry *end;
    u8 *list;

    state = model_viewer_menus + gui_context_current_pal();
    base = (u8 *)state;
    model_viewer_menu_init_entries();
    ui_list_clear_rows(base + 0xE4);
    entry = model_viewer_entries;
    end = entry + 9;
    do {
        if (entry->enabled != 0)
            ui_list_insert_row_pal(base + 0xE4, entry, -1);
        list = base + 0xE4;
        entry++;
    } while ((s32)entry < (s32)end);

    if (*(s32 *)(list + 0x50) > 0) {
        ui_list_set_selected(list, model_viewer_menu_find_selected_id());
    }
    state->flags = (state->flags | 2) & ~1;
}
