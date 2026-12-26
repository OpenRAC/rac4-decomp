#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 mode;
    s32 selection;
    s32 displayMode;
    s32 resource;
} MenuContext;

extern s32 controls_page;
extern s32 controls_page_records;
extern s32 gui_context_current(void);

static inline MenuContext *menu_context(s32 slot)
{
    return (MenuContext *)((u32)&controls_page_records + ((u32)slot << 4));
}

extern void ui_window_detach(s32 slot, s32 item, s32 group);
extern void controls_page_release(void);
extern void asset_cache_release_handle(s32 resource);
extern void ui_menu_enter_pending_page(s32 slot);
extern void gui_id_base_clear(s32 *object);
extern void controls_page_handle_input(void);

/* Tears down the current player's controls page: releases the slot and the loaded image and pops
   the menu. */
void controls_page_leave(void)
{
    s32 player = gui_context_current();
    MenuContext *state = menu_context(player);

    ui_window_detach(player, 0, controls_page);
    controls_page_release();
    if (state->resource != 0) {
        asset_cache_release_handle(state->resource);
        state->resource = 0;
    }
    ui_menu_enter_pending_page(player);
}

/* Per-frame update of the controls page: state 1 becomes 0, state 2 closes the screen, state 0
   handles input. */
void controls_page_update(void *screen)
{
    MenuContext *state = menu_context(gui_context_current());

    switch (state->mode) {
    case 1:
        state->mode = 0;
        break;
    case 2:
        gui_id_base_clear((s32 *)screen);
        break;
    case 0:
        controls_page_handle_input();
        break;
    }
}
